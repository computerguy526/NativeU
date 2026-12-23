#pragma once
// multicore2 (2026-12-23) NWIIU_GATE_COST=1 (diagnostic, default off): how long the host workers of the parallel
// scheduler (NWIIU_GUEST_CORES=2|3) wait for and hold the one HLE gate (machine_host_threads.cpp). Slots 0..2 = the
// Cafe core of the worker, 3 = any other host thread. main_wait = the wait of the guest main thread inside its own
// slices; idle_rounds = scheduler rounds in which a worker found nothing to run and went idle.
// Kept out of machine.h / executor.h on purpose: those are in the header closure of the generated shards.

#include <array>
#include <atomic>
#include <cstdint>
#include <string>

namespace nwii::runtime::gatecost {

inline constexpr uint32_t kSlots = 4;

struct Totals {
    std::array<std::atomic<uint64_t>, kSlots> wait_ns{};
    std::array<std::atomic<uint64_t>, kSlots> hold_ns{};
    std::array<std::atomic<uint64_t>, kSlots> acq{};
    std::array<std::atomic<uint64_t>, kSlots> contended{};
    std::atomic<uint64_t> main_wait_ns{};
    std::atomic<uint64_t> idle_rounds{};
    // nximport: HLE calls that skipped the gate (NWIIU_LEAF_IMPORT gate-free leaf imports), per slot.
    std::array<std::atomic<uint64_t>, kSlots> leaf{};
    // nxgate: HLE calls that took only the GX2 lock (NWIIU_GX2_GATE=own), per slot.
    std::array<std::atomic<uint64_t>, kSlots> gx2own{};
    // nxgate census: sleep turns (10 us sleeps, or condvar blocks with NWIIU_GATE_HANDOFF) and time from the first
    // sleep to the acquisition, main thread and all threads.
    std::atomic<uint64_t> main_sleeps{}, main_sleep_ns{}, all_sleeps{}, all_sleep_ns{}, main_contended{};
};

// nxgate census: one holder sample each time the guest main thread finds the gate taken. Holder = guest thread of
// the holding worker (0 = no guest thread: SDL main thread / run boundary) + the import it entered for (0 = the
// scheduler itself: pick, alarms, requeue).
struct HolderCount {
    uint32_t thread{}, pc{};
    uint64_t n{};
};
inline constexpr size_t kHolderSlots = 48;
// Adds one sample to `table` (fixed size, linear probe; the last slot absorbs overflow as thread=pc=FFFFFFFF).
inline void add_holder(std::array<HolderCount, kHolderSlots>& table, uint32_t thread, uint32_t pc) {
    for (auto& e : table) {
        if (e.n != 0 && e.thread == thread && e.pc == pc) {
            ++e.n;
            return;
        }
        if (e.n == 0) {
            e = {thread, pc, 1};
            return;
        }
    }
    auto& last = table.back();
    if (last.thread != 0xFFFFFFFFu) last = {0xFFFFFFFFu, 0xFFFFFFFFu, last.n};
    ++last.n;
}
// Top `k` entries by count, descending (stable for equal counts).
inline size_t top_holders(const std::array<HolderCount, kHolderSlots>& table, HolderCount* out, size_t k) {
    size_t filled = 0;
    for (const auto& e : table) {
        if (e.n == 0) continue;
        size_t at = filled < k ? filled : k;
        while (at > 0 && out[at - 1].n < e.n) {
            if (at < k) out[at] = out[at - 1];
            --at;
        }
        if (at < k) {
            out[at] = e;
            if (filled < k) ++filled;
        }
    }
    return filled;
}

bool on();          // NWIIU_GATE_COST=1 or NWIIU_NX_LOCK_CENSUS=1
bool census_on();   // nxgate NWIIU_NX_LOCK_CENSUS=1: + sleeps, holders seen by the main thread, nxgate: line
Totals& totals();
// The calling host thread's slot / "running the guest main thread" flag (set by the worker per slice).
extern thread_local uint32_t t_slot;
extern thread_local bool t_main;
extern thread_local uint32_t t_thread;     // guest thread of this worker's current slice (0 = none)
extern thread_local uint32_t t_import_pc;  // import pc while inside HleGate::enter/leave (0 = scheduler)
void note_contended_start();               // census: sample the holder if this is the main thread
void note_slept(uint64_t sleeps, uint64_t ns);
void note_gx2_own();
void note_acquired(uint64_t wait_ns, bool contended);
void note_released();
void note_leaf();  // nximport: one gate-free leaf import on this thread's slot
// " c0=wait:<ms>,hold:<ms>,acq:<n>,cont:<n>,leaf:<n> ... main_wait=<ms> idle=<n>" per frame over `frames`; resets the totals.
std::string take_line(uint64_t frames);
// nxgate census line body: " main_sleeps=<n/f> main_sleep_ms=<ms/f> sleeps=.. sleep_ms=.. main_cont=<n/f> holders=..."
// `name` maps an import pc to its symbol (nullptr -> hex). Resets the census counters.
std::string take_census_line(uint64_t frames, const char* (*name)(void* ctx, uint32_t pc), void* ctx);
// Extra census text from the platform (Switch: malloc lock census), appended to the nxgate: line.
using ExtraHook = std::string (*)(uint64_t frames);
void set_extra_hook(ExtraHook hook);
ExtraHook extra_hook();

}  // namespace nwii::runtime::gatecost
