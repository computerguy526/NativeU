// nxmem (2026-12-22): guest memory window for an NRO (no system resource). Platform-neutral parts, unit-tested on
// the host (platform/switch/tests/nx_guest_window_test.cpp); the svc calls are in nx_platform.cpp.
//
// Why: an hbmenu NRO under title takeover runs with the taken-over title's NPDM, system resource 0, so
// svcMapPhysicalMemory is refused and memory.cpp falls back to its paged store: every guest access goes out of
// line through an 8 MiB page table. The arena (attribute table + 4 GiB, base + offset, inline accessors like the
// Mac) only needs *some* way to back pieces of a reserved range. Without a system resource the way is code memory,
// as the XenonRecomp "-nx" ports and SwitchWakerHD do: heap memory (the libnx heap holds all free memory under
// hbloader) is aliased into a reserved range of the code region with svcMapProcessCodeMemory and made RW with
// svcSetProcessMemoryPermission. Physical memory is not double counted: the heap pages are moved, not copied.
//
// Words (env.txt):
//   NWIIU_NX_GUEST_WINDOW = 0 (default: old behaviour) | 1 / auto (svcMapPhysicalMemory if there is a system
//                           resource, else code memory) | codemem (code memory only) | physical (physical only)
//   NWIIU_NX_WINDOW_COMMIT = touch (default with the word on: back 2 MiB granules on first use) | map (back every
//                           guest mapping whole at map(): the nxm1 behaviour, ~1.35 GiB for Yoshi)
// The word on implies NWIIU_GMEM_FAST=1 (fast arena) unless env.txt sets it, and NWIIU_NX_WINDOW=none is ignored.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

namespace nwii::nx {

enum class GuestWindowKind : uint8_t { off, automatic, codemem, physical };

struct GuestWindowConfig {
    GuestWindowKind kind{GuestWindowKind::off};
    bool commit_on_touch{false};  // memory_commit.h policy touch (else map)
    bool try_physical() const { return kind == GuestWindowKind::automatic || kind == GuestWindowKind::physical; }
    bool try_codemem() const { return kind == GuestWindowKind::automatic || kind == GuestWindowKind::codemem; }
    bool on() const { return kind != GuestWindowKind::off; }
};

inline GuestWindowConfig parse_guest_window(const char* word, const char* commit) {
    GuestWindowConfig c;
    if (word == nullptr || word[0] == '\0' || std::strcmp(word, "0") == 0 || std::strcmp(word, "off") == 0) {
        c.kind = GuestWindowKind::off;
    } else if (std::strcmp(word, "codemem") == 0) {
        c.kind = GuestWindowKind::codemem;
    } else if (std::strcmp(word, "physical") == 0) {
        c.kind = GuestWindowKind::physical;
    } else {
        c.kind = GuestWindowKind::automatic;  // "1", "auto", anything else that is not off
    }
    // Off: the old nxm1 window (NWIIU_NX_WINDOW=eager with a system resource) keeps committing whole mappings.
    c.commit_on_touch = c.on() && !(commit != nullptr && std::strcmp(commit, "map") == 0);
    return c;
}

// Backing memory for code-memory commits: 2 MiB-aligned pieces carved in order out of large heap slabs, so the
// source side of consecutive commits stays one contiguous heap range (fewer kernel memory blocks than one
// allocation per granule; the kernel merges neighbouring blocks with equal state). Slabs are never returned to the
// heap while the window lives (the kernel owns their pages once aliased). Alloc = void*(size_t align, size_t bytes).
template <typename Alloc>
class BackingSlab {
public:
    BackingSlab(Alloc alloc, uint64_t granule, uint64_t slab_bytes)
        : alloc_(alloc), granule_(granule), slab_(slab_bytes < granule ? granule : slab_bytes) {}

    // `bytes` (a multiple of the granule) of backing, granule-aligned; nullptr when the heap is out of memory.
    uint8_t* take(uint64_t bytes) {
        if (bytes == 0 || bytes % granule_ != 0) return nullptr;
        if (cursor_ == nullptr || left_ < bytes) {
            // A new slab: the usual size, or exactly the request when it is larger or the usual size does not fit.
            uint64_t want = bytes > slab_ ? bytes : slab_;
            auto* fresh = static_cast<uint8_t*>(alloc_(static_cast<size_t>(granule_), static_cast<size_t>(want)));
            if (fresh == nullptr && want != bytes) {
                want = bytes;
                fresh = static_cast<uint8_t*>(alloc_(static_cast<size_t>(granule_), static_cast<size_t>(want)));
            }
            if (fresh == nullptr) return nullptr;
            slabs_.push_back({fresh, want});
            wasted_ += left_;  // the tail of the previous slab stays unused (still heap, never aliased)
            cursor_ = fresh;
            left_ = want;
        }
        uint8_t* out = cursor_;
        cursor_ += bytes;
        left_ -= bytes;
        taken_ += bytes;
        return out;
    }
    // A piece that could not be mapped goes back if it is the last one taken (the common failure case).
    void give_back(uint8_t* piece, uint64_t bytes) {
        if (piece + bytes == cursor_) {
            cursor_ = piece;
            left_ += bytes;
            taken_ -= bytes;
        }
    }
    struct Slab {
        uint8_t* base;
        uint64_t bytes;
    };
    const std::vector<Slab>& slabs() const { return slabs_; }
    uint64_t taken_bytes() const { return taken_; }
    uint64_t reserved_bytes() const {
        uint64_t total = 0;
        for (const Slab& s : slabs_) total += s.bytes;
        return total;
    }
    uint64_t wasted_bytes() const { return wasted_; }

private:
    Alloc alloc_;
    uint64_t granule_;
    uint64_t slab_;
    uint8_t* cursor_{};
    uint64_t left_{};
    uint64_t taken_{};
    uint64_t wasted_{};
    std::vector<Slab> slabs_;
};

// One svcMapProcessCodeMemory piece (for svcUnmapProcessCodeMemory at release).
struct CodeMemPiece {
    uint64_t dst;  // window address
    uint64_t src;  // heap backing
    uint64_t bytes;
};

}  // namespace nwii::nx
