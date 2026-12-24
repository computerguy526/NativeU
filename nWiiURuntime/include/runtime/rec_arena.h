#pragma once

// nxrecalloc NWIIU_NX_GX2_REC_ARENA=1|check (default off, only with NWIIU_GX2_REC active): per-Cafe-core payload
// arenas for recorded display-list commands (RecordedDisplayListCommand::data).
//
// Why: with REC the three recording cores append commands without any lock, and every payload command allocated
// its data vector from the host heap. The heap lock then serialised them (+4.7 ms/f malloc on the rig, nxgx2cap).
//
// How:
//  - One region per Cafe core, allocated once (cap NWIIU_NX_GX2_REC_ARENA_KB, default 4096 KiB per core) and never
//    freed (payloads of destroyed machines may still be released later). The region is cut into 32-KiB chunks.
//  - Only the host thread serving a core allocates from its arena (REC's invariant: the worker -> core map is
//    static; enforced by RecorderSlots / gx2rec-check). Allocation = bump inside the current chunk + one relaxed
//    increment of the chunk's live count. No lock, no heap call.
//  - Any thread releases a payload: one atomic decrement. The thread that drops a chunk's count to 0 pushes the
//    chunk on the owner's lock-free return list (Treiber push; the owner takes the whole list with one exchange,
//    so there is no ABA). The owner's own reference keeps the current chunk alive until it moves on.
//    So a chunk is reused only after every payload in it was released (acq_rel on the count gives TSan and the
//    hardware the happens-before from the last reader's free to the owner's next write).
//  - Bounded: a payload larger than kBigLimit, or no free chunk within the cap, falls back to operator new
//    (counted: fallback_big / fallback_cap). deallocate() tells the two apart by the region's address range.
//  - Scope: the allocator only uses an arena inside a recarena::Scope (record_display_list_command, the COPY_REPLAY
//    append of GX2CopyDisplayList). Every other copy of a command (save-state load, tests, replays) uses the heap.
//  - check: freed payload bytes are poisoned (0xDD), so a reader of a released payload sees garbage.
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <new>
#include <string>

#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define NWII_RECARENA_ASAN 1
#endif
#endif
#if !defined(NWII_RECARENA_ASAN) && defined(__SANITIZE_ADDRESS__)
#define NWII_RECARENA_ASAN 1
#endif
#ifdef NWII_RECARENA_ASAN
#include <sanitizer/asan_interface.h>
#define NWII_RECARENA_POISON(p, n) ASAN_POISON_MEMORY_REGION((p), (n))
#define NWII_RECARENA_UNPOISON(p, n) ASAN_UNPOISON_MEMORY_REGION((p), (n))
#else
#define NWII_RECARENA_POISON(p, n) ((void)(p), (void)(n))
#define NWII_RECARENA_UNPOISON(p, n) ((void)(p), (void)(n))
#endif

namespace nwii::runtime::recarena {

inline constexpr size_t kChunk = 32 * 1024;
inline constexpr size_t kBigLimit = 8 * 1024;
inline constexpr size_t kAlign = 16;
inline constexpr uint32_t kNone = ~0u;
inline constexpr size_t kCores = 3;

struct Stats {
    std::atomic<uint64_t> allocs{}, bytes{}, frees{}, fallback_big{}, fallback_cap{}, chunks_new{}, chunks_reused{};
    std::atomic<uint64_t> foreign{};  // check: allocations by a thread other than the arena's owner (must stay 0)
};
// Gx2Runtime's buffer pools (GX2EndDisplayList): heap reserves for want of a fitting pooled buffer, buffers freed
// because the pool was full.
struct Counters {
    std::atomic<uint64_t> end_heap{}, vec_dropped{};
};
inline Counters& counters() {
    static Counters c;
    return c;
}
inline thread_local char t_thread_tag = 0;  // its address names the calling thread (owner check)

class Arena {
public:
    // Once, before the owner allocates (single-threaded setup; later calls are no-ops).
    void init(size_t cap_bytes) {
        if (base_.load(std::memory_order_acquire) != nullptr) return;
        const size_t n = cap_bytes / kChunk;
        if (n == 0) return;
        chunks_ = std::unique_ptr<Chunk[]>(new Chunk[n]);
        count_ = static_cast<uint32_t>(n);
        auto* region = static_cast<uint8_t*>(::operator new(n * kChunk, std::align_val_t{64}));
        end_ = region + n * kChunk;
        NWII_RECARENA_POISON(region, n * kChunk);  // ASan builds: only live payloads are addressable
        base_.store(region, std::memory_order_release);
    }
    bool ready() const { return base_.load(std::memory_order_relaxed) != nullptr; }
    bool owns(const void* p) const {
        const uint8_t* b = base_.load(std::memory_order_acquire);
        const auto* q = static_cast<const uint8_t*>(p);
        return b != nullptr && q >= b && q < end_;
    }

