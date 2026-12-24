// nxrecalloc runtime/rec_arena.h on its own (header only, no runtime library): the per-core payload arena.
//
//   unit        bump allocation, chunk reuse only after every payload of the chunk was released, the big-payload
//               and cap fallbacks (heap, counted, contents intact), check-mode poisoning of released bytes.
//   threads     one owner thread allocates payload vectors (std::vector<uint8_t, recarena::Alloc>) and hands them
//               to two consumer threads, which verify and release them (the render / other-core side). The owner
//               keeps a window of payloads alive and verifies it too. Run under ThreadSanitizer as well.
//   early       negative control, deterministic: a retired chunk is recycled at once (early_reuse_for_test) ->
//               a live payload is overwritten by the next allocation; the content check must catch it.
//   early_race  negative control for TSan / ASan builds: the threaded run with early reuse. TSan reports the
//               owner's write against a consumer's read (WILL_FAIL test); ASan builds report use-after-poison.
#undef NDEBUG
#include "runtime/rec_arena.h"

#include <atomic>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace {
namespace ra = nwii::runtime::recarena;
using Payload = std::vector<uint8_t, ra::Alloc<uint8_t>>;

[[noreturn]] void fail(const std::string& what) {
    std::fprintf(stderr, "FAIL: %s\n", what.c_str());
    std::exit(1);
}
void require(bool ok, const std::string& what) {
    if (!ok) fail(what);
}

void fill(Payload& p, uint32_t seed) {
    for (size_t i = 0; i < p.size(); ++i) p[i] = static_cast<uint8_t>(seed * 131u + i * 7u + (seed >> 8));
}
bool intact(const Payload& p, uint32_t seed) {
    for (size_t i = 0; i < p.size(); ++i)
        if (p[i] != static_cast<uint8_t>(seed * 131u + i * 7u + (seed >> 8))) return false;
    return true;
}
Payload make(size_t n, uint32_t seed) {
    Payload p(n);
    fill(p, seed);
    return p;
}

struct Owning {  // a payload allocated from `a` (scope) without the global arenas
    ra::Arena* prev;
    explicit Owning(ra::Arena& a) : prev(ra::t_arena) { ra::t_arena = &a; }
    ~Owning() { ra::t_arena = prev; }
};

// deallocate_bytes finds arenas through recarena::arenas(); the tests' own arenas are freed directly instead, so
// the unit tests use the global arena of core 0 (initialised once) where a release goes through the allocator.
ra::Arena& global0(size_t cap) {
    static bool once = [cap] {
        ra::activate(1, cap);
        return true;
    }();
    (void)once;
    return ra::arena(0);
}

void test_unit() {
    ra::Arena& a = global0(4 * ra::kChunk);
    require(a.chunks_total() == 4, "cap 4 chunks");
    const auto s0 = a.stats.allocs.load();
    {
        Owning own(a);
        // 1. bump: payloads in one chunk, aligned, distinct
        std::vector<Payload> held;
        for (uint32_t i = 0; i < 64; ++i) held.push_back(make(100 + i, i));
        require(a.stats.allocs.load() - s0 == 64, "64 arena allocations");
        for (uint32_t i = 0; i < 64; ++i) {
            require(intact(held[i], i), "payload intact");
            require(reinterpret_cast<uintptr_t>(held[i].data()) % ra::kAlign == 0, "16-byte aligned");
            require(a.owns(held[i].data()), "payload from the region");
        }
        // 2. big payload: heap, counted
        const auto big0 = a.stats.fallback_big.load();
        Payload big = make(ra::kBigLimit + 1, 7);
        require(!a.owns(big.data()) && a.stats.fallback_big.load() == big0 + 1, "big payload falls back, counted");
        require(intact(big, 7), "big payload intact");
        // 3. fill every chunk while holding: cap fallback, contents intact
        const auto cap0 = a.stats.fallback_cap.load();
        std::vector<Payload> fillers;
        for (uint32_t i = 0; i < 4 * (ra::kChunk / 4096) + 8; ++i) fillers.push_back(make(4000, 1000 + i));
        require(a.stats.fallback_cap.load() > cap0, "cap reached: heap fallback counted");
        size_t heap = 0;
        for (uint32_t i = 0; i < fillers.size(); ++i) {
            require(intact(fillers[i], 1000 + i), "filler intact");
            heap += a.owns(fillers[i].data()) ? 0 : 1;
        }
        require(heap > 0, "some fillers on the heap");
        for (uint32_t i = 0; i < 64; ++i) require(intact(held[i], i), "held payloads survive the cap");
        // 4. reuse only after release: free everything, the owner moves on, chunks come back
        const auto reuse0 = a.stats.chunks_reused.load();
        fillers.clear();
        held.clear();
        a.retire_current();
        Payload again = make(200, 3);
        require(a.owns(again.data()), "after the releases the arena serves again");
        require(a.stats.chunks_reused.load() > reuse0, "a released chunk was reused");
        // 5. a chunk with one live payload is not reused
        Payload pin = make(64, 99);
        const uint8_t* pin_at = pin.data();
        a.retire_current();
        std::vector<Payload> more;
        for (uint32_t i = 0; i < 200; ++i) more.push_back(make(64, 2000 + i));
        require(intact(pin, 99) && pin.data() == pin_at, "pinned chunk untouched while its payload lives");
        for (auto& m : more)
            require(m.data() + m.size() <= pin_at || m.data() >= pin_at + 64, "no allocation over the pinned payload");
    }
    // 6. check mode: released bytes are poisoned
    a.set_poison(true);
    {
        Owning own(a);
        Payload p = make(48, 5);
        const uint8_t* at = p.data();
        p = Payload();  // release
#ifndef NWII_RECARENA_ASAN
        bool poisoned = true;
        for (int i = 0; i < 48; ++i) poisoned = poisoned && at[i] == 0xDD;
        require(poisoned, "check: released payload bytes are poisoned");
#else
        (void)at;
#endif
    }
    a.set_poison(false);
    std::printf("unit: allocs=%llu big=%llu cap=%llu new=%llu reuse=%llu frees=%llu\n",
                static_cast<unsigned long long>(a.stats.allocs.load()),
                static_cast<unsigned long long>(a.stats.fallback_big.load()),
                static_cast<unsigned long long>(a.stats.fallback_cap.load()),
                static_cast<unsigned long long>(a.stats.chunks_new.load()),
                static_cast<unsigned long long>(a.stats.chunks_reused.load()),
                static_cast<unsigned long long>(a.stats.frees.load()));
}

