// ddfast (dd_fast.h): GX2DrawDone waits only for the newest queued command the
// guest could observe. Synthetic ring model: guest-visible vs not, ordering,
// callback timing, the swap fence, the word off = today's tickets, and a
// modelled guest read of a stream-out target under =2 (with the sogpu sync).
#include "runtime/dd_fast.h"
#include "runtime/so_guest.h"
#include "test_support.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <map>
#include <random>
#include <vector>

namespace {
using namespace nwii::runtime;

void test_parse_exempt() {
    test::require(ddfast::parse_mode(nullptr) == 0 && ddfast::parse_mode("") == 0 &&
                  ddfast::parse_mode("0") == 0 && ddfast::parse_mode("3") == 0 &&
                  ddfast::parse_mode("11") == 0 && ddfast::parse_mode("1x") == 0,
                  "unset / empty / 0 / junk = off");
    test::require(ddfast::parse_mode("1") == 1 && ddfast::parse_mode("2") == 2, "1 and 2");
    for (int r = 0; r < ddfast::kReasons; ++r) {
        test::require(!ddfast::exempt(0, r) && !ddfast::exempt(1, r), "nothing exempt at 0 and 1");
        const bool so = r == ddfast::kSo || r == ddfast::kSoRead;
        test::require(ddfast::exempt(2, r) == so, "=2 exempts exactly so + soread");
    }
}

void test_tracker() {
    ddfast::Tracker t;
    test::require(t.plan(1, 10).ticket == 0 && t.plan(1, 10).reason == -1, "nothing visible: no wait");
    test::require(t.plan(0, 10).ticket == 10 && t.plan(0, 0).ticket == 0, "off: everything queued");
    t.note(ddfast::kSo, 4);
    t.note(ddfast::kSurface, 7);
    t.note(ddfast::kSo, 3);  // older never lowers
    test::require(t.newest(ddfast::kSo) == 4, "newest per reason");
    auto p = t.plan(1, 10);
    test::require(p.ticket == 7 && p.reason == ddfast::kSurface, "=1: newest of all");
    t.note(ddfast::kSo, 9);
    p = t.plan(1, 10);
    test::require(p.ticket == 9 && p.reason == ddfast::kSo, "=1: stream-out counts");
    p = t.plan(2, 10);
    test::require(p.ticket == 7 && p.reason == ddfast::kSurface, "=2: stream-out exempt");
    t.note(ddfast::kSoRead, 10);
    test::require(t.plan(2, 10).ticket == 7, "=2: live reads of SO targets exempt too");
    t.note(ddfast::kLiveRead, 8);
    test::require(t.plan(2, 10).ticket == 8 && t.plan(2, 10).reason == ddfast::kLiveRead, "other live read blocks");
    test::require(t.plan(1, 5).ticket == 5, "never above the queued count");
    t.note(ddfast::kQuery, 6);
    t.reset();
    test::require(t.plan(1, 10).ticket == 0, "reset");
}

void test_classify_stats() {
    using O = ddfast::Outcome;
    test::require(ddfast::classify({5, 1}, 5, 9) == O::fast && ddfast::classify({0, -1}, 0, 9) == O::fast, "done: fast");
    test::require(ddfast::classify({5, 1}, 4, 9) == O::partial, "older ticket pending: partial");
    test::require(ddfast::classify({9, 1}, 4, 9) == O::full, "everything queued pending: full");
    ddfast::Stats s;
    s.record({5, ddfast::kSurface}, O::partial, 1000, 4);
    s.record({0, -1}, O::fast, 0, 7);
    s.record({9, -1}, O::full, 500, 0);
    test::require(s.calls == 3 && s.fast == 1 && s.partial == 1 && s.full == 1, "outcome counts");
    test::require(s.wait_ns == 1500 && s.inflight_max == 7 && s.inflight_sum == 11, "wait + in flight");
    test::require(s.block_n[ddfast::kSurface] == 1 && s.block_ns[ddfast::kSurface] == 1000 &&
                  s.full_n == 1 && s.full_ns == 500, "blocker attribution");
}

// ---- ring model -----------------------------------------------------------
struct Cmd {
    int reason;  // -1 plain (snapshotted draw), -2 swap, else ddfast::Reason
};
struct Model {
    std::vector<Cmd> cmds;     // ticket = index + 1
    uint64_t completed{};
    ddfast::Tracker tracker;
    int mode{};
    uint64_t submitted() const { return cmds.size(); }
    uint64_t queue(int reason) {
        cmds.push_back({reason});
        if (reason >= 0) tracker.note(reason, submitted());
        return submitted();
    }
    void render(uint64_t n) { completed = std::min<uint64_t>(submitted(), completed + n); }
    // GX2DrawDone: returns the ticket waited for (0 = no wait needed)
    uint64_t draw_done(ddfast::Stats* st = nullptr) {
        const auto plan = tracker.plan(mode, submitted());
        const auto out = ddfast::classify(plan, completed, submitted());
        uint64_t waited = 0;
        if (out != ddfast::Outcome::fast) { waited = plan.ticket; completed = plan.ticket; }
        if (st) st->record(plan, out, 0, submitted() - completed);
        return waited;
    }
    void swap() { queue(-2); completed = submitted(); }  // swap fence: drain everything
    bool visible_done(int m) const {
        for (size_t i = 0; i < cmds.size(); ++i) {
            const int r = cmds[i].reason;
            if (r < 0 || ddfast::exempt(m, r)) continue;
            if (i + 1 > completed) return false;
        }
        return true;
    }
};

void test_random_schedules() {
    std::mt19937 rng(12345);
    for (int mode = 0; mode <= 2; ++mode) {
        uint64_t partial_seen = 0, skipped_so = 0;
        for (int iter = 0; iter < 300; ++iter) {
            Model m;
            m.mode = mode;
            for (int step = 0; step < 200; ++step) {
                const int dice = static_cast<int>(rng() % 100);
                if (dice < 45) m.queue(-1);
                else if (dice < 60) m.queue(ddfast::kSo);
                else if (dice < 65) m.queue(ddfast::kSoRead);
                else if (dice < 70) m.queue(ddfast::kSurface);
                else if (dice < 72) m.queue(ddfast::kQuery);
                else if (dice < 74) m.queue(ddfast::kLiveRead);
                else if (dice < 85) m.render(rng() % 4);
                else if (dice < 97) {
                    const uint64_t before = m.completed;
                    const uint64_t waited = m.draw_done();
                    test::require(m.visible_done(mode), "every guest-visible command done at DrawDone return");
                    test::require(m.completed >= before && waited <= m.submitted(), "monotonic, never past queue");
                    if (mode == 0) test::require(m.completed == m.submitted(), "off: today's rule drains everything");
                    if (mode > 0 && m.completed < m.submitted()) ++partial_seen;
                    if (mode == 2 && m.completed < m.submitted()) {
                        for (size_t i = m.completed; i < m.cmds.size(); ++i)
                            if (m.cmds[i].reason == ddfast::kSo) { ++skipped_so; break; }
                    }
                    // callback timing: signal_guest_event(1) fires now; same invariant as the return
                    test::require(m.visible_done(mode), "callback sees every guest-visible command done");
                } else {
                    m.swap();
                    test::require(m.completed == m.submitted(), "swap always drains");
                    test::require(m.visible_done(0), "after a swap nothing is pending, whatever the mode");
                }
            }
        }
        if (mode == 0) test::require(partial_seen == 0, "off never leaves work in flight");
        if (mode >= 1) test::require(partial_seen > 0, "word on: some DrawDones return with work in flight");
        if (mode == 2) test::require(skipped_so > 0, "=2 returns with stream-out writes still queued");
    }
}

void test_off_equals_today() {
    // word off: wait ticket == commands submitted at the call, for any history
    std::mt19937 rng(7);
    for (int iter = 0; iter < 200; ++iter) {
        ddfast::Tracker t;
        uint64_t n = 0;
        for (int i = 0; i < 50; ++i) {
            ++n;
            if (rng() % 3 == 0) t.note(static_cast<int>(rng() % ddfast::kReasons), n);
            test::require(t.plan(0, n).ticket == n, "mode 0 waits for everything queued");
        }
    }
}

void test_plain_draws_never_block() {
    // a frame of snapshotted draws only: DrawDone never waits, in either mode
    for (int mode = 1; mode <= 2; ++mode) {
        Model m;
        m.mode = mode;
        for (int i = 0; i < 100; ++i) m.queue(-1);
        test::require(m.draw_done() == 0 && m.completed == 0, "plain draws: no wait at all");
        m.queue(ddfast::kSurface);
        for (int i = 0; i < 10; ++i) m.queue(-1);
        test::require(m.draw_done() == 101 && m.completed == 101, "waits up to the surface op, not past it");
    }
}

// ---- guest read of a stream-out target under =2 with the sogpu sync ---------
// Render model: stream-out records land at a flush (batched); the Idle rule
// flushes when the guest waits for exactly that command, the ring is empty,
// or the guest asked (request).
struct SoWorld {
    uint64_t submitted{}, completed{}, waiting{};
    std::map<uint64_t, int> pending;  // ticket -> record value (not landed)
    int landed_value{};               // what guest memory holds
    bool flush_req{};
    void queue_so(int value) { pending[++submitted] = value; }
    void queue_plain() { ++submitted; }
    void complete_next() {
        ++completed;
        if (submitted <= completed || waiting == completed || flush_req) { flush(); flush_req = false; }
    }
    void flush() {
        for (auto& [t, v] : pending) landed_value = v;
        pending.clear();
    }
    void wait_for(uint64_t ticket) {
        while (completed < ticket) { waiting = completed + 1; complete_next(); waiting = 0; }
    }
};

void test_guest_read_under_mode2() {
    std::mt19937 rng(99);
    uint64_t reads_pending = 0, reads = 0;
    for (int iter = 0; iter < 400; ++iter) {
        SoWorld w;
        ddfast::Tracker tr;
        soguest::Targets targets;
        int sync_value = 0;  // what the synchronous renderer leaves in memory
        for (int step = 0; step < 120; ++step) {
            const int dice = static_cast<int>(rng() % 100);
            if (dice < 30) {
                const int v = step + 1;
                w.queue_so(v);
                sync_value = v;
                targets.note(0x1000, 0x100, w.submitted, 1);
                tr.note(ddfast::kSo, w.submitted);
            } else if (dice < 55) {
                w.queue_plain();
            } else if (dice < 75) {
                if (w.completed < w.submitted) w.complete_next();
            } else if (dice < 90) {
                // GX2DrawDone under =2: stream-out exempt, so it may return with records unlanded
                w.wait_for(tr.plan(2, w.submitted).ticket);
            } else {
                // guest CPU read of the target: the page watch waits for the landing
                const uint64_t t = targets.newest(0x1000, 4);
                ++reads;
                if (t != 0 && !soguest::landed(t, w.completed, w.pending.empty() ? 0 : w.pending.begin()->first)) {
                    ++reads_pending;
                    struct Ops {
                        SoWorld* w;
                        uint64_t completed() { return w->completed; }
                        uint64_t submitted() { return w->submitted; }
                        uint64_t pending_min() { return w->pending.empty() ? 0 : w->pending.begin()->first; }
                        void request() { w->flush_req = true; if (w->completed >= w->submitted) w->flush(); }
                        bool wait(uint64_t ticket) { w->wait_for(ticket); return true; }
                    } ops{&w};
                    test::require(soguest::sync_until_landed(t, ops), "sync lands the records");
                }
                test::require(sync_value == 0 || w.landed_value == sync_value,
                              "guest read sees the synchronous renderer's value under =2 + guest sync");
            }
        }
    }
    test::require(reads_pending > 0 && reads > reads_pending, "the model exercises both pending and landed reads");
}

// Without the sync a =2 DrawDone can leave the guest reading stale records:
// this is why =2 is refused without NWIIU_SO_GUEST_SYNC.
void test_mode2_without_sync_is_unsafe() {
    SoWorld w;
    ddfast::Tracker tr;
    w.queue_so(5);
    tr.note(ddfast::kSo, w.submitted);
    w.queue_plain();
    w.wait_for(tr.plan(2, w.submitted).ticket);  // nothing visible: returns at once
    test::require(w.landed_value == 0, "records not landed after a =2 DrawDone");
    w.wait_for(tr.plan(1, w.submitted).ticket);  // =1 waits for the SO command
    test::require(w.landed_value == 5, "=1 waits for the stream-out command, records landed");
}
}  // namespace

int main() {
    test_parse_exempt();
    test_tracker();
    test_classify_stats();
    test_random_schedules();
    test_off_equals_today();
    test_plain_draws_never_block();
    test_guest_read_under_mode2();
    test_mode2_without_sync_is_unsafe();
    std::puts("dd_fast_test ok");
    return 0;
}