    // Owner thread only. nullptr = fall back to the heap (counted).
    void* alloc(size_t n) {
        if (n == 0) n = 1;
        if (poison_) check_owner();
        if (n > kBigLimit) {
            stats.fallback_big.fetch_add(1, std::memory_order_relaxed);
            return nullptr;
        }
        const size_t need = (n + kAlign - 1) & ~(kAlign - 1);
        if (cur_ == kNone || bump_ + need > kChunk) {
            if (!next_chunk()) {
                stats.fallback_cap.fetch_add(1, std::memory_order_relaxed);
                return nullptr;
            }
        }
        uint8_t* p = base_.load(std::memory_order_relaxed) + size_t{cur_} * kChunk + bump_;
        bump_ += static_cast<uint32_t>(need);
        NWII_RECARENA_UNPOISON(p, n);
        chunks_[cur_].refs.fetch_add(1, std::memory_order_relaxed);
        stats.allocs.fetch_add(1, std::memory_order_relaxed);
        stats.bytes.fetch_add(need, std::memory_order_relaxed);
        return p;
    }
    // Any thread.
    void free(void* p, size_t n) {
        const uint32_t c = chunk_of(p);
        if (poison_) std::memset(p, 0xDD, n);
        NWII_RECARENA_POISON(p, n);
        stats.frees.fetch_add(1, std::memory_order_relaxed);
        release(c);
    }

    // Chunks the owner can hand out without waiting for a release (tests / census).
    uint32_t chunks_total() const { return count_; }
    uint32_t chunks_fresh_left() const { return count_ - fresh_; }
    void set_poison(bool on) { poison_ = on; }
    // A new set of host threads (run_host_threads / tests): the next allocating thread becomes the owner.
    void reset_owner() { owner_.store(0, std::memory_order_relaxed); }
    // Negative control (rec_arena_test early): a retired chunk is recycled at once, live payloads or not.
    static std::atomic<bool>& early_reuse_for_test() {
        static std::atomic<bool> v{false};
        return v;
    }
    // Owner thread, between runs (tests): forget the current chunk so the next alloc takes a new one.
    void retire_current() {
        if (cur_ != kNone) {
            const uint32_t c = cur_;
            cur_ = kNone;
            if (early_reuse_for_test().load(std::memory_order_relaxed)) {
                push_private(c);
                return;
            }
            release(c);
        }
    }

    Stats stats;

private:
    struct alignas(64) Chunk {
        std::atomic<uint32_t> refs{0};
        std::atomic<uint32_t> next{kNone};
    };
    uint32_t chunk_of(const void* p) const {
        return static_cast<uint32_t>((static_cast<const uint8_t*>(p) - base_.load(std::memory_order_relaxed)) /
                                     kChunk);
    }
    void release(uint32_t c) {
        if (chunks_[c].refs.fetch_sub(1, std::memory_order_acq_rel) != 1) return;
        if (early_reuse_for_test().load(std::memory_order_relaxed)) return;  // already recycled at retire
        // Last reference: back to the owner (lock-free push, many producers).
        uint32_t head = returned_.load(std::memory_order_relaxed);
        do {
            chunks_[c].next.store(head, std::memory_order_relaxed);
        } while (!returned_.compare_exchange_weak(head, c, std::memory_order_release, std::memory_order_relaxed));
    }
    void push_private(uint32_t c) {
        chunks_[c].next.store(private_, std::memory_order_relaxed);
        private_ = c;
    }
    bool next_chunk() {
        retire_current();
        if (private_ == kNone) private_ = returned_.exchange(kNone, std::memory_order_acquire);
        uint32_t c = kNone;
        if (private_ != kNone) {
            c = private_;
            private_ = chunks_[c].next.load(std::memory_order_relaxed);
            stats.chunks_reused.fetch_add(1, std::memory_order_relaxed);
        } else if (fresh_ < count_) {
            c = fresh_++;
            stats.chunks_new.fetch_add(1, std::memory_order_relaxed);
        } else {
            return false;
        }
        chunks_[c].refs.store(1, std::memory_order_relaxed);  // the owner's reference while it is current
        cur_ = c;
        bump_ = 0;
        return true;
    }

