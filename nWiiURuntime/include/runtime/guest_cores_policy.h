#pragma once
// multicore2 (2026-12-23): the serial fast paths of the generated shards with parallel guest cores.
//
// The shard headers ppc_integer_region.h (integer regions, generated with NWIIU_INTEGER_REGIONS=1) and
// counted_copy.h (counted byte copies, NWIIU_COPY_LOOPS=1) turn themselves off when NWIIU_HOST_THREADS is non-zero
// (upstream 755ab79b, no reason given). Both borrow guest bytes after a page check (region_span / validate_range)
// and then write through the arena without a second check. That is the same check-then-access as every inline
// guest load/store (GuestMemory::load_hot/store_hot), only over a few more instructions, and it is safe with other
// host threads running guest code because:
//   - the arena is one host mapping that is never unmapped or decommitted while the guest runs;
//   - a page's fast bits are cleared only by map() on a page that is NOT wholly covered (a fully mapped fast page
//     cannot be remapped: overlapping maps throw), and by the page watch (memory_watch.h);
//   - the page watch is installed only by NWIIU_SO_GUEST_SYNC / NWIIU_SO_AUDIT (stream-out audit), whose callback
//     already assumes one guest host thread.
// So with parallel cores the fast paths stay on unless a page watch can be installed, or NWIIU_GUEST_CORES_FAST=0.
// Machine exports the answer to the shard headers as NWIIU_HOST_THREADS (0 = fast paths on), so the shard headers
// (and the shard genid) are unchanged.

#include <cstring>

namespace nwii::runtime::guestcores {

inline bool word_on(const char* v) { return v != nullptr && v[0] != '\0' && std::strcmp(v, "0") != 0; }

// fast_word = NWIIU_GUEST_CORES_FAST (default on), so_guest_sync / so_audit = the page-watch words.
inline bool serial_fast_paths_ok(const char* fast_word, const char* so_guest_sync, const char* so_audit) {
    if (fast_word != nullptr && std::strcmp(fast_word, "0") == 0) return false;
    return !word_on(so_guest_sync) && !word_on(so_audit);
}

// Value Machine exports as NWIIU_HOST_THREADS for the shard headers when NWIIU_GUEST_CORES chose the scheduler.
inline unsigned shard_host_threads_word(unsigned host_threads, bool fast_paths_ok) {
    return host_threads == 0 || fast_paths_ok ? 0u : host_threads;
}

}  // namespace nwii::runtime::guestcores
