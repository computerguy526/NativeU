// nxdrawpkt (2026-12-24): persistent draw packets, NWIIU_NX_DRAW_PACKET=1|verify (default off; nxslow "fableRBR"
// lever B). `profile` is the nxrbr0 counter mode (rbr_profile.h, guest side).
//
// A draw site is {recording, command index} of a display-list replay (rec_id never reused: a new recording, a guest
// copy and a save-state load all name the entry again). The guest thread publishes the site of the command it is
// replaying in `t_site`; WiiURenderer::live_record copies it into the queued command. The render thread keeps one
// packet per site (this table, render thread only) holding inline caches of lookups gpu_draw repeats per draw. Each
// cache ("slot") carries its own validity (the inputs it depends on, compared every draw, plus the epochs of the
// renderer caches it points into); a slot that misses runs today's path and refills. Immediate draws (site 0) never
// use a packet.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nwii::runtime::drawpkt {

enum class Mode : uint8_t { off, fast, verify };

// "1" = fast, "verify" = both paths, compared per slot; anything else (incl. "profile") = off here.
inline Mode parse_mode(const char* v) {
    if (v == nullptr) return Mode::off;
    const std::string_view s(v);
    if (s == "1") return Mode::fast;
    if (s == "verify") return Mode::verify;
    return Mode::off;
}
inline const char* mode_name(Mode m) { return m == Mode::fast ? "fast" : m == Mode::verify ? "verify" : "off"; }

struct Site {
    uint64_t rec_id{};  // 0 = not inside a display-list replay
    uint32_t index{};   // command index in the recording
    bool stable{};      // the replay took the DL_MEMO skip (payload bytes = last complete replay)
    // Table key; 0 = no site. 40 bits of recording, 24 of index (a recording above 16 M commands aliases, the
    // slots compare their own inputs, so an alias only costs a miss).
    uint64_t key() const { return rec_id == 0 ? 0 : (rec_id << 24) | (index & 0xFFFFFFu); }
};

// Guest thread: the command being replayed (set by Gx2Runtime::replay_display_list, restored after a nested call).
inline thread_local Site t_site{};

// Open-addressed table, key = Site::key(), render thread only. At `cap` entries the next new key sweeps out entries
// not used in the last 2 swaps (all of them if that frees nothing).
template <class Payload>
class Table {
public:
    struct Entry {
        uint64_t key{};
        uint64_t swap{};
        Payload p{};
    };
    void configure(size_t cap) {
        cap_ = cap < 16 ? 16 : cap;
        size_t n = 1;
        while (n < cap_ * 2) n <<= 1;
        slots_.clear();
        slots_.resize(n);
        count_ = 0;
    }
    bool on() const { return !slots_.empty(); }
    // The entry of `key`, claimed (default payload, fresh = true) when absent. Valid until the next call.
    Entry* find_or_claim(uint64_t key, uint64_t swap, bool& fresh) {
        fresh = false;
        if (key == 0 || slots_.empty()) return nullptr;
        for (int round = 0; round < 2; ++round) {
            const size_t mask = slots_.size() - 1;
            size_t i = mix(key) & mask;
            for (;;) {
                Entry& e = slots_[i];
                if (e.key == key) {
                    e.swap = swap;
                    return &e;
                }
                if (e.key == 0) break;
                i = (i + 1) & mask;
            }
            if (count_ < cap_) {
                slots_[i].key = key;
                slots_[i].swap = swap;
                slots_[i].p = Payload{};
                ++count_;
                fresh = true;
                return &slots_[i];
            }
            sweep(swap);
        }
        return nullptr;  // unreachable: a sweep always frees a slot
    }
    void clear() {
        for (auto& e : slots_) e = Entry{};
        count_ = 0;
    }
    size_t size() const { return count_; }
    size_t capacity() const { return cap_; }
    uint64_t sweeps() const { return sweeps_; }

private:
    static size_t mix(uint64_t k) {
        k ^= k >> 33;
        k *= 0xff51afd7ed558ccdull;
        k ^= k >> 33;
        return static_cast<size_t>(k);
    }
    void sweep(uint64_t swap) {
        ++sweeps_;
        std::vector<Entry> old;
        old.swap(slots_);
        slots_.resize(old.size());
        count_ = 0;
        const size_t mask = slots_.size() - 1;
        for (auto& e : old) {
            if (e.key == 0 || e.swap + 2 < swap) continue;
            size_t i = mix(e.key) & mask;
            while (slots_[i].key != 0) i = (i + 1) & mask;
            slots_[i] = std::move(e);
            ++count_;
        }
        if (count_ >= cap_) clear();
    }
    std::vector<Entry> slots_;
    size_t cap_{};
    size_t count_{};
    uint64_t sweeps_{};
};

