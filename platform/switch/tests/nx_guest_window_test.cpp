// nxmem (2026-12-22): nx/guest_window.h (word parsing, code-memory backing slabs). Synthetic data only.
#include "nx/guest_window.h"

#include <cstdio>
#include <cstdlib>
#include <vector>

namespace {
int g_failures = 0;
void check(bool ok, const char* what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++g_failures;
    }
}

using nwii::nx::BackingSlab;
using nwii::nx::GuestWindowKind;
using nwii::nx::parse_guest_window;

void test_words() {
    check(!parse_guest_window(nullptr, nullptr).on(), "unset = off");
    check(!parse_guest_window("0", "touch").on(), "0 = off");
    check(!parse_guest_window("", nullptr).on(), "empty = off");
    check(!parse_guest_window(nullptr, nullptr).commit_on_touch, "off: whole-mapping commits (nxm1 behaviour)");
    const auto a = parse_guest_window("1", nullptr);
    check(a.kind == GuestWindowKind::automatic && a.try_physical() && a.try_codemem(), "1 = physical then codemem");
    check(a.commit_on_touch, "on: touch by default");
    check(!parse_guest_window("1", "map").commit_on_touch, "NWIIU_NX_WINDOW_COMMIT=map");
    check(parse_guest_window("1", "touch").commit_on_touch, "NWIIU_NX_WINDOW_COMMIT=touch");
    const auto c = parse_guest_window("codemem", nullptr);
    check(c.try_codemem() && !c.try_physical(), "codemem only");
    const auto p = parse_guest_window("physical", nullptr);
    check(p.try_physical() && !p.try_codemem(), "physical only");
    check(parse_guest_window("auto", nullptr).kind == GuestWindowKind::automatic, "auto");
}

struct FakeHeap {
    static std::vector<std::pair<size_t, size_t>> calls;  // (align, bytes)
    static size_t budget;                                 // bytes left
    static std::vector<void*> blocks;
    static void* alloc(size_t align, size_t bytes) {
        calls.push_back({align, bytes});
        if (bytes > budget) return nullptr;
        budget -= bytes;
        void* p = std::aligned_alloc(align, bytes);
        blocks.push_back(p);
        return p;
    }
    static void reset(size_t b) {
        for (void* p : blocks) std::free(p);
        blocks.clear();
        calls.clear();
        budget = b;
    }
};
std::vector<std::pair<size_t, size_t>> FakeHeap::calls;
size_t FakeHeap::budget = 0;
std::vector<void*> FakeHeap::blocks;

constexpr uint64_t G = 0x200000;  // 2 MiB granule

void test_slab_carving() {
    FakeHeap::reset(size_t{1} << 30);
    BackingSlab<void* (*)(size_t, size_t)> s(FakeHeap::alloc, G, 8 * G);
    uint8_t* a = s.take(G);
    uint8_t* b = s.take(2 * G);
    uint8_t* c = s.take(G);
    check(a != nullptr && b == a + G && c == b + 2 * G, "consecutive pieces are contiguous in one slab");
    check(FakeHeap::calls.size() == 1 && FakeHeap::calls[0].first == G && FakeHeap::calls[0].second == 8 * G,
          "one 2 MiB-aligned slab");
    check(reinterpret_cast<uintptr_t>(a) % G == 0, "pieces granule-aligned");
    check(s.take(G + 1) == nullptr && s.take(0) == nullptr, "only granule multiples");
    uint8_t* d = s.take(5 * G);  // 4 left in the slab: new slab, tail wasted
    check(d != nullptr && FakeHeap::calls.size() == 2, "a request larger than the rest opens a new slab");
    check(s.wasted_bytes() == 4 * G, "the tail of the old slab is counted as wasted");
    uint8_t* e = s.take(20 * G);  // larger than a slab: own slab of exactly that size
    check(e != nullptr && FakeHeap::calls.back().second == 20 * G, "oversized request = own slab");
    check(s.taken_bytes() == (1 + 2 + 1 + 5 + 20) * G, "taken");
    check(s.reserved_bytes() == (8 + 8 + 20) * G, "reserved");
    check(s.slabs().size() == 3, "slab list (for release)");
}

void test_slab_low_memory() {
    FakeHeap::reset(3 * G);
    BackingSlab<void* (*)(size_t, size_t)> s(FakeHeap::alloc, G, 8 * G);
    uint8_t* a = s.take(G);  // 8 G slab does not fit: falls back to exactly 1 G
    check(a != nullptr && FakeHeap::calls.size() == 2 && FakeHeap::calls[1].second == G, "fallback to the exact size");
    check(s.take(2 * G) != nullptr, "the last 2 granules");
    check(s.take(G) == nullptr, "out of memory = nullptr");
}

void test_give_back() {
    FakeHeap::reset(size_t{1} << 30);
    BackingSlab<void* (*)(size_t, size_t)> s(FakeHeap::alloc, G, 8 * G);
    uint8_t* a = s.take(G);
    uint8_t* b = s.take(G);
    s.give_back(b, G);  // a failed map returns its piece
    check(s.take(G) == b, "the returned piece is reused");
    s.give_back(a, G);  // not the last piece: ignored
    check(s.take(G) == b + G, "only the last piece can go back");
    check(s.taken_bytes() == 3 * G, "taken after give_back");
}
}  // namespace

int main() {
    test_words();
    test_slab_carving();
    test_slab_low_memory();
    test_give_back();
    FakeHeap::reset(0);
    if (g_failures == 0) std::printf("nx_guest_window_test: ok\n");
    return g_failures == 0 ? 0 : 1;
}
