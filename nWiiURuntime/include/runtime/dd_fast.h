#pragma once
// ddfast (2026-12-22): NWIIU_DD_FAST, GX2DrawDone waits only for the newest
// queued command the guest could observe (default off).
//
// Today (live render thread, RENDER_THREAD_FRAMES=0) every GX2DrawDone waits
// until EVERYTHING queued has executed. A queued draw copies its inputs at
// queue time (stage 2c/2d snapshots), so a pending draw is invisible to the
// guest unless it
//   so       WRITES guest memory when executed (stream-out records),
//   surface  is an async surface request (copy / clear / depth copy) whose
//            misprediction fallback writes guest RAM on the render thread,
//   query    is a visibility query (result written to guest memory),
//   liveread READS guest memory at execute time instead of from its snapshot
//            (vertex buffer over the copy limit, snapshot arena overflow,
//            unmapped range, index range not copied, cube mask fault, any
//            command at all when snapshots are off),
//   soread   reads ONLY stream-out target ranges live (NWIIU_STREAM_OUT_LIVE).
// Sync surface requests (readbacks included) already block the guest in
// live_surface_request, they are never pending at a DrawDone.
//
// The tracker keeps the newest queued ticket per reason. =1 waits for the
// newest of all five; =2 exempts so + soread (needs NWIIU_SO_GUEST_SYNC=1,
// which makes a real guest access to a pending target wait). The swap fence
// is not touched (it drains everything).
//
// Pure logic: tests/dd_fast_test.cpp.

#include <algorithm>
#include <array>
#include <cstdint>

namespace nwii::runtime::ddfast {

enum Reason : int { kSo = 0, kSoRead, kSurface, kQuery, kLiveRead, kReasons };
inline const char* reason_name(int r) {
    static constexpr const char* names[kReasons] = {"so", "soread", "surface", "query", "liveread"};
    return r >= 0 && r < kReasons ? names[r] : "none";
}

// "1" strict, "2" stream-out exempt, anything else off.
inline int parse_mode(const char* v) {
    if (v == nullptr || v[0] == '\0' || v[1] != '\0') return 0;
    return v[0] == '1' ? 1 : v[0] == '2' ? 2 : 0;
}

inline bool exempt(int mode, int reason) {
    return mode >= 2 && (reason == kSo || reason == kSoRead);
}

struct Plan {
    uint64_t ticket{};  // wait until this many commands executed
    int reason{-1};     // blocking command class (-1: nothing guest-visible pending)
};

class Tracker {
public:
    void note(int reason, uint64_t ticket) {
        if (reason < 0 || reason >= kReasons) return;
        last_[static_cast<size_t>(reason)] = std::max(last_[static_cast<size_t>(reason)], ticket);
    }
    uint64_t newest(int reason) const { return last_[static_cast<size_t>(reason)]; }
    // mode 0: today's rule (everything queued, `now`). Otherwise the newest
    // non-exempt guest-visible ticket, never above `now`.
    Plan plan(int mode, uint64_t now) const {
        if (mode <= 0) return {now, -1};
        Plan best{0, -1};
        for (int r = 0; r < kReasons; ++r) {
            if (exempt(mode, r)) continue;
            const uint64_t t = last_[static_cast<size_t>(r)];
            if (t > best.ticket) best = {t, r};
        }
        best.ticket = std::min(best.ticket, now);
        return best;
    }
    void reset() { last_.fill(0); }

private:
    std::array<uint64_t, kReasons> last_{};
};

enum class Outcome { fast, partial, full };
// fast: nothing to wait for; partial: waited for an older ticket than
// everything queued; full: waited for everything queued.
inline Outcome classify(const Plan& p, uint64_t completed, uint64_t now) {
    if (completed >= p.ticket) return Outcome::fast;
    return p.ticket < now ? Outcome::partial : Outcome::full;
}

struct Stats {
    uint64_t calls{}, fast{}, partial{}, full{};
    uint64_t wait_ns{};
    uint64_t inflight_sum{}, inflight_max{};
    std::array<uint64_t, kReasons> block_n{}, block_ns{};  // by blocking reason
    uint64_t full_n{}, full_ns{};                         // waits for everything queued (mode 0 / liveread==now)
    void record(const Plan& p, Outcome o, uint64_t waited_ns, uint64_t inflight_at_return) {
        ++calls;
        (o == Outcome::fast ? fast : o == Outcome::partial ? partial : full) += 1;
        wait_ns += waited_ns;
        inflight_sum += inflight_at_return;
        inflight_max = std::max(inflight_max, inflight_at_return);
        if (o != Outcome::fast && p.reason >= 0) {
            ++block_n[static_cast<size_t>(p.reason)];
            block_ns[static_cast<size_t>(p.reason)] += waited_ns;
        } else if (o != Outcome::fast) {
            ++full_n;
            full_ns += waited_ns;
        }
    }
};

}  // namespace nwii::runtime::ddfast
