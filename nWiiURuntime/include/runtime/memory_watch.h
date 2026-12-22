#pragma once
// sogpu (2026-12-22): access watch on whole guest pages (arena memory only).
//
// A watched page loses its fast read/write bits, so every guest load / store /
// byte copy on it takes GuestMemory's checked path, which calls the installed
// watch function before the access (any thread; the callee filters). Pages
// stay watched. Used by NWIIU_SO_GUEST_SYNC / NWIIU_SO_AUDIT (so_guest.h).
//
// Kept out of memory.h on purpose: memory.h is in the header closure of the
// generated native shards (tools/wiiu_build_helper.py shard identity), so any
// edit there forces a full native rebuild of every title tree. The page bits
// are set through an explicit specialization of GuestMemory::visit_bytes for
// the tag type below (defined in memory.cpp, where the attribute table is),
// and the watch function is a process-wide hook read by the checked path.

#include "runtime/memory.h"

#include <cstdint>

namespace nwii::runtime {

using GuestAccessWatchFn = void (*)(void* ctx, uint32_t address, uint32_t size, uint32_t pc, bool write);

// Process-wide hook (nullptr = off). Set before the first watched page.
void set_guest_access_watch(GuestAccessWatchFn fn, void* ctx);

// Tag: memory.visit_bytes(address, size, 0, WatchPages{}) marks the pages of
// [address, address + size) watched (fn is not called with bytes). Returns
// false when the memory cannot watch (no arena, flat or callback-backed).
struct WatchPages {};
// Tag: memory.visit_bytes(address, 1, 0, PageWatched{}) = is that page watched.
struct PageWatched {};

template <>
bool GuestMemory::visit_bytes<WatchPages>(uint32_t address, uint64_t size, uint32_t pc, WatchPages&& tag) const;
template <>
bool GuestMemory::visit_bytes<PageWatched>(uint32_t address, uint64_t size, uint32_t pc, PageWatched&& tag) const;

inline bool watch_guest_pages(GuestMemory& memory, uint32_t address, uint32_t size) {
    return memory.visit_bytes(address, size, 0, WatchPages{});
}
inline bool guest_page_watched(const GuestMemory& memory, uint32_t address) {
    return memory.visit_bytes(address, 1, 0, PageWatched{});
}

}  // namespace nwii::runtime
