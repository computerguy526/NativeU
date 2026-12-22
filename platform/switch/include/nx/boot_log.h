// nxhwdbg: boot breadcrumbs that survive a console reset. Each mark is one line appended to
// sdmc:/nxport/<slug>_boot.txt with open + write + fflush + fsync (fsFileFlush) + close, so the FAT size of the file is
// committed on the card before the next step runs (a plain fflush leaves the size at 0 until the file is closed: the
// first hardware try 2026-12-22 left three 0-byte logs). Pure helpers here (host-tested); the writer is nx::boot_mark.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>

namespace nwii::nx::bootlog {

struct MemSnap {
    uint64_t total{}, used{};        // svcGetInfo TotalMemorySize / UsedMemorySize
    uint64_t heap_in_use{};          // mallinfo().uordblks (0 before malloc is usable)
    uint64_t system_resource{};      // SystemResourceSizeTotal
    uint64_t alias_region{};         // AliasRegionSize
};

// "B<seq> +<ms>ms <stage> | mem used/total=<u>/<t> MiB free=<f> MiB heap=<h> MiB [sysres=<k> KiB alias=<a> MiB]"
// The sysres/alias tail only when `full` (first mark of a run, window/device stages). Returns the length written
// (always NUL-terminated, truncated to `cap`).
inline int format_line(char* out, size_t cap, unsigned seq, uint64_t ms, const char* stage, const MemSnap& m, bool full) {
    if (cap == 0) return 0;
    const unsigned long long t = m.total >> 20, u = m.used >> 20;
    const unsigned long long f = m.total > m.used ? (m.total - m.used) >> 20 : 0;
    int n = std::snprintf(out, cap, "B%03u +%llums %s | mem used/total=%llu/%llu MiB free=%llu MiB heap=%llu MiB", seq,
                          static_cast<unsigned long long>(ms), stage ? stage : "?", u, t, f,
                          static_cast<unsigned long long>(m.heap_in_use >> 20));
    if (n < 0) { out[0] = '\0'; return 0; }
    if (full && static_cast<size_t>(n) < cap) {
        const int k = std::snprintf(out + n, cap - static_cast<size_t>(n), " sysres=%llu KiB alias=%llu MiB",
                                    static_cast<unsigned long long>(m.system_resource >> 10),
                                    static_cast<unsigned long long>(m.alias_region >> 20));
        if (k > 0) n += k;
    }
    if (static_cast<size_t>(n) >= cap) n = static_cast<int>(cap - 1);
    return n;
}

// Which presented-frame counts get a breadcrumb: the first frames (where a GPU/present fault would show), the
// usual capture points, then every 600 (~10-20 s) so a later reset is still located to a window.
inline bool swap_due(uint64_t swap) {
    if (swap == 0) return false;
    if (swap <= 3 || swap == 10 || swap == 60 || swap == 300) return true;
    return swap % 600 == 0;
}

// NWIIU_NX_BOOTLOG: unset/"1" = on (default: costs one small file open/close per mark), "0"/"off" = off.
inline bool enabled_from(const char* value) {
    if (value == nullptr || value[0] == '\0') return true;
    return !(value[0] == '0' || (value[0] == 'o' && value[1] == 'f' && value[2] == 'f'));
}

}  // namespace nwii::nx::bootlog
