// nxproxy (2026-12-23): when does log() touch the SD card? Pure helper (host-tested).
// On the console every flushed write is an SD write (~13 ms for a small append, nxproxy SD model calibration) and an
// fsync ~5 ms, paid by the thread that logs: the render thread did 487 writes + 237 fsyncs by swap 2478 in the SD-model
// proxy run pxS1. Once the 1 s sync thread runs (nx_watchdog.cpp: fflush + fsync of the log every second, and on HOME),
// log() only buffers; before that (boot) it keeps the old rule: flush every line, fsync at most once a second.
// NWIIU_NX_LOG_FLUSH=line keeps the old rule all the time.
#pragma once

#include <cstdint>
#include <cstring>

namespace nwii::nx::logpolicy {

struct Action { bool flush; bool fsync; };

inline bool force_line(const char* env) { return env != nullptr && std::strcmp(env, "line") == 0; }

// last_sync: tick of the previous fsync done by log() itself (updated when fsync is returned).
inline Action on_line(bool sync_thread_on, bool force_line_flush, uint64_t now, uint64_t& last_sync, uint64_t ticks_per_s) {
    if (sync_thread_on && !force_line_flush) return {false, false};
    const bool fsync = now - last_sync >= ticks_per_s;
    if (fsync) last_sync = now;
    return {true, fsync};
}

}  // namespace nwii::nx::logpolicy