// Per-slot counters; `miss_*` by reason. checked / bad = verify mode (a hit whose fresh result differs).
struct SlotStats {
    uint64_t lookups{}, hit{};
    uint64_t miss_new{};    // no stored result for this site
    uint64_t miss_key{};    // the slot's state inputs differ (addresses, descriptor bytes, cube mask)
    uint64_t miss_epoch{};  // a renderer cache it points into changed
    uint64_t miss_check{};  // generation / byte check of the guest data failed
    uint64_t uncache{};     // today's path gave a result the slot does not keep (async skip, render target, ...)
    uint64_t checked{}, bad{};
};

struct Stats {
    uint64_t draws{}, site{};
    SlotStats shader, tex;
    uint64_t bad_logged{};
};

// Line every 300 swaps (counters per frame since the last line; `bad` is cumulative).
inline std::string report(const Stats& now, const Stats& last, uint64_t swap, double frames, size_t packets,
                          size_t cap, uint64_t sweeps) {
    const double f = frames > 0 ? frames : 1;
    const auto d = [](uint64_t a, uint64_t b) { return static_cast<double>(a - b); };
    char text[640];
    const auto slot = [&](const SlotStats& n, const SlotStats& l, const char* name, char* out, size_t size) {
        const double look = d(n.lookups, l.lookups);
        std::snprintf(out, size,
                      "%s look/f=%.1f hit/f=%.1f hit%%=%.1f miss/f(new=%.1f key=%.1f epoch=%.1f check=%.1f) "
                      "uncache/f=%.1f checked=%llu bad=%llu",
                      name, look / f, d(n.hit, l.hit) / f, look > 0 ? 100.0 * d(n.hit, l.hit) / look : 0.0,
                      d(n.miss_new, l.miss_new) / f, d(n.miss_key, l.miss_key) / f,
                      d(n.miss_epoch, l.miss_epoch) / f, d(n.miss_check, l.miss_check) / f,
                      d(n.uncache, l.uncache) / f, static_cast<unsigned long long>(n.checked),
                      static_cast<unsigned long long>(n.bad));
    };
    char s1[256], s2[256];
    slot(now.shader, last.shader, "shader", s1, sizeof s1);
    slot(now.tex, last.tex, "tex", s2, sizeof s2);
    std::snprintf(text, sizeof text, "pkt: swap=%llu draws/f=%.1f site/f=%.1f | %s | %s | packets=%zu/%zu sweeps=%llu\n",
                  static_cast<unsigned long long>(swap), d(now.draws, last.draws) / f,
                  d(now.site, last.site) / f, s1, s2, packets, cap, static_cast<unsigned long long>(sweeps));
    return text;
}

// A std::map that counts the calls that add a key (emplace / try_emplace / insert / operator[] on a new key) and
// the erasures. The packet slots read the counters as cache epochs: a slot filled while no key of some kind
// existed stays valid until a key is added (erasures cannot create one).
template <class Base>
class CountedMap : public Base {
public:
    using Base::Base;
    using typename Base::key_type;
    template <class... A>
    auto emplace(A&&... a) {
        auto r = Base::emplace(std::forward<A>(a)...);
        inserts_ += r.second;
        return r;
    }
    template <class... A>
    auto try_emplace(A&&... a) {
        auto r = Base::try_emplace(std::forward<A>(a)...);
        inserts_ += r.second;
        return r;
    }
    auto insert(const typename Base::value_type& v) {
        auto r = Base::insert(v);
        inserts_ += r.second;
        return r;
    }
    auto insert(typename Base::value_type&& v) {
        auto r = Base::insert(std::move(v));
        inserts_ += r.second;
        return r;
    }
    template <class K>
    auto& operator[](K&& k) {
        const size_t n = Base::size();
        auto& r = Base::operator[](std::forward<K>(k));
        inserts_ += Base::size() != n;
        return r;
    }
    template <class... A>
    auto erase(A&&... a) {
        ++erases_;
        return Base::erase(std::forward<A>(a)...);
    }
    void clear() {
        ++erases_;
        ++inserts_;  // a cleared map is refilled from scratch: treat as new keys too
        Base::clear();
    }
    uint64_t inserts() const { return inserts_; }
    uint64_t erases() const { return erases_; }

private:
    uint64_t inserts_{};
    uint64_t erases_{};
};

}  // namespace nwii::runtime::drawpkt
