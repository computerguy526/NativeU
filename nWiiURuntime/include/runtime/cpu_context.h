#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace nwii::runtime {
class Executor;
struct CPUContext {
    std::array<uint32_t, 32> gpr{};
    std::array<std::array<uint64_t, 2>, 32> fpr{};
    std::array<uint8_t, 8> cr{}; // low nibble of each field
    uint32_t xer{};
    uint32_t lr{};
    uint32_t ctr{};
    uint32_t pc{};
    uint32_t fpscr{};
    uint32_t reservation_address{0xFFFFFFFF};
    // Value read by lwarx. stwcx. must fail if another thread wrote the
    // location meanwhile, which an address-only reservation cannot detect.
    uint32_t reservation_value{};
    bool reservation_valid{};
    uint64_t instruction_count{};
    uint64_t native_instruction_endpoint{};
    const Executor* native_executor{};
    std::optional<uint32_t> current_instruction;
    std::array<uint32_t, 32> pc_history{};
    size_t history_size{};
    size_t history_cursor{};
    bool running{true};
    // Graphics quantization registers GQR0..7 (SPR 912-919, user-mode UGQR
    // 896-903), per thread like the rest of the context. Cafe OS starts every
    // thread with GQR2..5 = U8/U16/S8/S16 (scale 0) and the rest 0 (float);
    // psq_l/psq_st read the type and scale of the selected register.
    std::array<uint32_t, 8> gqr{0, 0, 0x40004, 0x50005, 0x60006, 0x70007, 0, 0};
    // nxguest: chained-code bound for --fast-guard tails (block_chain.h
    // chain_fast): native_instruction_endpoint while a chained tail may enter
    // its successor (executor present, NWIIU_BLOCK_CHAIN gate on, no runtime
    // patch or disable range), else 0 (no tail is ever taken). Written by the
    // executor with native_instruction_endpoint; 0 for every other host.
    uint64_t chain_endpoint{};
    // nxguest --indirect-chain: the executor's page directory (block_chain.h
    // ChainSlot, one pointer per 64 KiB guest page) while NWIIU_INDIRECT_CHAIN
    // is on and the lean direct-entry loop would enter blocks itself; else null.
    const void* chain_pages{};
    // nxguest --bail-miss: a block whose inline memory check failed stored the
    // pc of that access and the instructions before it, set this and returned;
    // the executor runs that instruction in the interpreter (slow path, MMIO,
    // exact fault) instead of dispatching the block again.
    uint8_t native_bail{};
    uint8_t bail_access{};  // bytes | 0x80 for a store (diagnostics)
    uint32_t bail_address{};
    // nxleafblk --leaf-blocks: the jump buffer of the armed pinned entry
    // (pin::leaf_call) while a chain runs, else null. nwii_leaf_bail longjmps
    // to it; nothing else reads it.
    void* leaf_jmp{};
    // nxleafblk --lean-chain: chain_pages when the executor's table holds
    // pinned bodies (NWIIU_PINNED_ENTRY=1, pinned build), else null. Lets a
    // pinned block's indirect exit skip the g_table_pinned test.
    const void* chain_pinned{};
    // nxa64s1 NWIIU_FN_TIER (runtime/fn_tier.h): state of the direct-A64
    // function tier while one of its functions runs on this context (CR in
    // compared form, budget, unwind point). Valid only inside an entry; the
    // tier converts back into the fields above before anything else reads
    // them. Offsets are fixed in runtime/fn_tier_layout.h (the emitted
    // assembly addresses them directly).
    struct FnTierState {
        int64_t crv[8]{};      // compared form per CR field
        uint8_t crso[8]{};     // 0 = XER.SO, 1 = clear, 2 = set, 0x10|nibble = raw
        int64_t budget{};      // instructions left before the slice end
        uint8_t* base{};       // guest arena base
        uintptr_t saved_sp{};  // host sp of the innermost entry bridge
        uintptr_t stack_limit{};
        uint32_t raw{};
        uint32_t reason{};
        uint64_t endpoint{};   // absolute instruction endpoint of the entry
        void* executor{};
        uint32_t pending{};    // import action left for the executor (1 exit, 2 reschedule)
        uint32_t status{};     // last C call status (diagnostics)
    } fn;
};
}