    void check_owner() {
        const auto me = reinterpret_cast<uintptr_t>(&t_thread_tag);
        uintptr_t expected = 0;
        if (owner_.compare_exchange_strong(expected, me, std::memory_order_relaxed) || expected == me) return;
        if (stats.foreign.fetch_add(1, std::memory_order_relaxed) < 8)
            std::fprintf(stderr, "recarena-check: arena allocation by a second host thread\n");
    }
    std::atomic<uintptr_t> owner_{0};
    std::atomic<uint8_t*> base_{nullptr};
    uint8_t* end_{};
    std::unique_ptr<Chunk[]> chunks_;
    uint32_t count_{};
    bool poison_{};
    // owner-only
    uint32_t cur_{kNone}, bump_{}, fresh_{}, private_{kNone};
    alignas(64) std::atomic<uint32_t> returned_{kNone};
};

// Process-lifetime arenas (never destroyed: payloads may outlive any machine).
inline Arena* arenas() {
    static Arena* a = new Arena[kCores];
    return a;
}
inline Arena& arena(size_t core) { return arenas()[core]; }

// 0 = off, 1 = on, 2 = check (poison on free). Set by run_host_threads (needs REC active) or by tests.
inline std::atomic<int>& active_storage() {
    static std::atomic<int> v{0};
    return v;
}
inline std::atomic<bool>& any_ready() {
    static std::atomic<bool> v{false};
    return v;
}
inline int active() { return active_storage().load(std::memory_order_relaxed); }

// -1 = follow NWIIU_NX_GX2_REC_ARENA, else forced (tests).
inline std::atomic<int>& word_override() {
    static std::atomic<int> v{-1};
    return v;
}
// NWIIU_NX_GX2_REC_ARENA: 0 off, 1 on, 2 check.
inline int word() {
    const int forced = word_override().load(std::memory_order_relaxed);
    if (forced >= 0) return forced;
    static const int level = [] {
        const char* v = std::getenv("NWIIU_NX_GX2_REC_ARENA");
        if (v == nullptr) return 0;
        if (std::strcmp(v, "1") == 0) return 1;
        if (std::strcmp(v, "check") == 0) return 2;
        return 0;
    }();
    return level;
}
inline size_t cap_bytes() {
    static const size_t cap = [] {
        const char* v = std::getenv("NWIIU_NX_GX2_REC_ARENA_KB");
        long long kb = v != nullptr ? std::atoll(v) : 4096;
        if (kb < 64) kb = 64;
        if (kb > 262144) kb = 262144;
        return static_cast<size_t>(kb) * 1024;
    }();
    return cap;
}
// Turn the arenas on (level 1|2) or off (0). Single-threaded setup: before the host workers start.
inline void activate(int level, size_t cap = 0) {
    if (level != 0) {
        for (size_t c = 0; c < kCores; ++c) {
            arena(c).init(cap != 0 ? cap : cap_bytes());
            arena(c).set_poison(level == 2);
            arena(c).reset_owner();
        }
        any_ready().store(true, std::memory_order_release);
    }
    active_storage().store(level, std::memory_order_relaxed);
}

inline thread_local Arena* t_arena = nullptr;
// Test probe: depth of the recording hot path on this thread (record_display_list_command, the COPY_REPLAY
// append, GX2EndDisplayList). rec_arena_test's operator new counts heap calls made inside it.
inline thread_local uint32_t t_hot = 0;
struct Hot {
    Hot() { ++t_hot; }
    ~Hot() { --t_hot; }
    Hot(const Hot&) = delete;
    Hot& operator=(const Hot&) = delete;
};

// Payload allocations of this thread go to `core`'s arena while the scope lives (when active).
struct Scope {
    Arena* prev;
    explicit Scope(uint32_t core) : prev(t_arena) {
        t_arena = active() != 0 && core < kCores ? &arena(core) : nullptr;
    }
    ~Scope() { t_arena = prev; }
    Scope(const Scope&) = delete;
    Scope& operator=(const Scope&) = delete;
};

inline void* allocate_bytes(size_t n) {
    if (Arena* a = t_arena) {
        if (void* p = a->alloc(n)) return p;
    }
    return ::operator new(n);
}
inline void deallocate_bytes(void* p, size_t n) {
    if (p == nullptr) return;
    if (any_ready().load(std::memory_order_relaxed)) {
        Arena* a = arenas();
        for (size_t c = 0; c < kCores; ++c)
            if (a[c].owns(p)) {
                a[c].free(p, n);
                return;
            }
    }
    ::operator delete(p);
}

// Stateless allocator: all instances are equal (moves steal storage, copies allocate via the calling thread).
template <class T>
struct Alloc {
    using value_type = T;
    using is_always_equal = std::true_type;
    Alloc() noexcept = default;
    template <class U>
    Alloc(const Alloc<U>&) noexcept {}
    T* allocate(size_t n) { return static_cast<T*>(allocate_bytes(n * sizeof(T))); }
    void deallocate(T* p, size_t n) noexcept { deallocate_bytes(p, n * sizeof(T)); }
    template <class U>
    bool operator==(const Alloc<U>&) const noexcept { return true; }
};

// Census suffix (per report; deltas of the cumulative counters): " recarena=alloc:<n/f>,big:..,cap:..,
// new:..,reuse:..,free:..,fresh_left:c0/c1/c2". Empty when off.
inline std::string census(double frames) {
    if (active() == 0 || frames <= 0) return {};
    static uint64_t last[10]{};
    uint64_t now[10]{};
    for (size_t c = 0; c < kCores; ++c) {
        const Stats& s = arena(c).stats;
        now[0] += s.allocs.load(std::memory_order_relaxed);
        now[1] += s.fallback_big.load(std::memory_order_relaxed);
        now[2] += s.fallback_cap.load(std::memory_order_relaxed);
        now[3] += s.chunks_new.load(std::memory_order_relaxed);
        now[4] += s.chunks_reused.load(std::memory_order_relaxed);
        now[5] += s.frees.load(std::memory_order_relaxed);
        now[6] += s.bytes.load(std::memory_order_relaxed);
        now[9] += s.foreign.load(std::memory_order_relaxed);
    }
    now[7] = counters().end_heap.load(std::memory_order_relaxed);
    now[8] = counters().vec_dropped.load(std::memory_order_relaxed);
    char buf[320];
    std::snprintf(buf, sizeof buf,
                  " recarena=alloc:%.1f,kb:%.1f,big:%.1f,cap:%.1f,new:%.1f,reuse:%.1f,free:%.1f,end_heap:%.1f,"
                  "vec_drop:%.1f,foreign:%llu,fresh_left:%u/%u/%u",
                  (now[0] - last[0]) / frames, (now[6] - last[6]) / 1024.0 / frames, (now[1] - last[1]) / frames,
                  (now[2] - last[2]) / frames, (now[3] - last[3]) / frames, (now[4] - last[4]) / frames,
                  (now[5] - last[5]) / frames, (now[7] - last[7]) / frames, (now[8] - last[8]) / frames,
                  static_cast<unsigned long long>(now[9]), arena(0).chunks_fresh_left(), arena(1).chunks_fresh_left(),
                  arena(2).chunks_fresh_left());
    for (int i = 0; i < 10; ++i) last[i] = now[i];
    return buf;
}

}  // namespace nwii::runtime::recarena