struct Item {
    Payload p;
    uint32_t seed;
};
struct Queue {
    std::mutex m;
    std::condition_variable cv;
    std::deque<Item> q;
    bool done = false;
};

// Owner allocates; consumers verify + release. Returns the number of corrupt payloads seen.
uint64_t run_threads(uint32_t items, bool early) {
    ra::Arena& a = global0(4 * ra::kChunk);
    ra::Arena::early_reuse_for_test().store(early);
    std::atomic<uint64_t> bad{0}, seen{0};
    Queue qs[2];
    std::vector<std::thread> consumers;
    for (int c = 0; c < 2; ++c)
        consumers.emplace_back([&, c] {
            for (;;) {
                Item it;
                {
                    std::unique_lock l(qs[c].m);
                    qs[c].cv.wait(l, [&] { return !qs[c].q.empty() || qs[c].done; });
                    if (qs[c].q.empty()) return;
                    it = std::move(qs[c].q.front());
                    qs[c].q.pop_front();
                }
                // hold it a little (a replay walking the list), read twice
                for (int r = 0; r < 2; ++r)
                    if (!intact(it.p, it.seed)) {
                        bad.fetch_add(1);
                        break;
                    }
                seen.fetch_add(1);
            }  // `it` released here, on the consumer thread
        });
    {
        Owning own(a);
        std::deque<Item> window;  // payloads the owner keeps (the current frame's lists)
        for (uint32_t i = 0; i < items; ++i) {
            Item it{make(16 + (i * 37) % 900, i), i};
            if (i % 5 == 0) {
                window.push_back(std::move(it));
                if (window.size() > 24) {
                    if (!intact(window.front().p, window.front().seed)) bad.fetch_add(1);
                    window.pop_front();
                }
            } else {
                auto& q = qs[i & 1];
                std::lock_guard l(q.m);
                q.q.push_back(std::move(it));
                q.cv.notify_one();
            }
            if (early && i % 64 == 63) a.retire_current();
        }
        for (auto& w : window)
            if (!intact(w.p, w.seed)) bad.fetch_add(1);
    }
    for (auto& q : qs) {
        std::lock_guard l(q.m);
        q.done = true;
        q.cv.notify_all();
    }
    for (auto& t : consumers) t.join();
    ra::Arena::early_reuse_for_test().store(false);
    std::printf("threads%s: items=%u consumed=%llu bad=%llu allocs=%llu cap_fallback=%llu reuse=%llu\n",
                early ? " (early reuse)" : "", items, static_cast<unsigned long long>(seen.load()),
                static_cast<unsigned long long>(bad.load()), static_cast<unsigned long long>(a.stats.allocs.load()),
                static_cast<unsigned long long>(a.stats.fallback_cap.load()),
                static_cast<unsigned long long>(a.stats.chunks_reused.load()));
    return bad.load();
}

void test_early() {
    ra::Arena& a = global0(4 * ra::kChunk);
    ra::Arena::early_reuse_for_test().store(true);
    uint64_t bad = 0;
    {
        Owning own(a);
        Payload live = make(256, 11);  // e.g. a recording still in the table
        a.retire_current();            // the owner moves on: with the control the chunk is recycled at once
        Payload next = make(256, 12);  // lands on live's bytes
        bad += intact(live, 11) ? 0 : 1;
    }
    ra::Arena::early_reuse_for_test().store(false);
    std::printf("early (deterministic): live payload overwritten = %llu\n", static_cast<unsigned long long>(bad));
    require(bad == 1, "negative control: early reuse is caught by the content check");
}
}  // namespace

int main(int argc, char** argv) {
    const std::string mode = argc > 1 ? argv[1] : "unit";
#if defined(__has_feature)
#if __has_feature(thread_sanitizer)
    constexpr uint32_t kItems = 20000;
#else
    constexpr uint32_t kItems = 200000;
#endif
#else
    constexpr uint32_t kItems = 200000;
#endif
    if (mode == "unit") test_unit();
    else if (mode == "threads") require(run_threads(kItems, false) == 0, "threads: no payload corrupted");
    else if (mode == "early") test_early();
    else if (mode == "early_race") {
        // sanitizer control: only TSan (race) / ASan (use-after-poison) can fail it; content damage is printed
        const uint64_t bad = run_threads(kItems, true);
        std::printf("early_race: bad=%llu (exit 0 unless a sanitizer reports)\n", static_cast<unsigned long long>(bad));
        return 0;
    } else {
        std::fprintf(stderr, "usage: rec_arena_unit_test unit|threads|early|early_race\n");
        return 2;
    }
    std::printf("rec_arena_unit_test %s: ok\n", mode.c_str());
    return 0;
}
