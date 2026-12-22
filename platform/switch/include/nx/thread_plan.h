#pragma once
// nxbest3 (2026-12-22): Horizon thread priorities per host-thread role, plus the boot table. Pure (no libnx), unit
// tested in tests/nx_thread_plan_test.cpp; applied by the role hook in nx_platform.cpp.
//
// Horizon time-slices only priority 0x3B (59); every other priority is cooperative: a ready thread runs until it
// blocks or a higher priority one wakes on its core. The Xenon "-nx" ports (ds2/Marathon) and MK8 Deluxe agree on
// the shape, they differ only in the number chosen for the main game thread:
//   ports: guest threads 0x3B (several guest threads share cores and need the time slice), main raised to 0x3A after
//          the first swap so no stray 0x3B thread time-slices with it; render 0x2C; audio 0x2B.
//   MK8D:  main 44 (0x2C) alone on core 0, workers 1<<i, audio a step above the main thread.
// NativeU runs every guest thread on ONE host thread (cooperative scheduler), alone on core 0 (workers are masked
// off it). It needs no time slice, so after the first swap it goes to 0x2C like MK8D's main thread: above every
// 0x3B worker that could ever land on core 0 (loader pools during the start hold), equal to render, which is pinned
// to core 1. Before the first swap it stays 0x3B so the startup loader pools (mask 0x7) share core 0 fairly.
//   guest  0x3B -> NWIIU_NX_GUEST_PRIO (default 0x2C) after the first swap
//   render 0x2C (core 1)
//   worker 0x3B (cores 1-2: time-sliced among themselves, preempted by render/audio)
//   loader worker + 1 (0x3C, startup hold only)
//   audio  0x2B (core 2, hard pinned: never preempted by workers, never on the guest core)
// NWIIU_NX_PRIO=0 leaves every priority as created (the nxslow behaviour; core masks still apply).

#include <cstdint>
#include <cstdio>
#include <cstdlib>

namespace nwii::nx::threadplan {

enum class Kind : uint8_t { guest = 0, render = 1, worker = 2, loader = 3, audio = 4, profiler = 5 };

inline const char* kind_name(Kind k) {
    switch (k) {
    case Kind::guest: return "guest";
    case Kind::render: return "render";
    case Kind::worker: return "worker";
    case Kind::loader: return "loader";
    case Kind::audio: return "audio";
    case Kind::profiler: return "profiler";
    }
    return "?";
}

inline constexpr int kGuestBoot = 0x3B;
inline constexpr int kGuestPlay = 0x2C;
inline constexpr int kRender = 0x2C;
inline constexpr int kWorker = 0x3B;
inline constexpr int kLoader = 0x3C;
inline constexpr int kAudio = 0x2B;
inline constexpr int kProfiler = 0x1E;

// Priority to apply when a thread announces `kind`; -1 = leave it. `prio_env` = NWIIU_NX_PRIO.
inline bool priorities_on(const char* prio_env) { return prio_env == nullptr || prio_env[0] != '0'; }

inline int role_priority(Kind kind, bool on) {
    if (!on) return kind == Kind::loader ? kLoader : -1;  // nxslow kept the loader step; nothing else
    switch (kind) {
    case Kind::guest: return kGuestBoot;
    case Kind::render: return kRender;
    case Kind::worker: return kWorker;
    case Kind::loader: return kLoader;
    case Kind::audio: return kAudio;
    case Kind::profiler: return kProfiler;
    }
    return -1;
}

// NWIIU_NX_GUEST_PRIO: the guest's priority after the first swap. Default 0x2C; "0"/"off" = stay at 0x3B; a number
// (decimal or 0x..) in 0x1C..0x3F otherwise; anything else = default.
inline int guest_play_priority(const char* env, bool on) {
    if (!on) return -1;
    if (env == nullptr || env[0] == '\0') return kGuestPlay;
    if ((env[0] == '0' && env[1] == '\0') || (env[0] == 'o' && env[1] == 'f')) return -1;
    char* end = nullptr;
    const long v = std::strtol(env, &end, 0);
    if (end == env || *end != '\0' || v < 0x1C || v > 0x3F) return kGuestPlay;
    return static_cast<int>(v);
}

// Boot table: one row per thread that announced a role (the latest values win).
struct Row {
    uint64_t tid{};
    Kind kind{};
    int core{};
    uint32_t mask{};
    int prio{};
    uint32_t rc{};
};

template <size_t N> struct Table {
    Row rows[N]{};
    size_t count{};
    void put(const Row& r) {
        for (size_t i = 0; i < count; ++i) {
            if (rows[i].tid == r.tid) {
                rows[i] = r;
                return;
            }
        }
        if (count < N) rows[count++] = r;
    }
    // Writes one line per row through `line(const char*)`; returns the number of rows.
    template <typename Fn> size_t format(Fn&& line) const {
        char text[160];
        for (size_t i = 0; i < count; ++i) {
            const Row& r = rows[i];
            std::snprintf(text, sizeof text, "nxbest3: thread tid=%llu role=%s core=%d mask=0x%x prio=0x%X rc=0x%x",
                          static_cast<unsigned long long>(r.tid), kind_name(r.kind), r.core, r.mask, r.prio, r.rc);
            line(text);
        }
        return count;
    }
};

}  // namespace nwii::nx::threadplan
