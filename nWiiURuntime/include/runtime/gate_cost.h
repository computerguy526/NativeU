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
};

bool on();
Totals& totals();
// The calling host thread's slot / "running the guest main thread" flag (set by the worker per slice).
extern thread_local uint32_t t_slot;
extern thread_local bool t_main;
void note_acquired(uint64_t wait_ns, bool contended);
void note_released();
void note_leaf();  // nximport: one gate-free leaf import on this thread's slot
// " c0=wait:<ms>,hold:<ms>,acq:<n>,cont:<n>,leaf:<n> ... main_wait=<ms> idle=<n>" per frame over `frames`; resets the totals.
std::string take_line(uint64_t frames);

}  // namespace nwii::runtime::gatecost
