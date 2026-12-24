#pragma once

// nxa64s1 (2026-12-24, fablefn rev 2 stage 1): the direct-A64 function tier.
//
// tools/wiiu_a64_emit.py --flavour nx writes AArch64 assembly for a hot list of
// whole guest functions with one fixed register map (guest GPRs / FPRs / LR /
// CTR in host registers, CR in compared form in CPUContext::fn). The emitted
// .S also holds `nufn_table` (entry pc, end, crc32 of the guest words, symbol),
// the bridge `nufn_enter` and one fault-table entry per guest access. It runs
// NEXT TO the block tier: every block still exists, the executor hands an
// entry pc listed in the table to the tier, and anything the tier does not do
// leaves it with the context exact (invariant I1 of fablefn): the executor
// then goes on at cpu.pc as if the tier had never been there.
//
// Ways out of an entry (all of them flush the map into the CPUContext first):
//   returned  the root function returned through blr (pc = lr)
//   budget    the next block does not fit before the slice end (exact: the
//             block tier's rule, so slices end at the same instruction count)
//   discard   a tier call returned somewhere else (longjmp, C++ throw, any
//             return-address trick), or a call bridge ended elsewhere
//   leave     a branch / direct call out of the hot set, bctr, no-handler import
//   fault     a guest access aborted (fault table): the executor interprets it
//   raw       a CR field the tier cannot express is read: interpreted
//   stack     host stack bound reached (deep recursion through tier calls)
//   helper    an on-context instruction could not run here (fault, branch form)
//   ext       an import ended the slice (reschedule / exit; Executor pending)
// Imports run through Executor::fn_import_call: the same handler object, gate
// class and action handling as the lean loop. Savestates: no tier frame is
// alive outside Executor::run_slice, so nothing changes for them.
//
// NWIIU_FN_TIER=off|hot|verify[:N] (default off). verify:N checks every Nth
// entry against the interpreter: the interpreter runs the activation first
// (stores journaled, then undone), the tier runs for real, and the register
// file + every byte the interpreter wrote are compared at the tier's exit
// point. One line "nwiiu: FN-VERIFY ..." per beat and at the first mismatches.

#include "runtime/cpu_context.h"

#include <cstddef>
#include <cstdint>
#include <string>

namespace nwii::runtime {
class Executor;
class GuestMemory;
}

namespace nwii::runtime::fn_tier {

struct FnEntry {
    uint32_t pc;     // guest entry
    uint32_t end;    // next function start (crc range end)
    uint32_t crc;    // crc32 of the big-endian guest words [pc, end)
    uint32_t flags;  // decoded instruction count (diagnostics)
    void* fn;        // emitted symbol
};
static_assert(sizeof(FnEntry) == 24, "the emitted nufn_table rows are 24 bytes");

using EnterFn = uint32_t (*)(CPUContext*, void*);

enum class Mode : uint8_t { off, hot, verify };
enum Reason : uint32_t {
    kReturned = 0, kBudget, kDiscard, kLeave, kFault, kRaw, kStack, kHelper, kExt, kReasonCount
};

// The generated image (fn_tier_image.cpp next to the emitted .S) registers itself.
void register_table(const FnEntry* entries, size_t count, EnterFn enter);

// NWIIU_FN_TIER, parsed once (tests may override before the first entry).
Mode mode();
uint32_t verify_every();
void set_mode_for_test(Mode mode, uint32_t verify_every = 1);
// Forget the activation (tests that build a new memory image).
void reset_for_test();
// The host stack bound of the tier (NWIIU_FN_STACK_KB; tests; 0 = back to the default 32 KiB).
void set_stack_kb_for_test(uint32_t kb);

// Fast test for the executor loops: a table is registered and the mode is on.
extern bool g_enabled;

// Executor hook: when cpu.pc is a tier entry and the tier may run, run it and
// return true (cpu advanced or left exactly as a block run would). Exceptions
// raised inside (guest faults from HLE) are rethrown here, outside the frames
// of the emitted code. Executor::fn_take_pending() then tells whether an
// import ended the slice.
bool try_enter(Executor& executor, CPUContext& cpu, uint64_t endpoint);

// CR nibbles <-> compared form (CPUContext::fn.crv / crso). Exposed for tests.
void cr_to_compare(CPUContext& cpu);
void cr_from_compare(CPUContext& cpu);

struct Stats {
    uint64_t functions{}, accepted{}, crc_rejected{};
    uint64_t entries{}, instructions{}, refused{};
    uint64_t reasons[kReasonCount]{};
    uint64_t helpers{}, imports{}, indirect{}, nested{};
    uint64_t verify_checked{}, verify_mismatch{}, verify_skipped{}, verify_partial{};
};
Stats stats();
// "fn: mode=hot fns=426 enter=.. instr=.. ret=.. budget=.. ..." (empty when off)
std::string beat_line();

// For tests: the store a single instruction makes (address, bytes; 0 = none).
struct StoreExtent {
    uint32_t address{};
    uint32_t bytes{};
};
StoreExtent store_extent(uint32_t word, const CPUContext& cpu);

}  // namespace nwii::runtime::fn_tier

extern "C" uint32_t nufn_helper_c(nwii::runtime::CPUContext* cpu, uint32_t word, uint32_t pc);
extern "C" uint32_t nufn_ext_c(nwii::runtime::CPUContext* cpu, uint32_t target, uint32_t next_pc);
