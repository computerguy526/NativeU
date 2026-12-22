// nxslow: CPU clock words for the Switch build (pure logic, unit tested in tests/nx_clock_plan_test.cpp).
//
//   NWIIU_NX_CPU_MHZ=<MHz>   run the CPU at this official rate for the whole session (clkrst, pcv before 8.0.0);
//                           the rate is restored at exit and re-applied when the system changes it (dock/undock).
//                           Accepted: the stock rates 1020, 1224, 1326, 1428, 1581, 1683, 1785 (no overclock).
//   NWIIU_NX_BOOST_LOAD=1    the console's own "boost mode" (appletSetCpuBoostMode FastLoad: CPU 1785 MHz, GPU at
//                           its minimum) while the title boots: shader prewarm + the guest's start, until the GPU
//                           has drawn kBoostDrawsOff draws in total (the first real pictures); then normal mode.
//
// Hardware context (nxslow 2026-12-22): Horizon runs applications at 1020 MHz by default; the game was CPU bound
// on one core (guest thread) everywhere we measured.
#pragma once

#include <cstdint>
#include <cstdlib>

namespace nwii::nx::clockplan {

inline constexpr uint32_t kRatesMhz[] = {1020, 1224, 1326, 1428, 1581, 1683, 1785};
inline constexpr uint64_t kBoostDrawsOff = 300;  // ~30 title frames (title ~10 draws a frame)

// Returns the rate in Hz, or 0 (unset, malformed or not a stock rate: leave the clock alone).
inline uint32_t parse_cpu_mhz(const char* v) {
    if (v == nullptr || v[0] == '\0') return 0;
    char* end = nullptr;
    const long mhz = std::strtol(v, &end, 10);
    if (end == v || *end != '\0') return 0;
    for (uint32_t r : kRatesMhz) {
        if (static_cast<long>(r) == mhz) return r * 1000000u;
    }
    return 0;
}

inline bool flag_on(const char* v) { return v != nullptr && v[0] != '\0' && !(v[0] == '0' && v[1] == '\0'); }

// Boost-mode state machine: on at start (when asked), off once the GPU has drawn `kBoostDrawsOff` draws.
struct BoostLoad {
    bool requested{false}, active{false}, finished{false};
    // Returns +1 = turn boost on now, -1 = turn it off now, 0 = nothing to do.
    int step(uint64_t draws_total) {
        if (!requested || finished) return 0;
        if (!active) {
            active = true;
            return draws_total >= kBoostDrawsOff ? (finished = true, active = false, 0) : +1;
        }
        if (draws_total >= kBoostDrawsOff) {
            active = false;
            finished = true;
            return -1;
        }
        return 0;
    }
};

}  // namespace nwii::nx::clockplan
