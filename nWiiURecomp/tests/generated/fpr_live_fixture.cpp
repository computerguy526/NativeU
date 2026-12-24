// program 0 loc
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_0_0240001C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_0_02400000_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02400000};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02400000: 0x10220072
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400000}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 1, 2, 1); }
    // 0x02400004: 0xC0140038
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400004}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 0, 20, 56); }
    // 0x02400008: 0x10C818D4
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400008}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 6, 8, 3, 3); }
    // 0x0240000C: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02400010: 0xE0F48150
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(336);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<true>(cpu, memory, 7, nwii_ea, 0x02400010)) [[unlikely]] {
            cpu.pc = 0x02400010;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02400010);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<true>(cpu, memory, 7, nwii_ea);
#endif
        }
    }
    // 0x02400014: 0xECE3082A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400014}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 7, 3, 1); }
    // 0x02400018: 0xFCC01090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400018}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 6, 2); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02400000);
        throw;
    } catch (...) {
        cpu.pc = 0x02400000;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02400000);
        throw;
    }
    cpu.account(7);
    nwii_next = 0x0240001C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240001C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240001C, 3)) {
            NWII_MUSTTAIL return fv_loc_0_0240001C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_0_02400000(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_0_02400000_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_0_0240001C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_0_02400028_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_0_0240001C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240001C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240001C: 0x1029007A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240001C}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 1, 9, 1, 0); }
    // 0x02400020: 0xFC603090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400020}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 3, 6); }
    // 0x02400024: 0x4200FFF8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400024}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240001C, 16, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240001C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240001C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240001C);
        throw;
    }
    cpu.account(3);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240001C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240001C, 3)) {
            NWII_MUSTTAIL return fv_loc_0_0240001C_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x02400028 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02400028, 2)) {
            NWII_MUSTTAIL return fv_loc_0_02400028_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_loc_0_0240001C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_0_0240001C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_0_02400030_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_0_02400028_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02400028};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02400028: 0xFC800272
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400028}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 4, 0, 9); }
    // 0x0240002C: 0xFD20282A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240002C}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 9, 0, 5); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02400028);
        throw;
    } catch (...) {
        cpu.pc = 0x02400028;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02400028);
        throw;
    }
    cpu.account(2);
    nwii_next = 0x02400030;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02400030 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02400030, 6)) {
            NWII_MUSTTAIL return fv_loc_0_02400030_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(2);
}

extern "C" void fv_loc_0_02400028(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_0_02400028_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_0_02400048_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_0_02400030_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02400030};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02400030: 0x10E0202A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400030}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 7, 0, 4); }
    // 0x02400034: 0xFF050000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400034}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 6, 5, 0); }
    // 0x02400038: 0x104224A0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400038}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge10(nwii_v, 2, 2, 4); }
    // 0x0240003C: 0xFCA20078
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240003C}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 5, 2, 0, 1); }
    // 0x02400040: 0x1008127A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400040}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 0, 8, 9, 2); }
    // 0x02400044: 0xD8140460
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400044}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 0, 20, 1120); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02400030);
        throw;
    } catch (...) {
        cpu.pc = 0x02400030;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02400030);
        throw;
    }
    cpu.account(6);
    nwii_next = 0x02400048;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02400048 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02400048, 2)) {
            NWII_MUSTTAIL return fv_loc_0_02400048_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_0_02400030(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_0_02400030_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_0_02400050_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_0_02400048_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02400048};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02400048: 0xFD0618F8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400048}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 8, 6, 3, 3); }
    // 0x0240004C: 0xD0340440
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240004C}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 1, 20, 1088); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02400048);
        throw;
    } catch (...) {
        cpu.pc = 0x02400048;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02400048);
        throw;
    }
    cpu.account(2);
    nwii_next = 0x02400050;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02400050 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02400050, 3)) {
            NWII_MUSTTAIL return fv_loc_0_02400050_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(2);
}

extern "C" void fv_loc_0_02400048(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_0_02400048_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_0_02400050_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02400050};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02400050: 0x10C03460
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400050}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge01(nwii_v, 6, 0, 6); }
    // 0x02400054: 0xFC0300B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400054}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 0, 3, 2); }
    // 0x02400058: 0x480FFFA8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400058}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02400050);
        throw;
    } catch (...) {
        cpu.pc = 0x02400050;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02400050);
        throw;
    }
    cpu.account(3);
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_loc_0_02400050(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_0_02400050_p, cpu, memory);
}
// program 0 live
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_0_0240001C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_0_02400000_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02400000};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02400000: 0x10220072
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400000}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 1, 2, 1); }
    // 0x02400004: 0xC0140038
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400004}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 0, 20, 56); }
    // 0x02400008: 0x10C818D4
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400008}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 6, 8, 3, 3); }
    // 0x0240000C: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02400010: 0xE0F48150
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(336);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<true>(cpu, memory, 7, nwii_ea, 0x02400010)) [[unlikely]] {
            cpu.pc = 0x02400010;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02400010);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<true>(cpu, memory, 7, nwii_ea);
#endif
        }
    }
    // 0x02400014: 0xECE3082A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400014}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 7, 3, 1); }
    // 0x02400018: 0xFCC01090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400018}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 6, 2); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02400000);
        throw;
    } catch (...) {
        cpu.pc = 0x02400000;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02400000);
        throw;
    }
    cpu.account(7);
    nwii_next = 0x0240001C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240001C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240001C, 3)) {
            NWII_MUSTTAIL return fv_live_0_0240001C_p(NWII_PIN_PASS_LIVE(0xFFFFFF63u, 0xFFFFFF7Fu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_0_02400000(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_0_02400000_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_0_0240001C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_0_02400028_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_0_0240001C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240001C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240001C: 0x1029007A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240001C}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 1, 9, 1, 0); }
    // 0x02400020: 0xFC603090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400020}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 3, 6); }
    // 0x02400024: 0x4200FFF8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400024}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240001C, 16, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240001C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240001C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240001C);
        throw;
    }
    cpu.account(3);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240001C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240001C, 3)) {
            NWII_MUSTTAIL return fv_live_0_0240001C_p(NWII_PIN_PASS_LIVE(0xFFFFFF63u, 0xFFFFFF7Fu));
        }
        if (nwii_next == 0x02400028 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02400028, 2)) {
            NWII_MUSTTAIL return fv_live_0_02400028_p(NWII_PIN_PASS_LIVE(0xFFFFFF6Bu, 0xFFFFFF7Fu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_live_0_0240001C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_0_0240001C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_0_02400030_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_0_02400028_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02400028};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02400028: 0xFC800272
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400028}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 4, 0, 9); }
    // 0x0240002C: 0xFD20282A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240002C}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 9, 0, 5); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02400028);
        throw;
    } catch (...) {
        cpu.pc = 0x02400028;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02400028);
        throw;
    }
    cpu.account(2);
    nwii_next = 0x02400030;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02400030 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02400030, 6)) {
            NWII_MUSTTAIL return fv_live_0_02400030_p(NWII_PIN_PASS_LIVE(0xFFFFFF7Bu, 0xFFFFFF7Fu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(2);
}

extern "C" void fv_live_0_02400028(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_0_02400028_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_0_02400048_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_0_02400030_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02400030};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02400030: 0x10E0202A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400030}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 7, 0, 4); }
    // 0x02400034: 0xFF050000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400034}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 6, 5, 0); }
    // 0x02400038: 0x104224A0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400038}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge10(nwii_v, 2, 2, 4); }
    // 0x0240003C: 0xFCA20078
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240003C}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 5, 2, 0, 1); }
    // 0x02400040: 0x1008127A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400040}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 0, 8, 9, 2); }
    // 0x02400044: 0xD8140460
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400044}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 0, 20, 1120); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02400030);
        throw;
    } catch (...) {
        cpu.pc = 0x02400030;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02400030);
        throw;
    }
    cpu.account(6);
    nwii_next = 0x02400048;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02400048 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02400048, 2)) {
            NWII_MUSTTAIL return fv_live_0_02400048_p(NWII_PIN_PASS_LIVE(0xFFFFFEFFu, 0xFFFFFFFFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_0_02400030(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_0_02400030_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_0_02400050_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_0_02400048_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02400048};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02400048: 0xFD0618F8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400048}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 8, 6, 3, 3); }
    // 0x0240004C: 0xD0340440
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240004C}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 1, 20, 1088); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02400048);
        throw;
    } catch (...) {
        cpu.pc = 0x02400048;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02400048);
        throw;
    }
    cpu.account(2);
    nwii_next = 0x02400050;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02400050 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02400050, 3)) {
            NWII_MUSTTAIL return fv_live_0_02400050_p(NWII_PIN_PASS_LIVE(0xFFFFFFBFu, 0xFFFFFFFFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(2);
}

extern "C" void fv_live_0_02400048(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_0_02400048_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_0_02400050_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02400050};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02400050: 0x10C03460
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400050}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge01(nwii_v, 6, 0, 6); }
    // 0x02400054: 0xFC0300B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400054}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 0, 3, 2); }
    // 0x02400058: 0x480FFFA8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400058}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02400050);
        throw;
    } catch (...) {
        cpu.pc = 0x02400050;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02400050);
        throw;
    }
    cpu.account(3);
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_live_0_02400050(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_0_02400050_p, cpu, memory);
}
// program 1 loc
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_1_02400814_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_1_02400800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02400800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02400800: 0xFC860800
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400800}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 1, 6, 1); }
    // 0x02400804: 0xECA429BC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400804}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 5, 4, 5, 6); }
    // 0x02400808: 0xEC290272
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400808}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 1, 9, 9); }
    // 0x0240080C: 0xD8140678
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240080C}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 0, 20, 1656); }
    // 0x02400810: 0xFD001850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400810}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 8, 3); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02400800);
        throw;
    } catch (...) {
        cpu.pc = 0x02400800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02400800);
        throw;
    }
    cpu.account(5);
    nwii_next = 0x02400814;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02400814 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02400814, 6)) {
            NWII_MUSTTAIL return fv_loc_1_02400814_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_loc_1_02400800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_1_02400800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_1_0240082C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_1_02400814_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02400814};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02400814: 0x10440218
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400814}; nwii::runtime::pin::leaff::ppc::nopc::ps_muls0(nwii_v, 2, 4, 8); }
    // 0x02400818: 0xD9340650
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400818}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 9, 20, 1616); }
    // 0x0240081C: 0xE0940330
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(816);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 4, nwii_ea, 0x0240081C)) [[unlikely]] {
            cpu.pc = 0x0240081C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240081C);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 4, nwii_ea);
#endif
        }
    }
    // 0x02400820: 0xFCA02850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400820}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 5, 5); }
    // 0x02400824: 0xC93403C8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400824}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 9, 20, 968); }
    // 0x02400828: 0xE0D48130
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(304);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<true>(cpu, memory, 6, nwii_ea, 0x02400828)) [[unlikely]] {
            cpu.pc = 0x02400828;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02400828);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<true>(cpu, memory, 6, nwii_ea);
#endif
        }
    }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02400814);
        throw;
    } catch (...) {
        cpu.pc = 0x02400814;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02400814);
        throw;
    }
    cpu.account(6);
    nwii_next = 0x0240082C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240082C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240082C, 5)) {
            NWII_MUSTTAIL return fv_loc_1_0240082C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_1_02400814(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_1_02400814_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_1_02400840_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_1_0240082C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240082C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240082C: 0xED0741BA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240082C}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 8, 7, 8, 6); }
    // 0x02400830: 0xC1140018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400830}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 8, 20, 24); }
    // 0x02400834: 0xE0F40190
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(400);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 7, nwii_ea, 0x02400834)) [[unlikely]] {
            cpu.pc = 0x02400834;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02400834);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 7, nwii_ea);
#endif
        }
    }
    // 0x02400838: 0xD81405D0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400838}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 0, 20, 1488); }
    // 0x0240083C: 0xFC601938
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240083C}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 3, 0, 3, 4); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240082C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240082C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240082C);
        throw;
    }
    cpu.account(5);
    nwii_next = 0x02400840;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02400840 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02400840, 7)) {
            NWII_MUSTTAIL return fv_loc_1_02400840_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_loc_1_0240082C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_1_0240082C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_1_0240085C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_1_02400840_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02400840};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02400840: 0xEC25087C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400840}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 1, 5, 1, 1); }
    // 0x02400844: 0xC8D40170
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400844}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 6, 20, 368); }
    // 0x02400848: 0xECE7193A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400848}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 7, 7, 3, 4); }
    // 0x0240084C: 0xED200232
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240084C}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 9, 0, 8); }
    // 0x02400850: 0xE0740030
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(48);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 3, nwii_ea, 0x02400850)) [[unlikely]] {
            cpu.pc = 0x02400850;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02400850);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 3, nwii_ea);
#endif
        }
    }
    // 0x02400854: 0x10C7302A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400854}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 6, 7, 6); }
    // 0x02400858: 0x10A4003A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400858}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 5, 4, 0, 0); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02400840);
        throw;
    } catch (...) {
        cpu.pc = 0x02400840;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02400840);
        throw;
    }
    cpu.account(7);
    nwii_next = 0x0240085C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240085C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240085C, 7)) {
            NWII_MUSTTAIL return fv_loc_1_0240085C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_1_02400840(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_1_02400840_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_1_0240085C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240085C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240085C: 0xE1140150
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(336);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 8, nwii_ea, 0x0240085C)) [[unlikely]] {
            cpu.pc = 0x0240085C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240085C);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 8, nwii_ea);
#endif
        }
    }
    // 0x02400860: 0x10204890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400860}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 1, 9); }
    // 0x02400864: 0xFCC01090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400864}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 6, 2); }
    // 0x02400868: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x0240086C: 0xFC203850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240086C}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 1, 7); }
    // 0x02400870: 0xFD0701B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400870}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 8, 7, 6); }
    // 0x02400874: 0x480FF78C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400874}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240085C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240085C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240085C);
        throw;
    }
    cpu.account(7);
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_1_0240085C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_1_0240085C_p, cpu, memory);
}
// program 1 live
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_1_02400814_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_1_02400800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02400800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02400800: 0xFC860800
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400800}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 1, 6, 1); }
    // 0x02400804: 0xECA429BC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400804}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 5, 4, 5, 6); }
    // 0x02400808: 0xEC290272
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400808}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 1, 9, 9); }
    // 0x0240080C: 0xD8140678
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240080C}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 0, 20, 1656); }
    // 0x02400810: 0xFD001850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400810}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 8, 3); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02400800);
        throw;
    } catch (...) {
        cpu.pc = 0x02400800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02400800);
        throw;
    }
    cpu.account(5);
    nwii_next = 0x02400814;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02400814 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02400814, 6)) {
            NWII_MUSTTAIL return fv_live_1_02400814_p(NWII_PIN_PASS_LIVE(0xFFFFFFBBu, 0xFFFFFC11u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_live_1_02400800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_1_02400800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_1_0240082C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_1_02400814_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02400814};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02400814: 0x10440218
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400814}; nwii::runtime::pin::leaff::ppc::nopc::ps_muls0(nwii_v, 2, 4, 8); }
    // 0x02400818: 0xD9340650
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400818}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 9, 20, 1616); }
    // 0x0240081C: 0xE0940330
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(816);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 4, nwii_ea, 0x0240081C)) [[unlikely]] {
            cpu.pc = 0x0240081C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240081C);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 4, nwii_ea);
#endif
        }
    }
    // 0x02400820: 0xFCA02850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400820}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 5, 5); }
    // 0x02400824: 0xC93403C8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400824}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 9, 20, 968); }
    // 0x02400828: 0xE0D48130
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(304);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<true>(cpu, memory, 6, nwii_ea, 0x02400828)) [[unlikely]] {
            cpu.pc = 0x02400828;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02400828);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<true>(cpu, memory, 6, nwii_ea);
#endif
        }
    }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02400814);
        throw;
    } catch (...) {
        cpu.pc = 0x02400814;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02400814);
        throw;
    }
    cpu.account(6);
    nwii_next = 0x0240082C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240082C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240082C, 5)) {
            NWII_MUSTTAIL return fv_live_1_0240082C_p(NWII_PIN_PASS_LIVE(0xFFFFFDFFu, 0xFFFFFC55u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_1_02400814(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_1_02400814_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_1_02400840_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_1_0240082C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240082C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240082C: 0xED0741BA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240082C}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 8, 7, 8, 6); }
    // 0x02400830: 0xC1140018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400830}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 8, 20, 24); }
    // 0x02400834: 0xE0F40190
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(400);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 7, nwii_ea, 0x02400834)) [[unlikely]] {
            cpu.pc = 0x02400834;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02400834);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 7, nwii_ea);
#endif
        }
    }
    // 0x02400838: 0xD81405D0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400838}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 0, 20, 1488); }
    // 0x0240083C: 0xFC601938
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240083C}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 3, 0, 3, 4); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240082C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240082C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240082C);
        throw;
    }
    cpu.account(5);
    nwii_next = 0x02400840;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02400840 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02400840, 7)) {
            NWII_MUSTTAIL return fv_live_1_02400840_p(NWII_PIN_PASS_LIVE(0xFFFFFDBFu, 0xFFFFFC55u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_live_1_0240082C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_1_0240082C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_1_0240085C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_1_02400840_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02400840};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02400840: 0xEC25087C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400840}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 1, 5, 1, 1); }
    // 0x02400844: 0xC8D40170
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400844}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 6, 20, 368); }
    // 0x02400848: 0xECE7193A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400848}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 7, 7, 3, 4); }
    // 0x0240084C: 0xED200232
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240084C}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 9, 0, 8); }
    // 0x02400850: 0xE0740030
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(48);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 3, nwii_ea, 0x02400850)) [[unlikely]] {
            cpu.pc = 0x02400850;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02400850);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 3, nwii_ea);
#endif
        }
    }
    // 0x02400854: 0x10C7302A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400854}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 6, 7, 6); }
    // 0x02400858: 0x10A4003A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400858}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 5, 4, 0, 0); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02400840);
        throw;
    } catch (...) {
        cpu.pc = 0x02400840;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02400840);
        throw;
    }
    cpu.account(7);
    nwii_next = 0x0240085C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240085C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240085C, 7)) {
            NWII_MUSTTAIL return fv_live_1_0240085C_p(NWII_PIN_PASS_LIVE(0xFFFFFEBDu, 0xFFFFFEFDu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_1_02400840(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_1_02400840_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_1_0240085C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240085C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240085C: 0xE1140150
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(336);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 8, nwii_ea, 0x0240085C)) [[unlikely]] {
            cpu.pc = 0x0240085C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240085C);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 8, nwii_ea);
#endif
        }
    }
    // 0x02400860: 0x10204890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400860}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 1, 9); }
    // 0x02400864: 0xFCC01090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400864}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 6, 2); }
    // 0x02400868: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x0240086C: 0xFC203850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240086C}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 1, 7); }
    // 0x02400870: 0xFD0701B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400870}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 8, 7, 6); }
    // 0x02400874: 0x480FF78C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02400874}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240085C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240085C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240085C);
        throw;
    }
    cpu.account(7);
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_1_0240085C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_1_0240085C_p, cpu, memory);
}
// program 2 loc
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_2_02401024_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_2_02401000_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02401000};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02401000: 0xFD004850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401000}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 8, 9); }
    // 0x02401004: 0xD9340700
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401004}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 9, 20, 1792); }
    // 0x02401008: 0x4800001C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401008}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02401024, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02401000);
        throw;
    } catch (...) {
        cpu.pc = 0x02401000;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02401000);
        throw;
    }
    cpu.account(3);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02401024 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02401024, 4)) {
            NWII_MUSTTAIL return fv_loc_2_02401024_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_loc_2_02401000(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_2_02401000_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_2_02401024_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_2_0240101C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_2_0240100C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240100C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240100C: 0xFD204818
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240100C}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 9, 9); }
    // 0x02401010: 0xECA921BA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401010}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 5, 9, 4, 6); }
    // 0x02401014: 0x70600008
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401014}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 8); }
    // 0x02401018: 0x4182000C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401018}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02401024, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240100C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240100C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240100C);
        throw;
    }
    cpu.account(4);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02401024 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02401024, 4)) {
            NWII_MUSTTAIL return fv_loc_2_02401024_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x0240101C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240101C, 2)) {
            NWII_MUSTTAIL return fv_loc_2_0240101C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_loc_2_0240100C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_2_0240100C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_2_02401024_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_2_0240101C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240101C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240101C: 0xF0D404E8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1256);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 6, nwii_ea, 0x0240101C)) [[unlikely]] {
            cpu.pc = 0x0240101C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240101C);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 6, nwii_ea);
#endif
        }
    }
    // 0x02401020: 0x10C50894
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401020}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 6, 5, 2, 1); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240101C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240101C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240101C);
        throw;
    }
    cpu.account(2);
    nwii_next = 0x02401024;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02401024 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02401024, 4)) {
            NWII_MUSTTAIL return fv_loc_2_02401024_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(2);
}

extern "C" void fv_loc_2_0240101C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_2_0240101C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_2_02401024_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02401024};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02401024: 0xFC0031EE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401024}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 0, 0, 7, 6); }
    // 0x02401028: 0xFC201850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401028}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 1, 3); }
    // 0x0240102C: 0xFCA01890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240102C}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 5, 3); }
    // 0x02401030: 0x480FEFD0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401030}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02401024);
        throw;
    } catch (...) {
        cpu.pc = 0x02401024;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02401024);
        throw;
    }
    cpu.account(4);
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_loc_2_02401024(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_2_02401024_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_2_02401034_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02401034};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02401034: 0xFCC501F2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401034}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 6, 5, 7); }
    // 0x02401038: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x0240103C: 0xED044028
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240103C}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 8, 4, 8); }
    // 0x02401040: 0x10410272
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401040}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 2, 1, 9); }
    // 0x02401044: 0xFC810138
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401044}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 4, 1, 0, 4); }
    // 0x02401048: 0xC0F40348
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401048}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 7, 20, 840); }
    // 0x0240104C: 0xEC640272
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240104C}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 3, 4, 9); }
    // 0x02401050: 0x4E800020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401050}; nwii::runtime::pin::leaff::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02401034);
        throw;
    } catch (...) {
        cpu.pc = 0x02401034;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02401034);
        throw;
    }
    cpu.account(8);
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_loc_2_02401034(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_2_02401034_p, cpu, memory);
}
// program 2 live
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_2_02401024_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_2_02401000_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02401000};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02401000: 0xFD004850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401000}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 8, 9); }
    // 0x02401004: 0xD9340700
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401004}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 9, 20, 1792); }
    // 0x02401008: 0x4800001C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401008}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02401024, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02401000);
        throw;
    } catch (...) {
        cpu.pc = 0x02401000;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02401000);
        throw;
    }
    cpu.account(3);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02401024 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02401024, 4)) {
            NWII_MUSTTAIL return fv_live_2_02401024_p(NWII_PIN_PASS_LIVE(0xFFFFFFDDu, 0xFFFFFFFFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_live_2_02401000(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_2_02401000_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_2_02401024_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_2_0240101C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_2_0240100C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240100C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240100C: 0xFD204818
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240100C}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 9, 9); }
    // 0x02401010: 0xECA921BA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401010}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 5, 9, 4, 6); }
    // 0x02401014: 0x70600008
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401014}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 8); }
    // 0x02401018: 0x4182000C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401018}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02401024, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240100C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240100C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240100C);
        throw;
    }
    cpu.account(4);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02401024 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02401024, 4)) {
            NWII_MUSTTAIL return fv_live_2_02401024_p(NWII_PIN_PASS_LIVE(0xFFFFFFDDu, 0xFFFFFFFFu));
        }
        if (nwii_next == 0x0240101C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240101C, 2)) {
            NWII_MUSTTAIL return fv_live_2_0240101C_p(NWII_PIN_PASS_LIVE(0xFFFFFFFDu, 0xFFFFFFFFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_live_2_0240100C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_2_0240100C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_2_02401024_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_2_0240101C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240101C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240101C: 0xF0D404E8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1256);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 6, nwii_ea, 0x0240101C)) [[unlikely]] {
            cpu.pc = 0x0240101C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240101C);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 6, nwii_ea);
#endif
        }
    }
    // 0x02401020: 0x10C50894
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401020}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 6, 5, 2, 1); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240101C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240101C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240101C);
        throw;
    }
    cpu.account(2);
    nwii_next = 0x02401024;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02401024 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02401024, 4)) {
            NWII_MUSTTAIL return fv_live_2_02401024_p(NWII_PIN_PASS_LIVE(0xFFFFFFDDu, 0xFFFFFFFFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(2);
}

extern "C" void fv_live_2_0240101C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_2_0240101C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_2_02401024_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02401024};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02401024: 0xFC0031EE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401024}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 0, 0, 7, 6); }
    // 0x02401028: 0xFC201850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401028}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 1, 3); }
    // 0x0240102C: 0xFCA01890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240102C}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 5, 3); }
    // 0x02401030: 0x480FEFD0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401030}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02401024);
        throw;
    } catch (...) {
        cpu.pc = 0x02401024;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02401024);
        throw;
    }
    cpu.account(4);
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_live_2_02401024(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_2_02401024_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_2_02401034_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02401034};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02401034: 0xFCC501F2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401034}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 6, 5, 7); }
    // 0x02401038: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x0240103C: 0xED044028
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240103C}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 8, 4, 8); }
    // 0x02401040: 0x10410272
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401040}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 2, 1, 9); }
    // 0x02401044: 0xFC810138
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401044}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 4, 1, 0, 4); }
    // 0x02401048: 0xC0F40348
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401048}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 7, 20, 840); }
    // 0x0240104C: 0xEC640272
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240104C}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 3, 4, 9); }
    // 0x02401050: 0x4E800020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401050}; nwii::runtime::pin::leaff::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02401034);
        throw;
    } catch (...) {
        cpu.pc = 0x02401034;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02401034);
        throw;
    }
    cpu.account(8);
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_live_2_02401034(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_2_02401034_p, cpu, memory);
}
// program 3 loc
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_3_02401890_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_3_02401800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02401800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02401800: 0xD0B40720
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401800}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 5, 20, 1824); }
    // 0x02401804: 0x102629D4
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401804}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 1, 6, 7, 5); }
    // 0x02401808: 0xFC401850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401808}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 2, 3); }
    // 0x0240180C: 0xFCC03018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240180C}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 6, 6); }
    // 0x02401810: 0x10411814
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401810}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 2, 1, 0, 3); }
    // 0x02401814: 0xFC27482A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401814}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 1, 7, 9); }
    // 0x02401818: 0x48000078
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401818}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02401890, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02401800);
        throw;
    } catch (...) {
        cpu.pc = 0x02401800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02401800);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02401890 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02401890, 7)) {
            NWII_MUSTTAIL return fv_loc_3_02401890_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_3_02401800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_3_02401800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_3_02401890_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_3_0240183C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_3_0240181C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240181C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240181C: 0xFCA00890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240181C}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 5, 1); }
    // 0x02401820: 0x108024E0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401820}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge11(nwii_v, 4, 0, 4); }
    // 0x02401824: 0x11261C20
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401824}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 9, 6, 3); }
    // 0x02401828: 0xFC6421AE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401828}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 3, 4, 6, 4); }
    // 0x0240182C: 0xFC22002A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240182C}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 1, 2, 0); }
    // 0x02401830: 0xEC66102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401830}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 3, 6, 2); }
    // 0x02401834: 0x70601000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401834}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 4096); }
    // 0x02401838: 0x41820058
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401838}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02401890, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240181C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240181C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240181C);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02401890 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02401890, 7)) {
            NWII_MUSTTAIL return fv_loc_3_02401890_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x0240183C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240183C, 7)) {
            NWII_MUSTTAIL return fv_loc_3_0240183C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_loc_3_0240181C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_3_0240181C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_3_02401890_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_3_0240183C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240183C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240183C: 0xECA2113A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240183C}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 5, 2, 2, 4); }
    // 0x02401840: 0xFCC04890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401840}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 6, 9); }
    // 0x02401844: 0x10C32420
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401844}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 6, 3, 4); }
    // 0x02401848: 0xFD010A6E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401848}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 8, 1, 9, 1); }
    // 0x0240184C: 0xECC9202A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240184C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 6, 9, 4); }
    // 0x02401850: 0x10C60914
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401850}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 6, 6, 4, 1); }
    // 0x02401854: 0x4800003C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401854}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02401890, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240183C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240183C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240183C);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02401890 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02401890, 7)) {
            NWII_MUSTTAIL return fv_loc_3_02401890_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_3_0240183C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_3_0240183C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_3_02401874_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_3_02401858_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02401858};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02401858: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x0240185C: 0xEC89002A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240185C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 4, 9, 0); }
    // 0x02401860: 0x11091C20
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401860}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 8, 9, 3); }
    // 0x02401864: 0xFCE0406E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401864}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 7, 0, 1, 8); }
    // 0x02401868: 0x10E10232
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401868}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 7, 1, 8); }
    // 0x0240186C: 0x11004890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240186C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 8, 9); }
    // 0x02401870: 0xEC832824
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401870}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 4, 3, 5); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02401858);
        throw;
    } catch (...) {
        cpu.pc = 0x02401858;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02401858);
        throw;
    }
    cpu.account(7);
    nwii_next = 0x02401874;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02401874 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02401874, 7)) {
            NWII_MUSTTAIL return fv_loc_3_02401874_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_3_02401858(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_3_02401858_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_3_024018AC_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_3_02401890_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_3_02401874_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02401874};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02401874: 0xD0940720
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401874}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 4, 20, 1824); }
    // 0x02401878: 0x10C82154
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401878}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 6, 8, 5, 4); }
    // 0x0240187C: 0xEC22182A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240187C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 1, 2, 3); }
    // 0x02401880: 0xEC21183A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401880}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 1, 1, 3, 0); }
    // 0x02401884: 0xFF811000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401884}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 7, 1, 2); }
    // 0x02401888: 0x70600020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401888}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 32); }
    // 0x0240188C: 0x41820020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240188C}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x024018AC, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02401874);
        throw;
    } catch (...) {
        cpu.pc = 0x02401874;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02401874);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x024018AC && nwii::runtime::pin::chain_lean(cpu.budget, 0x024018AC, 6)) {
            NWII_MUSTTAIL return fv_loc_3_024018AC_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x02401890 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02401890, 7)) {
            NWII_MUSTTAIL return fv_loc_3_02401890_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_3_02401874(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_3_02401874_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_3_024018AC_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_3_02401890_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02401890};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02401890: 0x1107127A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401890}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 8, 7, 9, 2); }
    // 0x02401894: 0xD0B405A8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401894}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 5, 20, 1448); }
    // 0x02401898: 0xFC400050
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401898}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 2, 0); }
    // 0x0240189C: 0x10C60032
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240189C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 6, 6, 0); }
    // 0x024018A0: 0x10A6402A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018A0}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 5, 6, 8); }
    // 0x024018A4: 0x10604090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018A4}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 3, 8); }
    // 0x024018A8: 0xEC83213C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018A8}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 4, 3, 4, 4); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02401890);
        throw;
    } catch (...) {
        cpu.pc = 0x02401890;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02401890);
        throw;
    }
    cpu.account(7);
    nwii_next = 0x024018AC;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x024018AC && nwii::runtime::pin::chain_lean(cpu.budget, 0x024018AC, 6)) {
            NWII_MUSTTAIL return fv_loc_3_024018AC_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_3_02401890(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_3_02401890_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_3_024018AC_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x024018AC};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x024018AC: 0xFC403850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018AC}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 2, 7); }
    // 0x024018B0: 0xFCE02818
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018B0}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 7, 5); }
    // 0x024018B4: 0xC9340258
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018B4}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 9, 20, 600); }
    // 0x024018B8: 0xFC003018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018B8}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 0, 6); }
    // 0x024018BC: 0x10832C60
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018BC}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge01(nwii_v, 4, 3, 5); }
    // 0x024018C0: 0x480FE740
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018C0}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x024018AC);
        throw;
    } catch (...) {
        cpu.pc = 0x024018AC;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x024018AC);
        throw;
    }
    cpu.account(6);
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_3_024018AC(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_3_024018AC_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_3_024018C4_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x024018C4};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x024018C4: 0x10C31854
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018C4}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 6, 3, 1, 3); }
    // 0x024018C8: 0xFC000818
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018C8}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 0, 1); }
    // 0x024018CC: 0x4E800020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018CC}; nwii::runtime::pin::leaff::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x024018C4);
        throw;
    } catch (...) {
        cpu.pc = 0x024018C4;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x024018C4);
        throw;
    }
    cpu.account(3);
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_loc_3_024018C4(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_3_024018C4_p, cpu, memory);
}
// program 3 live
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_3_02401890_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_3_02401800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02401800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02401800: 0xD0B40720
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401800}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 5, 20, 1824); }
    // 0x02401804: 0x102629D4
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401804}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 1, 6, 7, 5); }
    // 0x02401808: 0xFC401850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401808}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 2, 3); }
    // 0x0240180C: 0xFCC03018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240180C}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 6, 6); }
    // 0x02401810: 0x10411814
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401810}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 2, 1, 0, 3); }
    // 0x02401814: 0xFC27482A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401814}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 1, 7, 9); }
    // 0x02401818: 0x48000078
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401818}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02401890, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02401800);
        throw;
    } catch (...) {
        cpu.pc = 0x02401800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02401800);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02401890 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02401890, 7)) {
            NWII_MUSTTAIL return fv_live_3_02401890_p(NWII_PIN_PASS_LIVE(0xFFFFFEF7u, 0xFFFFFEC7u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_3_02401800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_3_02401800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_3_02401890_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_3_0240183C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_3_0240181C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240181C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240181C: 0xFCA00890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240181C}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 5, 1); }
    // 0x02401820: 0x108024E0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401820}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge11(nwii_v, 4, 0, 4); }
    // 0x02401824: 0x11261C20
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401824}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 9, 6, 3); }
    // 0x02401828: 0xFC6421AE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401828}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 3, 4, 6, 4); }
    // 0x0240182C: 0xFC22002A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240182C}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 1, 2, 0); }
    // 0x02401830: 0xEC66102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401830}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 3, 6, 2); }
    // 0x02401834: 0x70601000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401834}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 4096); }
    // 0x02401838: 0x41820058
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401838}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02401890, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240181C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240181C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240181C);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02401890 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02401890, 7)) {
            NWII_MUSTTAIL return fv_live_3_02401890_p(NWII_PIN_PASS_LIVE(0xFFFFFEF7u, 0xFFFFFEC7u));
        }
        if (nwii_next == 0x0240183C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240183C, 7)) {
            NWII_MUSTTAIL return fv_live_3_0240183C_p(NWII_PIN_PASS_LIVE(0xFFFFFE9Fu, 0xFFFFFE97u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_live_3_0240181C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_3_0240181C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_3_02401890_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_3_0240183C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240183C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240183C: 0xECA2113A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240183C}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 5, 2, 2, 4); }
    // 0x02401840: 0xFCC04890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401840}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 6, 9); }
    // 0x02401844: 0x10C32420
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401844}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 6, 3, 4); }
    // 0x02401848: 0xFD010A6E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401848}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 8, 1, 9, 1); }
    // 0x0240184C: 0xECC9202A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240184C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 6, 9, 4); }
    // 0x02401850: 0x10C60914
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401850}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 6, 6, 4, 1); }
    // 0x02401854: 0x4800003C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401854}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02401890, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240183C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240183C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240183C);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02401890 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02401890, 7)) {
            NWII_MUSTTAIL return fv_live_3_02401890_p(NWII_PIN_PASS_LIVE(0xFFFFFEF7u, 0xFFFFFEC7u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_3_0240183C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_3_0240183C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_3_02401874_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_3_02401858_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02401858};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02401858: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x0240185C: 0xEC89002A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240185C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 4, 9, 0); }
    // 0x02401860: 0x11091C20
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401860}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 8, 9, 3); }
    // 0x02401864: 0xFCE0406E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401864}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 7, 0, 1, 8); }
    // 0x02401868: 0x10E10232
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401868}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 7, 1, 8); }
    // 0x0240186C: 0x11004890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240186C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 8, 9); }
    // 0x02401870: 0xEC832824
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401870}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 4, 3, 5); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02401858);
        throw;
    } catch (...) {
        cpu.pc = 0x02401858;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02401858);
        throw;
    }
    cpu.account(7);
    nwii_next = 0x02401874;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02401874 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02401874, 7)) {
            NWII_MUSTTAIL return fv_live_3_02401874_p(NWII_PIN_PASS_LIVE(0xFFFFFFBDu, 0xFFFFFFBDu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_3_02401858(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_3_02401858_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_3_024018AC_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_3_02401890_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_3_02401874_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02401874};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02401874: 0xD0940720
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401874}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 4, 20, 1824); }
    // 0x02401878: 0x10C82154
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401878}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 6, 8, 5, 4); }
    // 0x0240187C: 0xEC22182A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240187C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 1, 2, 3); }
    // 0x02401880: 0xEC21183A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401880}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 1, 1, 3, 0); }
    // 0x02401884: 0xFF811000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401884}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 7, 1, 2); }
    // 0x02401888: 0x70600020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401888}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 32); }
    // 0x0240188C: 0x41820020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240188C}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x024018AC, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02401874);
        throw;
    } catch (...) {
        cpu.pc = 0x02401874;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02401874);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x024018AC && nwii::runtime::pin::chain_lean(cpu.budget, 0x024018AC, 6)) {
            NWII_MUSTTAIL return fv_live_3_024018AC_p(NWII_PIN_PASS_LIVE(0xFFFFFDEAu, 0xFFFFFF6Eu));
        }
        if (nwii_next == 0x02401890 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02401890, 7)) {
            NWII_MUSTTAIL return fv_live_3_02401890_p(NWII_PIN_PASS_LIVE(0xFFFFFEF7u, 0xFFFFFEC7u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_3_02401874(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_3_02401874_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_3_024018AC_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_3_02401890_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02401890};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02401890: 0x1107127A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401890}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 8, 7, 9, 2); }
    // 0x02401894: 0xD0B405A8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401894}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 5, 20, 1448); }
    // 0x02401898: 0xFC400050
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02401898}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 2, 0); }
    // 0x0240189C: 0x10C60032
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240189C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 6, 6, 0); }
    // 0x024018A0: 0x10A6402A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018A0}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 5, 6, 8); }
    // 0x024018A4: 0x10604090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018A4}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 3, 8); }
    // 0x024018A8: 0xEC83213C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018A8}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 4, 3, 4, 4); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02401890);
        throw;
    } catch (...) {
        cpu.pc = 0x02401890;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02401890);
        throw;
    }
    cpu.account(7);
    nwii_next = 0x024018AC;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x024018AC && nwii::runtime::pin::chain_lean(cpu.budget, 0x024018AC, 6)) {
            NWII_MUSTTAIL return fv_live_3_024018AC_p(NWII_PIN_PASS_LIVE(0xFFFFFDEAu, 0xFFFFFF6Eu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_3_02401890(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_3_02401890_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_3_024018AC_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x024018AC};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x024018AC: 0xFC403850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018AC}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 2, 7); }
    // 0x024018B0: 0xFCE02818
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018B0}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 7, 5); }
    // 0x024018B4: 0xC9340258
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018B4}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 9, 20, 600); }
    // 0x024018B8: 0xFC003018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018B8}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 0, 6); }
    // 0x024018BC: 0x10832C60
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018BC}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge01(nwii_v, 4, 3, 5); }
    // 0x024018C0: 0x480FE740
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018C0}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x024018AC);
        throw;
    } catch (...) {
        cpu.pc = 0x024018AC;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x024018AC);
        throw;
    }
    cpu.account(6);
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_3_024018AC(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_3_024018AC_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_3_024018C4_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x024018C4};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x024018C4: 0x10C31854
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018C4}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 6, 3, 1, 3); }
    // 0x024018C8: 0xFC000818
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018C8}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 0, 1); }
    // 0x024018CC: 0x4E800020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024018CC}; nwii::runtime::pin::leaff::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x024018C4);
        throw;
    } catch (...) {
        cpu.pc = 0x024018C4;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x024018C4);
        throw;
    }
    cpu.account(3);
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_live_3_024018C4(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_3_024018C4_p, cpu, memory);
}
// program 4 loc
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_4_02402044_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_4_0240201C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_4_02402000_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02402000};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02402000: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02402004: 0xFD0730B8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402004}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 8, 7, 6, 2); }
    // 0x02402008: 0xFE080000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402008}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 4, 8, 0); }
    // 0x0240200C: 0xFC600890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240200C}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 3, 1); }
    // 0x02402010: 0xC0740008
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402010}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 3, 20, 8); }
    // 0x02402014: 0x70602000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402014}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 8192); }
    // 0x02402018: 0x4182002C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402018}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02402044, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02402000);
        throw;
    } catch (...) {
        cpu.pc = 0x02402000;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02402000);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02402044 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02402044, 8)) {
            NWII_MUSTTAIL return fv_loc_4_02402044_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x0240201C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240201C, 6)) {
            NWII_MUSTTAIL return fv_loc_4_0240201C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_4_02402000(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_4_02402000_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_4_02402034_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_4_0240201C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240201C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240201C: 0xFD27102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240201C}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 9, 7, 2); }
    // 0x02402020: 0x11230072
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402020}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 9, 3, 1); }
    // 0x02402024: 0x10053CA0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402024}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge10(nwii_v, 0, 5, 7); }
    // 0x02402028: 0xF01406E8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1768);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 0, nwii_ea, 0x02402028)) [[unlikely]] {
            cpu.pc = 0x02402028;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02402028);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 0, nwii_ea);
#endif
        }
    }
    // 0x0240202C: 0xF0F40458
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1112);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 7, nwii_ea, 0x0240202C)) [[unlikely]] {
            cpu.pc = 0x0240202C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240202C);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 7, nwii_ea);
#endif
        }
    }
    // 0x02402030: 0xEC6638BC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402030}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 3, 6, 7, 2); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240201C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240201C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240201C);
        throw;
    }
    cpu.account(6);
    nwii_next = 0x02402034;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02402034 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02402034, 4)) {
            NWII_MUSTTAIL return fv_loc_4_02402034_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_4_0240201C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_4_0240201C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_4_02402064_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_4_02402034_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02402034};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02402034: 0xC11400C0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402034}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 8, 20, 192); }
    // 0x02402038: 0xC8B403B0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402038}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 5, 20, 944); }
    // 0x0240203C: 0x10A048FA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240203C}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 5, 0, 3, 9); }
    // 0x02402040: 0x48000024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402040}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02402064, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02402034);
        throw;
    } catch (...) {
        cpu.pc = 0x02402034;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02402034);
        throw;
    }
    cpu.account(4);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02402064 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02402064, 6)) {
            NWII_MUSTTAIL return fv_loc_4_02402064_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_loc_4_02402034(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_4_02402034_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_4_0240207C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_4_02402064_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_4_02402044_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02402044};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02402044: 0xC8140148
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402044}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 0, 20, 328); }
    // 0x02402048: 0xFD004050
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402048}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 8, 8); }
    // 0x0240204C: 0xFC81482A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240204C}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 4, 1, 9); }
    // 0x02402050: 0xFF822000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402050}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 7, 2, 4); }
    // 0x02402054: 0x1065282A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402054}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 3, 5, 5); }
    // 0x02402058: 0xFC241978
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402058}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 1, 4, 3, 5); }
    // 0x0240205C: 0x70600020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240205C}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 32); }
    // 0x02402060: 0x4182001C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402060}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240207C, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02402044);
        throw;
    } catch (...) {
        cpu.pc = 0x02402044;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02402044);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240207C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240207C, 8)) {
            NWII_MUSTTAIL return fv_loc_4_0240207C_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x02402064 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02402064, 6)) {
            NWII_MUSTTAIL return fv_loc_4_02402064_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_loc_4_02402044(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_4_02402044_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_4_0240201C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_4_0240207C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_4_02402064_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02402064};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02402064: 0xFC480032
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402064}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 2, 8, 0); }
    // 0x02402068: 0x106908FA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402068}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 3, 9, 3, 1); }
    // 0x0240206C: 0xC0140288
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240206C}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 0, 20, 648); }
    // 0x02402070: 0xE03403A8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(936);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 1, nwii_ea, 0x02402070)) [[unlikely]] {
            cpu.pc = 0x02402070;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02402070);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 1, nwii_ea);
#endif
        }
    }
    // 0x02402074: 0x1129082A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402074}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 9, 9, 1); }
    // 0x02402078: 0x4200FFA4
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402078}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240201C, 16, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02402064);
        throw;
    } catch (...) {
        cpu.pc = 0x02402064;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02402064);
        throw;
    }
    cpu.account(6);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240201C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240201C, 6)) {
            NWII_MUSTTAIL return fv_loc_4_0240201C_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x0240207C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240207C, 8)) {
            NWII_MUSTTAIL return fv_loc_4_0240207C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_4_02402064(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_4_02402064_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_4_0240207C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240207C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240207C: 0xFCA00890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240207C}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 5, 1); }
    // 0x02402080: 0xEC023828
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402080}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 0, 2, 7); }
    // 0x02402084: 0xE0D48258
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(600);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<true>(cpu, memory, 6, nwii_ea, 0x02402084)) [[unlikely]] {
            cpu.pc = 0x02402084;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02402084);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<true>(cpu, memory, 6, nwii_ea);
#endif
        }
    }
    // 0x02402088: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x0240208C: 0xC91403D8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240208C}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 8, 20, 984); }
    // 0x02402090: 0xFD0940F8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402090}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 8, 9, 8, 3); }
    // 0x02402094: 0xC0340048
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402094}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 1, 20, 72); }
    // 0x02402098: 0x480FDF68
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402098}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240207C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240207C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240207C);
        throw;
    }
    cpu.account(8);
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_loc_4_0240207C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_4_0240207C_p, cpu, memory);
}
// program 4 live
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_4_02402044_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_4_0240201C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_4_02402000_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02402000};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02402000: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02402004: 0xFD0730B8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402004}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 8, 7, 6, 2); }
    // 0x02402008: 0xFE080000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402008}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 4, 8, 0); }
    // 0x0240200C: 0xFC600890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240200C}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 3, 1); }
    // 0x02402010: 0xC0740008
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402010}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 3, 20, 8); }
    // 0x02402014: 0x70602000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402014}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 8192); }
    // 0x02402018: 0x4182002C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402018}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02402044, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02402000);
        throw;
    } catch (...) {
        cpu.pc = 0x02402000;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02402000);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02402044 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02402044, 8)) {
            NWII_MUSTTAIL return fv_live_4_02402044_p(NWII_PIN_PASS_LIVE(0xFFFFFFE6u, 0xFFFFFFB6u));
        }
        if (nwii_next == 0x0240201C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240201C, 6)) {
            NWII_MUSTTAIL return fv_live_4_0240201C_p(NWII_PIN_PASS_LIVE(0xFFFFFCDEu, 0xFFFFFCBEu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_4_02402000(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_4_02402000_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_4_02402034_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_4_0240201C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240201C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240201C: 0xFD27102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240201C}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 9, 7, 2); }
    // 0x02402020: 0x11230072
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402020}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 9, 3, 1); }
    // 0x02402024: 0x10053CA0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402024}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge10(nwii_v, 0, 5, 7); }
    // 0x02402028: 0xF01406E8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1768);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 0, nwii_ea, 0x02402028)) [[unlikely]] {
            cpu.pc = 0x02402028;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02402028);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 0, nwii_ea);
#endif
        }
    }
    // 0x0240202C: 0xF0F40458
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1112);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 7, nwii_ea, 0x0240202C)) [[unlikely]] {
            cpu.pc = 0x0240202C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240202C);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 7, nwii_ea);
#endif
        }
    }
    // 0x02402030: 0xEC6638BC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402030}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 3, 6, 7, 2); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240201C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240201C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240201C);
        throw;
    }
    cpu.account(6);
    nwii_next = 0x02402034;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02402034 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02402034, 4)) {
            NWII_MUSTTAIL return fv_live_4_02402034_p(NWII_PIN_PASS_LIVE(0xFFFFFEDBu, 0xFFFFFE9Fu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_4_0240201C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_4_0240201C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_4_02402064_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_4_02402034_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02402034};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02402034: 0xC11400C0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402034}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 8, 20, 192); }
    // 0x02402038: 0xC8B403B0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402038}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 5, 20, 944); }
    // 0x0240203C: 0x10A048FA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240203C}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 5, 0, 3, 9); }
    // 0x02402040: 0x48000024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402040}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02402064, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02402034);
        throw;
    } catch (...) {
        cpu.pc = 0x02402034;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02402034);
        throw;
    }
    cpu.account(4);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02402064 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02402064, 6)) {
            NWII_MUSTTAIL return fv_live_4_02402064_p(NWII_PIN_PASS_LIVE(0xFFFFFFDBu, 0xFFFFFFBEu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_live_4_02402034(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_4_02402034_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_4_0240207C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_4_02402064_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_4_02402044_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02402044};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02402044: 0xC8140148
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402044}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 0, 20, 328); }
    // 0x02402048: 0xFD004050
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402048}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 8, 8); }
    // 0x0240204C: 0xFC81482A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240204C}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 4, 1, 9); }
    // 0x02402050: 0xFF822000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402050}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 7, 2, 4); }
    // 0x02402054: 0x1065282A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402054}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 3, 5, 5); }
    // 0x02402058: 0xFC241978
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402058}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 1, 4, 3, 5); }
    // 0x0240205C: 0x70600020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240205C}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 32); }
    // 0x02402060: 0x4182001C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402060}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240207C, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02402044);
        throw;
    } catch (...) {
        cpu.pc = 0x02402044;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02402044);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240207C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240207C, 8)) {
            NWII_MUSTTAIL return fv_live_4_0240207C_p(NWII_PIN_PASS_LIVE(0xFFFFFE9Eu, 0xFFFFFFBCu));
        }
        if (nwii_next == 0x02402064 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02402064, 6)) {
            NWII_MUSTTAIL return fv_live_4_02402064_p(NWII_PIN_PASS_LIVE(0xFFFFFFDBu, 0xFFFFFFBEu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_live_4_02402044(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_4_02402044_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_4_0240201C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_4_0240207C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_4_02402064_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02402064};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02402064: 0xFC480032
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402064}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 2, 8, 0); }
    // 0x02402068: 0x106908FA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402068}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 3, 9, 3, 1); }
    // 0x0240206C: 0xC0140288
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240206C}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 0, 20, 648); }
    // 0x02402070: 0xE03403A8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(936);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 1, nwii_ea, 0x02402070)) [[unlikely]] {
            cpu.pc = 0x02402070;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02402070);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 1, nwii_ea);
#endif
        }
    }
    // 0x02402074: 0x1129082A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402074}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 9, 9, 1); }
    // 0x02402078: 0x4200FFA4
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402078}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240201C, 16, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02402064);
        throw;
    } catch (...) {
        cpu.pc = 0x02402064;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02402064);
        throw;
    }
    cpu.account(6);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240201C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240201C, 6)) {
            NWII_MUSTTAIL return fv_live_4_0240201C_p(NWII_PIN_PASS_LIVE(0xFFFFFCDEu, 0xFFFFFCBEu));
        }
        if (nwii_next == 0x0240207C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240207C, 8)) {
            NWII_MUSTTAIL return fv_live_4_0240207C_p(NWII_PIN_PASS_LIVE(0xFFFFFE9Eu, 0xFFFFFFBCu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_4_02402064(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_4_02402064_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_4_0240207C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240207C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240207C: 0xFCA00890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240207C}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 5, 1); }
    // 0x02402080: 0xEC023828
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402080}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 0, 2, 7); }
    // 0x02402084: 0xE0D48258
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(600);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<true>(cpu, memory, 6, nwii_ea, 0x02402084)) [[unlikely]] {
            cpu.pc = 0x02402084;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02402084);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<true>(cpu, memory, 6, nwii_ea);
#endif
        }
    }
    // 0x02402088: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x0240208C: 0xC91403D8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240208C}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 8, 20, 984); }
    // 0x02402090: 0xFD0940F8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402090}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 8, 9, 8, 3); }
    // 0x02402094: 0xC0340048
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402094}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 1, 20, 72); }
    // 0x02402098: 0x480FDF68
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402098}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240207C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240207C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240207C);
        throw;
    }
    cpu.account(8);
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_live_4_0240207C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_4_0240207C_p, cpu, memory);
}
// program 5 loc
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_5_02402848_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_5_02402814_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_5_02402800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02402800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02402800: 0xC03401A8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402800}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 1, 20, 424); }
    // 0x02402804: 0xD09406E0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402804}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 4, 20, 1760); }
    // 0x02402808: 0xC0940248
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402808}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 4, 20, 584); }
    // 0x0240280C: 0x70600080
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240280C}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 128); }
    // 0x02402810: 0x41820038
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402810}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02402848, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02402800);
        throw;
    } catch (...) {
        cpu.pc = 0x02402800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02402800);
        throw;
    }
    cpu.account(5);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02402848 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02402848, 4)) {
            NWII_MUSTTAIL return fv_loc_5_02402848_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x02402814 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02402814, 4)) {
            NWII_MUSTTAIL return fv_loc_5_02402814_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_loc_5_02402800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_5_02402800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_5_02402824_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_5_02402814_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02402814};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02402814: 0xF0B40400
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1024);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 5, nwii_ea, 0x02402814)) [[unlikely]] {
            cpu.pc = 0x02402814;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02402814);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 5, nwii_ea);
#endif
        }
    }
    // 0x02402818: 0xFF832800
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402818}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 7, 3, 5); }
    // 0x0240281C: 0xEC25282A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240281C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 1, 5, 5); }
    // 0x02402820: 0xFCC01890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402820}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 6, 3); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02402814);
        throw;
    } catch (...) {
        cpu.pc = 0x02402814;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02402814);
        throw;
    }
    cpu.account(4);
    nwii_next = 0x02402824;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02402824 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02402824, 4)) {
            NWII_MUSTTAIL return fv_loc_5_02402824_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_loc_5_02402814(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_5_02402814_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_5_02402848_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_5_02402824_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02402824};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02402824: 0x1064427A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402824}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 3, 4, 9, 8); }
    // 0x02402828: 0x11092154
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402828}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 8, 9, 5, 4); }
    // 0x0240282C: 0xEC480272
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240282C}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 2, 8, 9); }
    // 0x02402830: 0x48000018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402830}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02402848, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02402824);
        throw;
    } catch (...) {
        cpu.pc = 0x02402824;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02402824);
        throw;
    }
    cpu.account(4);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02402848 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02402848, 4)) {
            NWII_MUSTTAIL return fv_loc_5_02402848_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_loc_5_02402824(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_5_02402824_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_5_02402848_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_5_02402834_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02402834};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02402834: 0xD11406B8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402834}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 8, 20, 1720); }
    // 0x02402838: 0x10850118
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402838}; nwii::runtime::pin::leaff::ppc::nopc::ps_muls0(nwii_v, 4, 5, 4); }
    // 0x0240283C: 0xEC40082A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240283C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 2, 0, 1); }
    // 0x02402840: 0xD1140600
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402840}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 8, 20, 1536); }
    // 0x02402844: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02402834);
        throw;
    } catch (...) {
        cpu.pc = 0x02402834;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02402834);
        throw;
    }
    cpu.account(5);
    nwii_next = 0x02402848;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02402848 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02402848, 4)) {
            NWII_MUSTTAIL return fv_loc_5_02402848_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_loc_5_02402834(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_5_02402834_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_5_02402848_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02402848};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02402848: 0xFCA7126E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402848}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 5, 7, 9, 2); }
    // 0x0240284C: 0xFC602018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240284C}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 3, 4); }
    // 0x02402850: 0xFCA02090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402850}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 5, 4); }
    // 0x02402854: 0x480FD7AC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402854}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02402848);
        throw;
    } catch (...) {
        cpu.pc = 0x02402848;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02402848);
        throw;
    }
    cpu.account(4);
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_loc_5_02402848(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_5_02402848_p, cpu, memory);
}
// program 5 live
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_5_02402848_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_5_02402814_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_5_02402800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02402800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02402800: 0xC03401A8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402800}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 1, 20, 424); }
    // 0x02402804: 0xD09406E0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402804}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 4, 20, 1760); }
    // 0x02402808: 0xC0940248
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402808}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 4, 20, 584); }
    // 0x0240280C: 0x70600080
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240280C}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 128); }
    // 0x02402810: 0x41820038
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402810}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02402848, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02402800);
        throw;
    } catch (...) {
        cpu.pc = 0x02402800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02402800);
        throw;
    }
    cpu.account(5);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02402848 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02402848, 4)) {
            NWII_MUSTTAIL return fv_live_5_02402848_p(NWII_PIN_PASS_LIVE(0xFFFFFFD7u, 0xFFFFFFF7u));
        }
        if (nwii_next == 0x02402814 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02402814, 4)) {
            NWII_MUSTTAIL return fv_live_5_02402814_p(NWII_PIN_PASS_LIVE(0xFFFFFFB9u, 0xFFFFFFF1u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_live_5_02402800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_5_02402800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_5_02402824_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_5_02402814_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02402814};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02402814: 0xF0B40400
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1024);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 5, nwii_ea, 0x02402814)) [[unlikely]] {
            cpu.pc = 0x02402814;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02402814);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 5, nwii_ea);
#endif
        }
    }
    // 0x02402818: 0xFF832800
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402818}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 7, 3, 5); }
    // 0x0240281C: 0xEC25282A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240281C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 1, 5, 5); }
    // 0x02402820: 0xFCC01890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402820}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 6, 3); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02402814);
        throw;
    } catch (...) {
        cpu.pc = 0x02402814;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02402814);
        throw;
    }
    cpu.account(4);
    nwii_next = 0x02402824;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02402824 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02402824, 4)) {
            NWII_MUSTTAIL return fv_live_5_02402824_p(NWII_PIN_PASS_LIVE(0xFFFFFFD3u, 0xFFFFFFF3u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_live_5_02402814(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_5_02402814_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_5_02402848_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_5_02402824_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02402824};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02402824: 0x1064427A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402824}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 3, 4, 9, 8); }
    // 0x02402828: 0x11092154
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402828}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 8, 9, 5, 4); }
    // 0x0240282C: 0xEC480272
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240282C}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 2, 8, 9); }
    // 0x02402830: 0x48000018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402830}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02402848, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02402824);
        throw;
    } catch (...) {
        cpu.pc = 0x02402824;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02402824);
        throw;
    }
    cpu.account(4);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02402848 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02402848, 4)) {
            NWII_MUSTTAIL return fv_live_5_02402848_p(NWII_PIN_PASS_LIVE(0xFFFFFFD7u, 0xFFFFFFF7u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_live_5_02402824(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_5_02402824_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_5_02402848_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_5_02402834_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02402834};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02402834: 0xD11406B8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402834}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 8, 20, 1720); }
    // 0x02402838: 0x10850118
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402838}; nwii::runtime::pin::leaff::ppc::nopc::ps_muls0(nwii_v, 4, 5, 4); }
    // 0x0240283C: 0xEC40082A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240283C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 2, 0, 1); }
    // 0x02402840: 0xD1140600
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402840}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 8, 20, 1536); }
    // 0x02402844: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02402834);
        throw;
    } catch (...) {
        cpu.pc = 0x02402834;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02402834);
        throw;
    }
    cpu.account(5);
    nwii_next = 0x02402848;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02402848 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02402848, 4)) {
            NWII_MUSTTAIL return fv_live_5_02402848_p(NWII_PIN_PASS_LIVE(0xFFFFFFD7u, 0xFFFFFFF7u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_live_5_02402834(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_5_02402834_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_5_02402848_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02402848};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02402848: 0xFCA7126E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402848}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 5, 7, 9, 2); }
    // 0x0240284C: 0xFC602018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240284C}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 3, 4); }
    // 0x02402850: 0xFCA02090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402850}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 5, 4); }
    // 0x02402854: 0x480FD7AC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02402854}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02402848);
        throw;
    } catch (...) {
        cpu.pc = 0x02402848;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02402848);
        throw;
    }
    cpu.account(4);
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_live_5_02402848(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_5_02402848_p, cpu, memory);
}
// program 6 loc
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_6_0240300C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_6_02403000_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403000};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403000: 0xEC81102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403000}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 4, 1, 2); }
    // 0x02403004: 0xFC2500F2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403004}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 1, 5, 3); }
    // 0x02403008: 0xEC224024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403008}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 1, 2, 8); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403000);
        throw;
    } catch (...) {
        cpu.pc = 0x02403000;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403000);
        throw;
    }
    cpu.account(3);
    nwii_next = 0x0240300C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240300C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240300C, 4)) {
            NWII_MUSTTAIL return fv_loc_6_0240300C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_loc_6_02403000(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_6_02403000_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_6_02403054_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_6_0240300C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240300C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240300C: 0xD0D40560
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240300C}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 6, 20, 1376); }
    // 0x02403010: 0xFCC02090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403010}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 6, 4); }
    // 0x02403014: 0xEC80297A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403014}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 4, 0, 5, 5); }
    // 0x02403018: 0x4800003D
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403018}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02403054, true); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240300C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240300C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240300C);
        throw;
    }
    cpu.account(4);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02403054 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403054, 4)) {
            NWII_MUSTTAIL return fv_loc_6_02403054_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_loc_6_0240300C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_6_0240300C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_6_02403038_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_6_02403030_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_6_0240301C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240301C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240301C: 0xECC6102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240301C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 6, 6, 2); }
    // 0x02403020: 0xED214824
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403020}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 9, 1, 9); }
    // 0x02403024: 0xECE52028
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403024}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 7, 5, 4); }
    // 0x02403028: 0x70602000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403028}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 8192); }
    // 0x0240302C: 0x4182000C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240302C}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02403038, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240301C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240301C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240301C);
        throw;
    }
    cpu.account(5);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02403038 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403038, 7)) {
            NWII_MUSTTAIL return fv_loc_6_02403038_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x02403030 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403030, 2)) {
            NWII_MUSTTAIL return fv_loc_6_02403030_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_loc_6_0240301C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_6_0240301C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_6_02403038_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_6_02403030_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403030};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403030: 0x10430132
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403030}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 2, 3, 4); }
    // 0x02403034: 0xFF040000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403034}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 6, 4, 0); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403030);
        throw;
    } catch (...) {
        cpu.pc = 0x02403030;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403030);
        throw;
    }
    cpu.account(2);
    nwii_next = 0x02403038;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02403038 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403038, 7)) {
            NWII_MUSTTAIL return fv_loc_6_02403038_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(2);
}

extern "C" void fv_loc_6_02403030(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_6_02403030_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_6_02403038_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403038};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403038: 0xED09107A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403038}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 8, 9, 2, 1); }
    // 0x0240303C: 0xECE401F2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240303C}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 7, 4, 7); }
    // 0x02403040: 0xFCA01850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403040}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 5, 3); }
    // 0x02403044: 0xD0540668
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403044}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 2, 20, 1640); }
    // 0x02403048: 0xED093024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403048}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 8, 9, 6); }
    // 0x0240304C: 0x10670132
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240304C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 3, 7, 4); }
    // 0x02403050: 0x480FCFB0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403050}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403038);
        throw;
    } catch (...) {
        cpu.pc = 0x02403038;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403038);
        throw;
    }
    cpu.account(7);
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_6_02403038(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_6_02403038_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_6_02403054_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403054};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403054: 0xFC260072
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403054}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 1, 6, 1); }
    // 0x02403058: 0xD8140520
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403058}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 0, 20, 1312); }
    // 0x0240305C: 0xC11401E8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240305C}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 8, 20, 488); }
    // 0x02403060: 0x4E800020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403060}; nwii::runtime::pin::leaff::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403054);
        throw;
    } catch (...) {
        cpu.pc = 0x02403054;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403054);
        throw;
    }
    cpu.account(4);
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_loc_6_02403054(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_6_02403054_p, cpu, memory);
}
// program 6 live
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_6_0240300C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_6_02403000_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403000};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403000: 0xEC81102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403000}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 4, 1, 2); }
    // 0x02403004: 0xFC2500F2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403004}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 1, 5, 3); }
    // 0x02403008: 0xEC224024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403008}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 1, 2, 8); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403000);
        throw;
    } catch (...) {
        cpu.pc = 0x02403000;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403000);
        throw;
    }
    cpu.account(3);
    nwii_next = 0x0240300C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240300C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240300C, 4)) {
            NWII_MUSTTAIL return fv_live_6_0240300C_p(NWII_PIN_PASS_LIVE(0xFFFFFFFFu, 0xFFFFFFEFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_live_6_02403000(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_6_02403000_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_6_02403054_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_6_0240300C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240300C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240300C: 0xD0D40560
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240300C}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 6, 20, 1376); }
    // 0x02403010: 0xFCC02090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403010}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 6, 4); }
    // 0x02403014: 0xEC80297A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403014}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 4, 0, 5, 5); }
    // 0x02403018: 0x4800003D
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403018}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02403054, true); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240300C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240300C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240300C);
        throw;
    }
    cpu.account(4);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02403054 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403054, 4)) {
            NWII_MUSTTAIL return fv_live_6_02403054_p(NWII_PIN_PASS_LIVE(0xFFFFFEFFu, 0xFFFFFEFFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_live_6_0240300C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_6_0240300C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_6_02403038_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_6_02403030_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_6_0240301C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240301C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240301C: 0xECC6102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240301C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 6, 6, 2); }
    // 0x02403020: 0xED214824
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403020}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 9, 1, 9); }
    // 0x02403024: 0xECE52028
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403024}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 7, 5, 4); }
    // 0x02403028: 0x70602000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403028}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 8192); }
    // 0x0240302C: 0x4182000C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240302C}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02403038, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240301C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240301C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240301C);
        throw;
    }
    cpu.account(5);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02403038 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403038, 7)) {
            NWII_MUSTTAIL return fv_live_6_02403038_p(NWII_PIN_PASS_LIVE(0xFFFFFEDFu, 0xFFFFFE77u));
        }
        if (nwii_next == 0x02403030 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403030, 2)) {
            NWII_MUSTTAIL return fv_live_6_02403030_p(NWII_PIN_PASS_LIVE(0xFFFFFEDBu, 0xFFFFFE7Bu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_live_6_0240301C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_6_0240301C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_6_02403038_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_6_02403030_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403030};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403030: 0x10430132
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403030}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 2, 3, 4); }
    // 0x02403034: 0xFF040000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403034}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 6, 4, 0); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403030);
        throw;
    } catch (...) {
        cpu.pc = 0x02403030;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403030);
        throw;
    }
    cpu.account(2);
    nwii_next = 0x02403038;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02403038 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403038, 7)) {
            NWII_MUSTTAIL return fv_live_6_02403038_p(NWII_PIN_PASS_LIVE(0xFFFFFEDFu, 0xFFFFFE77u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(2);
}

extern "C" void fv_live_6_02403030(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_6_02403030_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_6_02403038_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403038};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403038: 0xED09107A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403038}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 8, 9, 2, 1); }
    // 0x0240303C: 0xECE401F2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240303C}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 7, 4, 7); }
    // 0x02403040: 0xFCA01850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403040}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 5, 3); }
    // 0x02403044: 0xD0540668
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403044}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 2, 20, 1640); }
    // 0x02403048: 0xED093024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403048}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 8, 9, 6); }
    // 0x0240304C: 0x10670132
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240304C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 3, 7, 4); }
    // 0x02403050: 0x480FCFB0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403050}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403038);
        throw;
    } catch (...) {
        cpu.pc = 0x02403038;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403038);
        throw;
    }
    cpu.account(7);
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_6_02403038(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_6_02403038_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_6_02403054_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403054};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403054: 0xFC260072
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403054}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 1, 6, 1); }
    // 0x02403058: 0xD8140520
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403058}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 0, 20, 1312); }
    // 0x0240305C: 0xC11401E8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240305C}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 8, 20, 488); }
    // 0x02403060: 0x4E800020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403060}; nwii::runtime::pin::leaff::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403054);
        throw;
    } catch (...) {
        cpu.pc = 0x02403054;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403054);
        throw;
    }
    cpu.account(4);
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_live_6_02403054(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_6_02403054_p, cpu, memory);
}
// program 7 loc
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_7_0240380C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_7_02403800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403800: 0xECE7482A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403800}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 7, 7, 9); }
    // 0x02403804: 0x106238FA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403804}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 3, 2, 3, 7); }
    // 0x02403808: 0xFE063000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403808}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 4, 6, 6); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403800);
        throw;
    } catch (...) {
        cpu.pc = 0x02403800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403800);
        throw;
    }
    cpu.account(3);
    nwii_next = 0x0240380C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240380C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240380C, 6)) {
            NWII_MUSTTAIL return fv_loc_7_0240380C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_loc_7_02403800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_7_02403800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_7_02403840_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_7_0240380C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240380C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240380C: 0xD87404B0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240380C}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 3, 20, 1200); }
    // 0x02403810: 0x10240098
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403810}; nwii::runtime::pin::leaff::ppc::nopc::ps_muls0(nwii_v, 1, 4, 2); }
    // 0x02403814: 0xC8940358
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403814}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 4, 20, 856); }
    // 0x02403818: 0x10620420
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403818}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 3, 2, 0); }
    // 0x0240381C: 0xFD201890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240381C}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 9, 3); }
    // 0x02403820: 0x48000020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403820}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02403840, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240380C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240380C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240380C);
        throw;
    }
    cpu.account(6);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02403840 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403840, 8)) {
            NWII_MUSTTAIL return fv_loc_7_02403840_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_7_0240380C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_7_0240380C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_7_02403878_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_7_02403840_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_7_02403824_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403824};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403824: 0xFD04302E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403824}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 8, 4, 0, 6); }
    // 0x02403828: 0xFCC200AE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403828}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 6, 2, 2, 0); }
    // 0x0240382C: 0x10A04090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240382C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 5, 8); }
    // 0x02403830: 0xEC2539FA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403830}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 1, 5, 7, 7); }
    // 0x02403834: 0xF11407E0
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(2016);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 8, nwii_ea, 0x02403834)) [[unlikely]] {
            cpu.pc = 0x02403834;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02403834);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 8, nwii_ea);
#endif
        }
    }
    // 0x02403838: 0x70601000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403838}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 4096); }
    // 0x0240383C: 0x4182003C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240383C}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02403878, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403824);
        throw;
    } catch (...) {
        cpu.pc = 0x02403824;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403824);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02403878 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403878, 8)) {
            NWII_MUSTTAIL return fv_loc_7_02403878_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x02403840 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403840, 8)) {
            NWII_MUSTTAIL return fv_loc_7_02403840_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_7_02403824(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_7_02403824_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_7_02403878_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_7_02403840_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403840};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403840: 0xFC083A78
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403840}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 0, 8, 7, 9); }
    // 0x02403844: 0xE0B40260
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(608);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 5, nwii_ea, 0x02403844)) [[unlikely]] {
            cpu.pc = 0x02403844;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02403844);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 5, nwii_ea);
#endif
        }
    }
    // 0x02403848: 0xECC900F2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403848}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 6, 9, 3); }
    // 0x0240384C: 0xF0940440
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1088);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 4, nwii_ea, 0x0240384C)) [[unlikely]] {
            cpu.pc = 0x0240384C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240384C);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 4, nwii_ea);
#endif
        }
    }
    // 0x02403850: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02403854: 0x10E33254
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403854}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 7, 3, 9, 6); }
    // 0x02403858: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x0240385C: 0x4800001C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240385C}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02403878, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403840);
        throw;
    } catch (...) {
        cpu.pc = 0x02403840;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403840);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02403878 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403878, 8)) {
            NWII_MUSTTAIL return fv_loc_7_02403878_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_loc_7_02403840(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_7_02403840_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_7_02403878_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_7_02403860_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403860};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403860: 0xED090232
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403860}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 8, 9, 8); }
    // 0x02403864: 0xFC631A6E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403864}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 3, 3, 9, 3); }
    // 0x02403868: 0xFF003800
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403868}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 6, 0, 7); }
    // 0x0240386C: 0xFD2638B8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240386C}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 9, 6, 7, 2); }
    // 0x02403870: 0xEC66182A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403870}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 3, 6, 3); }
    // 0x02403874: 0x10C6007A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403874}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 6, 6, 1, 0); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403860);
        throw;
    } catch (...) {
        cpu.pc = 0x02403860;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403860);
        throw;
    }
    cpu.account(6);
    nwii_next = 0x02403878;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02403878 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403878, 8)) {
            NWII_MUSTTAIL return fv_loc_7_02403878_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_7_02403860(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_7_02403860_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_7_02403878_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403878};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403878: 0xE11402F8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(760);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 8, nwii_ea, 0x02403878)) [[unlikely]] {
            cpu.pc = 0x02403878;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02403878);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 8, nwii_ea);
#endif
        }
    }
    // 0x0240387C: 0xECC4102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240387C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 6, 4, 2); }
    // 0x02403880: 0xC8B40248
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403880}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 5, 20, 584); }
    // 0x02403884: 0xFD0600B8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403884}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 8, 6, 0, 2); }
    // 0x02403888: 0x10231214
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403888}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 1, 3, 8, 2); }
    // 0x0240388C: 0xEC88402A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240388C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 4, 8, 8); }
    // 0x02403890: 0xD1140590
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403890}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 8, 20, 1424); }
    // 0x02403894: 0x480FC76C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403894}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403878);
        throw;
    } catch (...) {
        cpu.pc = 0x02403878;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403878);
        throw;
    }
    cpu.account(8);
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_loc_7_02403878(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_7_02403878_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_7_02403898_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403898};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403898: 0x10203854
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403898}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 1, 0, 1, 7); }
    // 0x0240389C: 0xFC201018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240389C}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 1, 2); }
    // 0x024038A0: 0xFC802090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024038A0}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 4, 4); }
    // 0x024038A4: 0xFD204018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024038A4}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 9, 8); }
    // 0x024038A8: 0x11044CE0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024038A8}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge11(nwii_v, 8, 4, 9); }
    // 0x024038AC: 0x4E800020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024038AC}; nwii::runtime::pin::leaff::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403898);
        throw;
    } catch (...) {
        cpu.pc = 0x02403898;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403898);
        throw;
    }
    cpu.account(6);
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_7_02403898(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_7_02403898_p, cpu, memory);
}
// program 7 live
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_7_0240380C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_7_02403800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403800: 0xECE7482A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403800}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 7, 7, 9); }
    // 0x02403804: 0x106238FA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403804}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 3, 2, 3, 7); }
    // 0x02403808: 0xFE063000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403808}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 4, 6, 6); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403800);
        throw;
    } catch (...) {
        cpu.pc = 0x02403800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403800);
        throw;
    }
    cpu.account(3);
    nwii_next = 0x0240380C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240380C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240380C, 6)) {
            NWII_MUSTTAIL return fv_live_7_0240380C_p(NWII_PIN_PASS_LIVE(0xFFFFFD9Du, 0xFFFFFE15u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_live_7_02403800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_7_02403800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_7_02403840_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_7_0240380C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240380C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240380C: 0xD87404B0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240380C}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 3, 20, 1200); }
    // 0x02403810: 0x10240098
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403810}; nwii::runtime::pin::leaff::ppc::nopc::ps_muls0(nwii_v, 1, 4, 2); }
    // 0x02403814: 0xC8940358
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403814}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 4, 20, 856); }
    // 0x02403818: 0x10620420
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403818}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 3, 2, 0); }
    // 0x0240381C: 0xFD201890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240381C}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 9, 3); }
    // 0x02403820: 0x48000020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403820}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02403840, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240380C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240380C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240380C);
        throw;
    }
    cpu.account(6);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02403840 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403840, 8)) {
            NWII_MUSTTAIL return fv_live_7_02403840_p(NWII_PIN_PASS_LIVE(0xFFFFFF9Cu, 0xFFFFFE1Du));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_7_0240380C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_7_0240380C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_7_02403878_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_7_02403840_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_7_02403824_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403824};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403824: 0xFD04302E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403824}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 8, 4, 0, 6); }
    // 0x02403828: 0xFCC200AE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403828}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 6, 2, 2, 0); }
    // 0x0240382C: 0x10A04090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240382C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 5, 8); }
    // 0x02403830: 0xEC2539FA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403830}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 1, 5, 7, 7); }
    // 0x02403834: 0xF11407E0
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(2016);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 8, nwii_ea, 0x02403834)) [[unlikely]] {
            cpu.pc = 0x02403834;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02403834);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 8, nwii_ea);
#endif
        }
    }
    // 0x02403838: 0x70601000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403838}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 4096); }
    // 0x0240383C: 0x4182003C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240383C}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02403878, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403824);
        throw;
    } catch (...) {
        cpu.pc = 0x02403824;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403824);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02403878 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403878, 8)) {
            NWII_MUSTTAIL return fv_live_7_02403878_p(NWII_PIN_PASS_LIVE(0xFFFFFE9Du, 0xFFFFFEADu));
        }
        if (nwii_next == 0x02403840 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403840, 8)) {
            NWII_MUSTTAIL return fv_live_7_02403840_p(NWII_PIN_PASS_LIVE(0xFFFFFF9Cu, 0xFFFFFE1Du));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_7_02403824(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_7_02403824_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_7_02403878_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_7_02403840_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403840};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403840: 0xFC083A78
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403840}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 0, 8, 7, 9); }
    // 0x02403844: 0xE0B40260
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(608);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 5, nwii_ea, 0x02403844)) [[unlikely]] {
            cpu.pc = 0x02403844;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02403844);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 5, nwii_ea);
#endif
        }
    }
    // 0x02403848: 0xECC900F2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403848}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 6, 9, 3); }
    // 0x0240384C: 0xF0940440
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1088);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 4, nwii_ea, 0x0240384C)) [[unlikely]] {
            cpu.pc = 0x0240384C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240384C);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 4, nwii_ea);
#endif
        }
    }
    // 0x02403850: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02403854: 0x10E33254
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403854}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 7, 3, 9, 6); }
    // 0x02403858: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x0240385C: 0x4800001C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240385C}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02403878, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403840);
        throw;
    } catch (...) {
        cpu.pc = 0x02403840;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403840);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02403878 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403878, 8)) {
            NWII_MUSTTAIL return fv_live_7_02403878_p(NWII_PIN_PASS_LIVE(0xFFFFFE9Du, 0xFFFFFEADu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_live_7_02403840(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_7_02403840_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_7_02403878_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_7_02403860_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403860};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403860: 0xED090232
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403860}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 8, 9, 8); }
    // 0x02403864: 0xFC631A6E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403864}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 3, 3, 9, 3); }
    // 0x02403868: 0xFF003800
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403868}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 6, 0, 7); }
    // 0x0240386C: 0xFD2638B8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240386C}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 9, 6, 7, 2); }
    // 0x02403870: 0xEC66182A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403870}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 3, 6, 3); }
    // 0x02403874: 0x10C6007A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403874}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 6, 6, 1, 0); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403860);
        throw;
    } catch (...) {
        cpu.pc = 0x02403860;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403860);
        throw;
    }
    cpu.account(6);
    nwii_next = 0x02403878;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02403878 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403878, 8)) {
            NWII_MUSTTAIL return fv_live_7_02403878_p(NWII_PIN_PASS_LIVE(0xFFFFFE9Du, 0xFFFFFEADu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_7_02403860(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_7_02403860_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_7_02403878_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403878};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403878: 0xE11402F8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(760);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 8, nwii_ea, 0x02403878)) [[unlikely]] {
            cpu.pc = 0x02403878;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02403878);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 8, nwii_ea);
#endif
        }
    }
    // 0x0240387C: 0xECC4102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240387C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 6, 4, 2); }
    // 0x02403880: 0xC8B40248
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403880}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 5, 20, 584); }
    // 0x02403884: 0xFD0600B8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403884}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 8, 6, 0, 2); }
    // 0x02403888: 0x10231214
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403888}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 1, 3, 8, 2); }
    // 0x0240388C: 0xEC88402A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240388C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 4, 8, 8); }
    // 0x02403890: 0xD1140590
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403890}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 8, 20, 1424); }
    // 0x02403894: 0x480FC76C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403894}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403878);
        throw;
    } catch (...) {
        cpu.pc = 0x02403878;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403878);
        throw;
    }
    cpu.account(8);
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_live_7_02403878(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_7_02403878_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_7_02403898_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403898};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403898: 0x10203854
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403898}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 1, 0, 1, 7); }
    // 0x0240389C: 0xFC201018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240389C}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 1, 2); }
    // 0x024038A0: 0xFC802090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024038A0}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 4, 4); }
    // 0x024038A4: 0xFD204018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024038A4}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 9, 8); }
    // 0x024038A8: 0x11044CE0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024038A8}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge11(nwii_v, 8, 4, 9); }
    // 0x024038AC: 0x4E800020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024038AC}; nwii::runtime::pin::leaff::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403898);
        throw;
    } catch (...) {
        cpu.pc = 0x02403898;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403898);
        throw;
    }
    cpu.account(6);
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_7_02403898(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_7_02403898_p, cpu, memory);
}
// program 7 mut (lane 3 removed at fv_live_7_0240380C)
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_7_0240380C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_7_02403800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403800: 0xECE7482A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403800}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 7, 7, 9); }
    // 0x02403804: 0x106238FA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403804}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 3, 2, 3, 7); }
    // 0x02403808: 0xFE063000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403808}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 4, 6, 6); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403800);
        throw;
    } catch (...) {
        cpu.pc = 0x02403800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403800);
        throw;
    }
    cpu.account(3);
    nwii_next = 0x0240380C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240380C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240380C, 6)) {
            NWII_MUSTTAIL return fv_mut_7_0240380C_p(NWII_PIN_PASS_LIVE(0xFFFFFD95u, 0xFFFFFE15u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_mut_7_02403800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_7_02403800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_7_02403840_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_7_0240380C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240380C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240380C: 0xD87404B0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240380C}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 3, 20, 1200); }
    // 0x02403810: 0x10240098
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403810}; nwii::runtime::pin::leaff::ppc::nopc::ps_muls0(nwii_v, 1, 4, 2); }
    // 0x02403814: 0xC8940358
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403814}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 4, 20, 856); }
    // 0x02403818: 0x10620420
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403818}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 3, 2, 0); }
    // 0x0240381C: 0xFD201890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240381C}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 9, 3); }
    // 0x02403820: 0x48000020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403820}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02403840, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240380C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240380C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240380C);
        throw;
    }
    cpu.account(6);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02403840 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403840, 8)) {
            NWII_MUSTTAIL return fv_mut_7_02403840_p(NWII_PIN_PASS_LIVE(0xFFFFFF9Cu, 0xFFFFFE1Du));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_mut_7_0240380C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_7_0240380C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_7_02403878_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_mut_7_02403840_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_7_02403824_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403824};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403824: 0xFD04302E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403824}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 8, 4, 0, 6); }
    // 0x02403828: 0xFCC200AE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403828}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 6, 2, 2, 0); }
    // 0x0240382C: 0x10A04090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240382C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 5, 8); }
    // 0x02403830: 0xEC2539FA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403830}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 1, 5, 7, 7); }
    // 0x02403834: 0xF11407E0
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(2016);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 8, nwii_ea, 0x02403834)) [[unlikely]] {
            cpu.pc = 0x02403834;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02403834);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 8, nwii_ea);
#endif
        }
    }
    // 0x02403838: 0x70601000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403838}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 4096); }
    // 0x0240383C: 0x4182003C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240383C}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02403878, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403824);
        throw;
    } catch (...) {
        cpu.pc = 0x02403824;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403824);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02403878 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403878, 8)) {
            NWII_MUSTTAIL return fv_mut_7_02403878_p(NWII_PIN_PASS_LIVE(0xFFFFFE9Du, 0xFFFFFEADu));
        }
        if (nwii_next == 0x02403840 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403840, 8)) {
            NWII_MUSTTAIL return fv_mut_7_02403840_p(NWII_PIN_PASS_LIVE(0xFFFFFF9Cu, 0xFFFFFE1Du));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_mut_7_02403824(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_7_02403824_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_7_02403878_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_7_02403840_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403840};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403840: 0xFC083A78
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403840}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 0, 8, 7, 9); }
    // 0x02403844: 0xE0B40260
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(608);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 5, nwii_ea, 0x02403844)) [[unlikely]] {
            cpu.pc = 0x02403844;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02403844);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 5, nwii_ea);
#endif
        }
    }
    // 0x02403848: 0xECC900F2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403848}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 6, 9, 3); }
    // 0x0240384C: 0xF0940440
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1088);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 4, nwii_ea, 0x0240384C)) [[unlikely]] {
            cpu.pc = 0x0240384C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240384C);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 4, nwii_ea);
#endif
        }
    }
    // 0x02403850: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02403854: 0x10E33254
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403854}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 7, 3, 9, 6); }
    // 0x02403858: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x0240385C: 0x4800001C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240385C}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02403878, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403840);
        throw;
    } catch (...) {
        cpu.pc = 0x02403840;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403840);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02403878 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403878, 8)) {
            NWII_MUSTTAIL return fv_mut_7_02403878_p(NWII_PIN_PASS_LIVE(0xFFFFFE9Du, 0xFFFFFEADu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_mut_7_02403840(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_7_02403840_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_7_02403878_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_7_02403860_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403860};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403860: 0xED090232
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403860}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 8, 9, 8); }
    // 0x02403864: 0xFC631A6E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403864}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 3, 3, 9, 3); }
    // 0x02403868: 0xFF003800
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403868}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 6, 0, 7); }
    // 0x0240386C: 0xFD2638B8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240386C}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 9, 6, 7, 2); }
    // 0x02403870: 0xEC66182A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403870}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 3, 6, 3); }
    // 0x02403874: 0x10C6007A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403874}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 6, 6, 1, 0); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403860);
        throw;
    } catch (...) {
        cpu.pc = 0x02403860;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403860);
        throw;
    }
    cpu.account(6);
    nwii_next = 0x02403878;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02403878 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02403878, 8)) {
            NWII_MUSTTAIL return fv_mut_7_02403878_p(NWII_PIN_PASS_LIVE(0xFFFFFE9Du, 0xFFFFFEADu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_mut_7_02403860(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_7_02403860_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_mut_7_02403878_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403878};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403878: 0xE11402F8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(760);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 8, nwii_ea, 0x02403878)) [[unlikely]] {
            cpu.pc = 0x02403878;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02403878);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 8, nwii_ea);
#endif
        }
    }
    // 0x0240387C: 0xECC4102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240387C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 6, 4, 2); }
    // 0x02403880: 0xC8B40248
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403880}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 5, 20, 584); }
    // 0x02403884: 0xFD0600B8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403884}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 8, 6, 0, 2); }
    // 0x02403888: 0x10231214
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403888}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 1, 3, 8, 2); }
    // 0x0240388C: 0xEC88402A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240388C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 4, 8, 8); }
    // 0x02403890: 0xD1140590
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403890}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 8, 20, 1424); }
    // 0x02403894: 0x480FC76C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403894}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403878);
        throw;
    } catch (...) {
        cpu.pc = 0x02403878;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403878);
        throw;
    }
    cpu.account(8);
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_mut_7_02403878(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_7_02403878_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_mut_7_02403898_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02403898};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02403898: 0x10203854
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02403898}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 1, 0, 1, 7); }
    // 0x0240389C: 0xFC201018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240389C}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 1, 2); }
    // 0x024038A0: 0xFC802090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024038A0}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 4, 4); }
    // 0x024038A4: 0xFD204018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024038A4}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 9, 8); }
    // 0x024038A8: 0x11044CE0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024038A8}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge11(nwii_v, 8, 4, 9); }
    // 0x024038AC: 0x4E800020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024038AC}; nwii::runtime::pin::leaff::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02403898);
        throw;
    } catch (...) {
        cpu.pc = 0x02403898;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02403898);
        throw;
    }
    cpu.account(6);
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_mut_7_02403898(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_7_02403898_p, cpu, memory);
}
// program 8 loc
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_8_02404014_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_8_02404000_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404000};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404000: 0x1104482A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404000}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 8, 4, 9); }
    // 0x02404004: 0xC1340338
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404004}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 9, 20, 824); }
    // 0x02404008: 0xE0340240
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(576);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 1, nwii_ea, 0x02404008)) [[unlikely]] {
            cpu.pc = 0x02404008;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02404008);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 1, nwii_ea);
#endif
        }
    }
    // 0x0240400C: 0x102101B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240400C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 1, 1, 6); }
    // 0x02404010: 0xFC404890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404010}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 2, 9); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404000);
        throw;
    } catch (...) {
        cpu.pc = 0x02404000;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404000);
        throw;
    }
    cpu.account(5);
    nwii_next = 0x02404014;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02404014 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404014, 5)) {
            NWII_MUSTTAIL return fv_loc_8_02404014_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_loc_8_02404000(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_8_02404000_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_8_02404054_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_8_02404028_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_8_02404014_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404014};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404014: 0x10082420
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404014}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 0, 8, 4); }
    // 0x02404018: 0xFC26002A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404018}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 1, 6, 0); }
    // 0x0240401C: 0xECC1197A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240401C}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 6, 1, 3, 5); }
    // 0x02404020: 0x70600020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404020}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 32); }
    // 0x02404024: 0x41820030
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404024}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02404054, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404014);
        throw;
    } catch (...) {
        cpu.pc = 0x02404014;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404014);
        throw;
    }
    cpu.account(5);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02404054 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404054, 6)) {
            NWII_MUSTTAIL return fv_loc_8_02404054_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x02404028 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404028, 5)) {
            NWII_MUSTTAIL return fv_loc_8_02404028_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_loc_8_02404014(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_8_02404014_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_8_0240403C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_8_02404028_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404028};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404028: 0x10601090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404028}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 3, 2); }
    // 0x0240402C: 0xFCA92A6E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240402C}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 5, 9, 9, 5); }
    // 0x02404030: 0xFC0601EE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404030}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 0, 6, 7, 0); }
    // 0x02404034: 0x10A01090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404034}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 5, 2); }
    // 0x02404038: 0xD1340548
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404038}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 9, 20, 1352); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404028);
        throw;
    } catch (...) {
        cpu.pc = 0x02404028;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404028);
        throw;
    }
    cpu.account(5);
    nwii_next = 0x0240403C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240403C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240403C, 6)) {
            NWII_MUSTTAIL return fv_loc_8_0240403C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_loc_8_02404028(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_8_02404028_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_8_0240406C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_8_02404054_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_8_0240403C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240403C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240403C: 0xC83402B8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240403C}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 1, 20, 696); }
    // 0x02404040: 0xECE1302A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404040}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 7, 1, 6); }
    // 0x02404044: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02404048: 0xE0F40260
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(608);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 7, nwii_ea, 0x02404048)) [[unlikely]] {
            cpu.pc = 0x02404048;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02404048);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 7, nwii_ea);
#endif
        }
    }
    // 0x0240404C: 0x70600020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240404C}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 32); }
    // 0x02404050: 0x4182001C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404050}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240406C, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240403C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240403C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240403C);
        throw;
    }
    cpu.account(6);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240406C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240406C, 7)) {
            NWII_MUSTTAIL return fv_loc_8_0240406C_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x02404054 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404054, 6)) {
            NWII_MUSTTAIL return fv_loc_8_02404054_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_8_0240403C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_8_0240403C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_8_02404088_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_8_02404054_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404054};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404054: 0x11210158
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404054}; nwii::runtime::pin::leaff::ppc::nopc::ps_muls0(nwii_v, 9, 1, 5); }
    // 0x02404058: 0xFD001890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404058}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 8, 3); }
    // 0x0240405C: 0xFC402850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240405C}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 2, 5); }
    // 0x02404060: 0x10A501B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404060}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 5, 5, 6); }
    // 0x02404064: 0x112001B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404064}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 9, 0, 6); }
    // 0x02404068: 0x48000020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404068}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02404088, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404054);
        throw;
    } catch (...) {
        cpu.pc = 0x02404054;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404054);
        throw;
    }
    cpu.account(6);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02404088 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404088, 3)) {
            NWII_MUSTTAIL return fv_loc_8_02404088_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_8_02404054(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_8_02404054_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_8_02404088_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_8_0240406C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240406C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240406C: 0xECA5002A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240406C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 5, 5, 0); }
    // 0x02404070: 0x1107197A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404070}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 8, 7, 5, 3); }
    // 0x02404074: 0xD1140790
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404074}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 8, 20, 1936); }
    // 0x02404078: 0x10A82420
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404078}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 5, 8, 4); }
    // 0x0240407C: 0xC0540258
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240407C}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 2, 20, 600); }
    // 0x02404080: 0xECA04028
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404080}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 5, 0, 8); }
    // 0x02404084: 0xC0D400B0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404084}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 6, 20, 176); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240406C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240406C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240406C);
        throw;
    }
    cpu.account(7);
    nwii_next = 0x02404088;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02404088 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404088, 3)) {
            NWII_MUSTTAIL return fv_loc_8_02404088_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_8_0240406C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_8_0240406C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_8_02404088_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404088};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404088: 0x10C80058
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404088}; nwii::runtime::pin::leaff::ppc::nopc::ps_muls0(nwii_v, 6, 8, 1); }
    // 0x0240408C: 0xF0B40458
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1112);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 5, nwii_ea, 0x0240408C)) [[unlikely]] {
            cpu.pc = 0x0240408C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240408C);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 5, nwii_ea);
#endif
        }
    }
    // 0x02404090: 0x480FBF70
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404090}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404088);
        throw;
    } catch (...) {
        cpu.pc = 0x02404088;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404088);
        throw;
    }
    cpu.account(3);
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_loc_8_02404088(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_8_02404088_p, cpu, memory);
}
// program 8 live
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_8_02404014_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_8_02404000_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404000};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404000: 0x1104482A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404000}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 8, 4, 9); }
    // 0x02404004: 0xC1340338
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404004}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 9, 20, 824); }
    // 0x02404008: 0xE0340240
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(576);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 1, nwii_ea, 0x02404008)) [[unlikely]] {
            cpu.pc = 0x02404008;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02404008);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 1, nwii_ea);
#endif
        }
    }
    // 0x0240400C: 0x102101B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240400C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 1, 1, 6); }
    // 0x02404010: 0xFC404890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404010}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 2, 9); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404000);
        throw;
    } catch (...) {
        cpu.pc = 0x02404000;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404000);
        throw;
    }
    cpu.account(5);
    nwii_next = 0x02404014;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02404014 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404014, 5)) {
            NWII_MUSTTAIL return fv_live_8_02404014_p(NWII_PIN_PASS_LIVE(0xFFFFFFFCu, 0xFFFFFFBEu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_live_8_02404000(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_8_02404000_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_8_02404054_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_8_02404028_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_8_02404014_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404014};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404014: 0x10082420
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404014}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 0, 8, 4); }
    // 0x02404018: 0xFC26002A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404018}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 1, 6, 0); }
    // 0x0240401C: 0xECC1197A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240401C}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 6, 1, 3, 5); }
    // 0x02404020: 0x70600020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404020}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 32); }
    // 0x02404024: 0x41820030
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404024}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02404054, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404014);
        throw;
    } catch (...) {
        cpu.pc = 0x02404014;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404014);
        throw;
    }
    cpu.account(5);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02404054 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404054, 6)) {
            NWII_MUSTTAIL return fv_live_8_02404054_p(NWII_PIN_PASS_LIVE(0xFFFFFCFBu, 0xFFFFFDFFu));
        }
        if (nwii_next == 0x02404028 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404028, 5)) {
            NWII_MUSTTAIL return fv_live_8_02404028_p(NWII_PIN_PASS_LIVE(0xFFFFFEF5u, 0xFFFFFF57u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_live_8_02404014(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_8_02404014_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_8_0240403C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_8_02404028_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404028};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404028: 0x10601090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404028}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 3, 2); }
    // 0x0240402C: 0xFCA92A6E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240402C}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 5, 9, 9, 5); }
    // 0x02404030: 0xFC0601EE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404030}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 0, 6, 7, 0); }
    // 0x02404034: 0x10A01090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404034}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 5, 2); }
    // 0x02404038: 0xD1340548
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404038}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 9, 20, 1352); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404028);
        throw;
    } catch (...) {
        cpu.pc = 0x02404028;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404028);
        throw;
    }
    cpu.account(5);
    nwii_next = 0x0240403C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240403C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240403C, 6)) {
            NWII_MUSTTAIL return fv_live_8_0240403C_p(NWII_PIN_PASS_LIVE(0xFFFFFE79u, 0xFFFFFF7Fu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_live_8_02404028(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_8_02404028_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_8_0240406C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_8_02404054_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_8_0240403C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240403C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240403C: 0xC83402B8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240403C}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 1, 20, 696); }
    // 0x02404040: 0xECE1302A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404040}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 7, 1, 6); }
    // 0x02404044: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02404048: 0xE0F40260
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(608);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 7, nwii_ea, 0x02404048)) [[unlikely]] {
            cpu.pc = 0x02404048;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02404048);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 7, nwii_ea);
#endif
        }
    }
    // 0x0240404C: 0x70600020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240404C}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 32); }
    // 0x02404050: 0x4182001C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404050}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240406C, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240403C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240403C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240403C);
        throw;
    }
    cpu.account(6);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240406C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240406C, 7)) {
            NWII_MUSTTAIL return fv_live_8_0240406C_p(NWII_PIN_PASS_LIVE(0xFFFFFEBBu, 0xFFFFFE9Bu));
        }
        if (nwii_next == 0x02404054 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404054, 6)) {
            NWII_MUSTTAIL return fv_live_8_02404054_p(NWII_PIN_PASS_LIVE(0xFFFFFCFBu, 0xFFFFFDFFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_8_0240403C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_8_0240403C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_8_02404088_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_8_02404054_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404054};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404054: 0x11210158
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404054}; nwii::runtime::pin::leaff::ppc::nopc::ps_muls0(nwii_v, 9, 1, 5); }
    // 0x02404058: 0xFD001890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404058}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 8, 3); }
    // 0x0240405C: 0xFC402850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240405C}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 2, 5); }
    // 0x02404060: 0x10A501B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404060}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 5, 5, 6); }
    // 0x02404064: 0x112001B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404064}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 9, 0, 6); }
    // 0x02404068: 0x48000020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404068}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02404088, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404054);
        throw;
    } catch (...) {
        cpu.pc = 0x02404054;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404054);
        throw;
    }
    cpu.account(6);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02404088 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404088, 3)) {
            NWII_MUSTTAIL return fv_live_8_02404088_p(NWII_PIN_PASS_LIVE(0xFFFFFFBFu, 0xFFFFFFBFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_8_02404054(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_8_02404054_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_8_02404088_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_8_0240406C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240406C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240406C: 0xECA5002A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240406C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 5, 5, 0); }
    // 0x02404070: 0x1107197A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404070}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 8, 7, 5, 3); }
    // 0x02404074: 0xD1140790
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404074}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 8, 20, 1936); }
    // 0x02404078: 0x10A82420
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404078}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 5, 8, 4); }
    // 0x0240407C: 0xC0540258
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240407C}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 2, 20, 600); }
    // 0x02404080: 0xECA04028
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404080}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 5, 0, 8); }
    // 0x02404084: 0xC0D400B0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404084}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 6, 20, 176); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240406C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240406C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240406C);
        throw;
    }
    cpu.account(7);
    nwii_next = 0x02404088;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02404088 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404088, 3)) {
            NWII_MUSTTAIL return fv_live_8_02404088_p(NWII_PIN_PASS_LIVE(0xFFFFFFBFu, 0xFFFFFFBFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_8_0240406C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_8_0240406C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_8_02404088_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404088};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404088: 0x10C80058
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404088}; nwii::runtime::pin::leaff::ppc::nopc::ps_muls0(nwii_v, 6, 8, 1); }
    // 0x0240408C: 0xF0B40458
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1112);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 5, nwii_ea, 0x0240408C)) [[unlikely]] {
            cpu.pc = 0x0240408C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240408C);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 5, nwii_ea);
#endif
        }
    }
    // 0x02404090: 0x480FBF70
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404090}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404088);
        throw;
    } catch (...) {
        cpu.pc = 0x02404088;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404088);
        throw;
    }
    cpu.account(3);
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_live_8_02404088(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_8_02404088_p, cpu, memory);
}
// program 8 mut (lane 5 removed at fv_live_8_02404088)
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_8_02404014_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_8_02404000_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404000};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404000: 0x1104482A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404000}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 8, 4, 9); }
    // 0x02404004: 0xC1340338
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404004}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 9, 20, 824); }
    // 0x02404008: 0xE0340240
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(576);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 1, nwii_ea, 0x02404008)) [[unlikely]] {
            cpu.pc = 0x02404008;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02404008);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 1, nwii_ea);
#endif
        }
    }
    // 0x0240400C: 0x102101B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240400C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 1, 1, 6); }
    // 0x02404010: 0xFC404890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404010}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 2, 9); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404000);
        throw;
    } catch (...) {
        cpu.pc = 0x02404000;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404000);
        throw;
    }
    cpu.account(5);
    nwii_next = 0x02404014;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02404014 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404014, 5)) {
            NWII_MUSTTAIL return fv_mut_8_02404014_p(NWII_PIN_PASS_LIVE(0xFFFFFFFCu, 0xFFFFFFBEu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_mut_8_02404000(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_8_02404000_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_8_02404054_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_mut_8_02404028_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_8_02404014_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404014};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404014: 0x10082420
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404014}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 0, 8, 4); }
    // 0x02404018: 0xFC26002A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404018}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 1, 6, 0); }
    // 0x0240401C: 0xECC1197A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240401C}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 6, 1, 3, 5); }
    // 0x02404020: 0x70600020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404020}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 32); }
    // 0x02404024: 0x41820030
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404024}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02404054, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404014);
        throw;
    } catch (...) {
        cpu.pc = 0x02404014;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404014);
        throw;
    }
    cpu.account(5);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02404054 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404054, 6)) {
            NWII_MUSTTAIL return fv_mut_8_02404054_p(NWII_PIN_PASS_LIVE(0xFFFFFCFBu, 0xFFFFFDFFu));
        }
        if (nwii_next == 0x02404028 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404028, 5)) {
            NWII_MUSTTAIL return fv_mut_8_02404028_p(NWII_PIN_PASS_LIVE(0xFFFFFEF5u, 0xFFFFFF57u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_mut_8_02404014(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_8_02404014_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_8_0240403C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_8_02404028_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404028};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404028: 0x10601090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404028}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 3, 2); }
    // 0x0240402C: 0xFCA92A6E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240402C}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 5, 9, 9, 5); }
    // 0x02404030: 0xFC0601EE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404030}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 0, 6, 7, 0); }
    // 0x02404034: 0x10A01090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404034}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 5, 2); }
    // 0x02404038: 0xD1340548
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404038}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 9, 20, 1352); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404028);
        throw;
    } catch (...) {
        cpu.pc = 0x02404028;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404028);
        throw;
    }
    cpu.account(5);
    nwii_next = 0x0240403C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240403C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240403C, 6)) {
            NWII_MUSTTAIL return fv_mut_8_0240403C_p(NWII_PIN_PASS_LIVE(0xFFFFFE79u, 0xFFFFFF7Fu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_mut_8_02404028(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_8_02404028_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_8_0240406C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_mut_8_02404054_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_8_0240403C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240403C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240403C: 0xC83402B8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240403C}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 1, 20, 696); }
    // 0x02404040: 0xECE1302A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404040}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 7, 1, 6); }
    // 0x02404044: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02404048: 0xE0F40260
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(608);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 7, nwii_ea, 0x02404048)) [[unlikely]] {
            cpu.pc = 0x02404048;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02404048);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 7, nwii_ea);
#endif
        }
    }
    // 0x0240404C: 0x70600020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240404C}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 32); }
    // 0x02404050: 0x4182001C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404050}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240406C, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240403C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240403C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240403C);
        throw;
    }
    cpu.account(6);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240406C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240406C, 7)) {
            NWII_MUSTTAIL return fv_mut_8_0240406C_p(NWII_PIN_PASS_LIVE(0xFFFFFEBBu, 0xFFFFFE9Bu));
        }
        if (nwii_next == 0x02404054 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404054, 6)) {
            NWII_MUSTTAIL return fv_mut_8_02404054_p(NWII_PIN_PASS_LIVE(0xFFFFFCFBu, 0xFFFFFDFFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_mut_8_0240403C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_8_0240403C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_8_02404088_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_8_02404054_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404054};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404054: 0x11210158
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404054}; nwii::runtime::pin::leaff::ppc::nopc::ps_muls0(nwii_v, 9, 1, 5); }
    // 0x02404058: 0xFD001890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404058}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 8, 3); }
    // 0x0240405C: 0xFC402850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240405C}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 2, 5); }
    // 0x02404060: 0x10A501B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404060}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 5, 5, 6); }
    // 0x02404064: 0x112001B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404064}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 9, 0, 6); }
    // 0x02404068: 0x48000020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404068}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02404088, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404054);
        throw;
    } catch (...) {
        cpu.pc = 0x02404054;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404054);
        throw;
    }
    cpu.account(6);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02404088 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404088, 3)) {
            NWII_MUSTTAIL return fv_mut_8_02404088_p(NWII_PIN_PASS_LIVE(0xFFFFFF9Fu, 0xFFFFFFBFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_mut_8_02404054(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_8_02404054_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_8_02404088_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_8_0240406C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240406C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240406C: 0xECA5002A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240406C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 5, 5, 0); }
    // 0x02404070: 0x1107197A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404070}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 8, 7, 5, 3); }
    // 0x02404074: 0xD1140790
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404074}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 8, 20, 1936); }
    // 0x02404078: 0x10A82420
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404078}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 5, 8, 4); }
    // 0x0240407C: 0xC0540258
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240407C}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 2, 20, 600); }
    // 0x02404080: 0xECA04028
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404080}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 5, 0, 8); }
    // 0x02404084: 0xC0D400B0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404084}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 6, 20, 176); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240406C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240406C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240406C);
        throw;
    }
    cpu.account(7);
    nwii_next = 0x02404088;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02404088 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404088, 3)) {
            NWII_MUSTTAIL return fv_mut_8_02404088_p(NWII_PIN_PASS_LIVE(0xFFFFFF9Fu, 0xFFFFFFBFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_mut_8_0240406C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_8_0240406C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_mut_8_02404088_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404088};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404088: 0x10C80058
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404088}; nwii::runtime::pin::leaff::ppc::nopc::ps_muls0(nwii_v, 6, 8, 1); }
    // 0x0240408C: 0xF0B40458
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1112);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 5, nwii_ea, 0x0240408C)) [[unlikely]] {
            cpu.pc = 0x0240408C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240408C);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 5, nwii_ea);
#endif
        }
    }
    // 0x02404090: 0x480FBF70
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404090}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404088);
        throw;
    } catch (...) {
        cpu.pc = 0x02404088;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404088);
        throw;
    }
    cpu.account(3);
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_mut_8_02404088(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_8_02404088_p, cpu, memory);
}
// program 9 loc
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_9_0240480C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_9_02404800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404800: 0xFD04396E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404800}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 8, 4, 5, 7); }
    // 0x02404804: 0xEC652024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404804}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 3, 5, 4); }
    // 0x02404808: 0xECE5402A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404808}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 7, 5, 8); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404800);
        throw;
    } catch (...) {
        cpu.pc = 0x02404800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404800);
        throw;
    }
    cpu.account(3);
    nwii_next = 0x0240480C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240480C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240480C, 7)) {
            NWII_MUSTTAIL return fv_loc_9_0240480C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_loc_9_02404800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_9_02404800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_9_02404800_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_9_02404828_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_9_0240480C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240480C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240480C: 0xD0940780
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240480C}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 4, 20, 1920); }
    // 0x02404810: 0x10A90C20
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404810}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 5, 9, 1); }
    // 0x02404814: 0xFCC00050
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404814}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 6, 0); }
    // 0x02404818: 0xFCC511EE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404818}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 6, 5, 7, 2); }
    // 0x0240481C: 0x10E5193A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240481C}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 7, 5, 4, 3); }
    // 0x02404820: 0xEC260272
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404820}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 1, 6, 9); }
    // 0x02404824: 0x4200FFDC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404824}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02404800, 16, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240480C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240480C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240480C);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02404800 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404800, 3)) {
            NWII_MUSTTAIL return fv_loc_9_02404800_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x02404828 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404828, 4)) {
            NWII_MUSTTAIL return fv_loc_9_02404828_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_9_0240480C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_9_0240480C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_9_02404838_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_9_02404828_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404828};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404828: 0xF0F485B8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1464);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<true>(cpu, memory, 7, nwii_ea, 0x02404828)) [[unlikely]] {
            cpu.pc = 0x02404828;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02404828);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<true>(cpu, memory, 7, nwii_ea);
#endif
        }
    }
    // 0x0240482C: 0x10890172
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240482C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 4, 9, 5); }
    // 0x02404830: 0x10894154
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404830}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 4, 9, 5, 8); }
    // 0x02404834: 0xF07485B8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1464);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<true>(cpu, memory, 3, nwii_ea, 0x02404834)) [[unlikely]] {
            cpu.pc = 0x02404834;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02404834);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<true>(cpu, memory, 3, nwii_ea);
#endif
        }
    }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404828);
        throw;
    } catch (...) {
        cpu.pc = 0x02404828;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404828);
        throw;
    }
    cpu.account(4);
    nwii_next = 0x02404838;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02404838 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404838, 6)) {
            NWII_MUSTTAIL return fv_loc_9_02404838_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_loc_9_02404828(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_9_02404828_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_9_02404838_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404838};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404838: 0x10A2102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404838}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 5, 2, 2); }
    // 0x0240483C: 0xD8740430
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240483C}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 3, 20, 1072); }
    // 0x02404840: 0xFD021800
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404840}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 2, 2, 3); }
    // 0x02404844: 0xECA30272
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404844}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 5, 3, 9); }
    // 0x02404848: 0xFC404850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404848}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 2, 9); }
    // 0x0240484C: 0x480FB7B4
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240484C}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404838);
        throw;
    } catch (...) {
        cpu.pc = 0x02404838;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404838);
        throw;
    }
    cpu.account(6);
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_9_02404838(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_9_02404838_p, cpu, memory);
}
// program 9 live
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_9_0240480C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_9_02404800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404800: 0xFD04396E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404800}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 8, 4, 5, 7); }
    // 0x02404804: 0xEC652024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404804}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 3, 5, 4); }
    // 0x02404808: 0xECE5402A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404808}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 7, 5, 8); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404800);
        throw;
    } catch (...) {
        cpu.pc = 0x02404800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404800);
        throw;
    }
    cpu.account(3);
    nwii_next = 0x0240480C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240480C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240480C, 7)) {
            NWII_MUSTTAIL return fv_live_9_0240480C_p(NWII_PIN_PASS_LIVE(0xFFFFFF9Fu, 0xFFFFFF5Du));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_live_9_02404800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_9_02404800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_9_02404800_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_9_02404828_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_9_0240480C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240480C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240480C: 0xD0940780
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240480C}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 4, 20, 1920); }
    // 0x02404810: 0x10A90C20
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404810}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 5, 9, 1); }
    // 0x02404814: 0xFCC00050
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404814}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 6, 0); }
    // 0x02404818: 0xFCC511EE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404818}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 6, 5, 7, 2); }
    // 0x0240481C: 0x10E5193A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240481C}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 7, 5, 4, 3); }
    // 0x02404820: 0xEC260272
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404820}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 1, 6, 9); }
    // 0x02404824: 0x4200FFDC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404824}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02404800, 16, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240480C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240480C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240480C);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02404800 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404800, 3)) {
            NWII_MUSTTAIL return fv_live_9_02404800_p(NWII_PIN_PASS_LIVE(0xFFFFFEB7u, 0xFFFFFF55u));
        }
        if (nwii_next == 0x02404828 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404828, 4)) {
            NWII_MUSTTAIL return fv_live_9_02404828_p(NWII_PIN_PASS_LIVE(0xFFFFFFEFu, 0xFFFFFFEFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_9_0240480C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_9_0240480C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_9_02404838_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_9_02404828_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404828};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404828: 0xF0F485B8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1464);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<true>(cpu, memory, 7, nwii_ea, 0x02404828)) [[unlikely]] {
            cpu.pc = 0x02404828;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02404828);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<true>(cpu, memory, 7, nwii_ea);
#endif
        }
    }
    // 0x0240482C: 0x10890172
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240482C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 4, 9, 5); }
    // 0x02404830: 0x10894154
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404830}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 4, 9, 5, 8); }
    // 0x02404834: 0xF07485B8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1464);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<true>(cpu, memory, 3, nwii_ea, 0x02404834)) [[unlikely]] {
            cpu.pc = 0x02404834;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02404834);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<true>(cpu, memory, 3, nwii_ea);
#endif
        }
    }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404828);
        throw;
    } catch (...) {
        cpu.pc = 0x02404828;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404828);
        throw;
    }
    cpu.account(4);
    nwii_next = 0x02404838;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02404838 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404838, 6)) {
            NWII_MUSTTAIL return fv_live_9_02404838_p(NWII_PIN_PASS_LIVE(0xFFFFFFDFu, 0xFFFFFFDFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_live_9_02404828(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_9_02404828_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_9_02404838_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404838};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404838: 0x10A2102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404838}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 5, 2, 2); }
    // 0x0240483C: 0xD8740430
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240483C}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 3, 20, 1072); }
    // 0x02404840: 0xFD021800
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404840}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 2, 2, 3); }
    // 0x02404844: 0xECA30272
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404844}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 5, 3, 9); }
    // 0x02404848: 0xFC404850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404848}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 2, 9); }
    // 0x0240484C: 0x480FB7B4
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240484C}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404838);
        throw;
    } catch (...) {
        cpu.pc = 0x02404838;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404838);
        throw;
    }
    cpu.account(6);
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_9_02404838(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_9_02404838_p, cpu, memory);
}
// program 9 mut (lane 7 removed at fv_live_9_02404828)
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_9_0240480C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_9_02404800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404800: 0xFD04396E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404800}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 8, 4, 5, 7); }
    // 0x02404804: 0xEC652024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404804}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 3, 5, 4); }
    // 0x02404808: 0xECE5402A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404808}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 7, 5, 8); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404800);
        throw;
    } catch (...) {
        cpu.pc = 0x02404800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404800);
        throw;
    }
    cpu.account(3);
    nwii_next = 0x0240480C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240480C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240480C, 7)) {
            NWII_MUSTTAIL return fv_mut_9_0240480C_p(NWII_PIN_PASS_LIVE(0xFFFFFF9Fu, 0xFFFFFF5Du));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_mut_9_02404800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_9_02404800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_9_02404800_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_mut_9_02404828_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_9_0240480C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240480C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240480C: 0xD0940780
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240480C}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 4, 20, 1920); }
    // 0x02404810: 0x10A90C20
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404810}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 5, 9, 1); }
    // 0x02404814: 0xFCC00050
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404814}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 6, 0); }
    // 0x02404818: 0xFCC511EE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404818}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 6, 5, 7, 2); }
    // 0x0240481C: 0x10E5193A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240481C}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 7, 5, 4, 3); }
    // 0x02404820: 0xEC260272
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404820}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 1, 6, 9); }
    // 0x02404824: 0x4200FFDC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404824}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02404800, 16, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240480C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240480C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240480C);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02404800 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404800, 3)) {
            NWII_MUSTTAIL return fv_mut_9_02404800_p(NWII_PIN_PASS_LIVE(0xFFFFFEB7u, 0xFFFFFF55u));
        }
        if (nwii_next == 0x02404828 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404828, 4)) {
            NWII_MUSTTAIL return fv_mut_9_02404828_p(NWII_PIN_PASS_LIVE(0xFFFFFF6Fu, 0xFFFFFFEFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_mut_9_0240480C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_9_0240480C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_9_02404838_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_9_02404828_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404828};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404828: 0xF0F485B8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1464);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<true>(cpu, memory, 7, nwii_ea, 0x02404828)) [[unlikely]] {
            cpu.pc = 0x02404828;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02404828);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<true>(cpu, memory, 7, nwii_ea);
#endif
        }
    }
    // 0x0240482C: 0x10890172
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240482C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 4, 9, 5); }
    // 0x02404830: 0x10894154
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404830}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 4, 9, 5, 8); }
    // 0x02404834: 0xF07485B8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1464);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<true>(cpu, memory, 3, nwii_ea, 0x02404834)) [[unlikely]] {
            cpu.pc = 0x02404834;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02404834);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<true>(cpu, memory, 3, nwii_ea);
#endif
        }
    }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404828);
        throw;
    } catch (...) {
        cpu.pc = 0x02404828;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404828);
        throw;
    }
    cpu.account(4);
    nwii_next = 0x02404838;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02404838 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02404838, 6)) {
            NWII_MUSTTAIL return fv_mut_9_02404838_p(NWII_PIN_PASS_LIVE(0xFFFFFFDFu, 0xFFFFFFDFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_mut_9_02404828(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_9_02404828_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_mut_9_02404838_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02404838};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02404838: 0x10A2102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404838}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 5, 2, 2); }
    // 0x0240483C: 0xD8740430
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240483C}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 3, 20, 1072); }
    // 0x02404840: 0xFD021800
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404840}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 2, 2, 3); }
    // 0x02404844: 0xECA30272
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404844}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 5, 3, 9); }
    // 0x02404848: 0xFC404850
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02404848}; nwii::runtime::pin::leaff::ppc::nopc::fneg(nwii_v, 2, 9); }
    // 0x0240484C: 0x480FB7B4
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240484C}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02404838);
        throw;
    } catch (...) {
        cpu.pc = 0x02404838;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02404838);
        throw;
    }
    cpu.account(6);
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_mut_9_02404838(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_9_02404838_p, cpu, memory);
}
// program 10 loc
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_10_02405018_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_10_02405000_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405000};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405000: 0xEC424824
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405000}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 2, 2, 9); }
    // 0x02405004: 0x10E72460
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405004}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge01(nwii_v, 7, 7, 4); }
    // 0x02405008: 0xFC201018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405008}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 1, 2); }
    // 0x0240500C: 0xD85406D8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240500C}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 2, 20, 1752); }
    // 0x02405010: 0x1085013A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405010}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 4, 5, 4, 0); }
    // 0x02405014: 0xD8940500
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405014}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 4, 20, 1280); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405000);
        throw;
    } catch (...) {
        cpu.pc = 0x02405000;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405000);
        throw;
    }
    cpu.account(6);
    nwii_next = 0x02405018;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02405018 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02405018, 6)) {
            NWII_MUSTTAIL return fv_loc_10_02405018_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_10_02405000(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_10_02405000_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_10_02405030_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_10_02405018_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405018};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405018: 0x10060232
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405018}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 0, 6, 8); }
    // 0x0240501C: 0xC8B40020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240501C}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 5, 20, 32); }
    // 0x02405020: 0xC05402B8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405020}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 2, 20, 696); }
    // 0x02405024: 0xF0740540
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1344);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 3, nwii_ea, 0x02405024)) [[unlikely]] {
            cpu.pc = 0x02405024;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405024);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 3, nwii_ea);
#endif
        }
    }
    // 0x02405028: 0xE1148210
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(528);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<true>(cpu, memory, 8, nwii_ea, 0x02405028)) [[unlikely]] {
            cpu.pc = 0x02405028;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405028);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<true>(cpu, memory, 8, nwii_ea);
#endif
        }
    }
    // 0x0240502C: 0xC1340030
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240502C}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 9, 20, 48); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405018);
        throw;
    } catch (...) {
        cpu.pc = 0x02405018;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405018);
        throw;
    }
    cpu.account(6);
    nwii_next = 0x02405030;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02405030 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02405030, 7)) {
            NWII_MUSTTAIL return fv_loc_10_02405030_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_10_02405018(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_10_02405018_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_10_0240504C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_10_02405030_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405030};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405030: 0x112609FA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405030}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 9, 6, 7, 1); }
    // 0x02405034: 0x10E20058
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405034}; nwii::runtime::pin::leaff::ppc::nopc::ps_muls0(nwii_v, 7, 2, 1); }
    // 0x02405038: 0xFCE8316E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405038}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 7, 8, 5, 6); }
    // 0x0240503C: 0xED02417C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240503C}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 8, 2, 8, 5); }
    // 0x02405040: 0xC0540160
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405040}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 2, 20, 352); }
    // 0x02405044: 0xD8F40520
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405044}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 7, 20, 1312); }
    // 0x02405048: 0x11203890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405048}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 9, 7); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405030);
        throw;
    } catch (...) {
        cpu.pc = 0x02405030;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405030);
        throw;
    }
    cpu.account(7);
    nwii_next = 0x0240504C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240504C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240504C, 7)) {
            NWII_MUSTTAIL return fv_loc_10_0240504C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_10_02405030(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_10_02405030_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_10_02405068_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_10_0240504C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240504C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240504C: 0xE0B402B0
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(688);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 5, nwii_ea, 0x0240504C)) [[unlikely]] {
            cpu.pc = 0x0240504C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240504C);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 5, nwii_ea);
#endif
        }
    }
    // 0x02405050: 0x10831014
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405050}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 4, 3, 0, 2); }
    // 0x02405054: 0xF0748578
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1400);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<true>(cpu, memory, 3, nwii_ea, 0x02405054)) [[unlikely]] {
            cpu.pc = 0x02405054;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405054);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<true>(cpu, memory, 3, nwii_ea);
#endif
        }
    }
    // 0x02405058: 0xEC2410FC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405058}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 1, 4, 2, 3); }
    // 0x0240505C: 0xE0D402C8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(712);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 6, nwii_ea, 0x0240505C)) [[unlikely]] {
            cpu.pc = 0x0240505C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240505C);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 6, nwii_ea);
#endif
        }
    }
    // 0x02405060: 0xEC67402A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405060}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 3, 7, 8); }
    // 0x02405064: 0xD0B40630
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405064}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 5, 20, 1584); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240504C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240504C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240504C);
        throw;
    }
    cpu.account(7);
    nwii_next = 0x02405068;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02405068 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02405068, 5)) {
            NWII_MUSTTAIL return fv_loc_10_02405068_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_10_0240504C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_10_0240504C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_10_02405068_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405068};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405068: 0xFCC8192E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405068}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 6, 8, 4, 3); }
    // 0x0240506C: 0xE0940150
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(336);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 4, nwii_ea, 0x0240506C)) [[unlikely]] {
            cpu.pc = 0x0240506C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240506C);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 4, nwii_ea);
#endif
        }
    }
    // 0x02405070: 0x11041194
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405070}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 8, 4, 6, 2); }
    // 0x02405074: 0x102904A0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405074}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge10(nwii_v, 1, 9, 0); }
    // 0x02405078: 0x480FAF88
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405078}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405068);
        throw;
    } catch (...) {
        cpu.pc = 0x02405068;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405068);
        throw;
    }
    cpu.account(5);
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_loc_10_02405068(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_10_02405068_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_10_0240507C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240507C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240507C: 0x10C72094
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240507C}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 6, 7, 2, 4); }
    // 0x02405080: 0xF13486C0
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1728);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<true>(cpu, memory, 9, nwii_ea, 0x02405080)) [[unlikely]] {
            cpu.pc = 0x02405080;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405080);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<true>(cpu, memory, 9, nwii_ea);
#endif
        }
    }
    // 0x02405084: 0xFC4441AE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405084}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 2, 4, 6, 8); }
    // 0x02405088: 0x4E800020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405088}; nwii::runtime::pin::leaff::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240507C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240507C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240507C);
        throw;
    }
    cpu.account(4);
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_loc_10_0240507C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_10_0240507C_p, cpu, memory);
}
// program 10 live
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_10_02405018_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_10_02405000_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405000};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405000: 0xEC424824
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405000}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 2, 2, 9); }
    // 0x02405004: 0x10E72460
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405004}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge01(nwii_v, 7, 7, 4); }
    // 0x02405008: 0xFC201018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405008}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 1, 2); }
    // 0x0240500C: 0xD85406D8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240500C}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 2, 20, 1752); }
    // 0x02405010: 0x1085013A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405010}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 4, 5, 4, 0); }
    // 0x02405014: 0xD8940500
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405014}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 4, 20, 1280); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405000);
        throw;
    } catch (...) {
        cpu.pc = 0x02405000;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405000);
        throw;
    }
    cpu.account(6);
    nwii_next = 0x02405018;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02405018 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02405018, 6)) {
            NWII_MUSTTAIL return fv_live_10_02405018_p(NWII_PIN_PASS_LIVE(0xFFFFFDCAu, 0xFFFFFDCAu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_10_02405000(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_10_02405000_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_10_02405030_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_10_02405018_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405018};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405018: 0x10060232
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405018}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 0, 6, 8); }
    // 0x0240501C: 0xC8B40020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240501C}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 5, 20, 32); }
    // 0x02405020: 0xC05402B8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405020}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 2, 20, 696); }
    // 0x02405024: 0xF0740540
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1344);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 3, nwii_ea, 0x02405024)) [[unlikely]] {
            cpu.pc = 0x02405024;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405024);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 3, nwii_ea);
#endif
        }
    }
    // 0x02405028: 0xE1148210
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(528);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<true>(cpu, memory, 8, nwii_ea, 0x02405028)) [[unlikely]] {
            cpu.pc = 0x02405028;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405028);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<true>(cpu, memory, 8, nwii_ea);
#endif
        }
    }
    // 0x0240502C: 0xC1340030
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240502C}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 9, 20, 48); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405018);
        throw;
    } catch (...) {
        cpu.pc = 0x02405018;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405018);
        throw;
    }
    cpu.account(6);
    nwii_next = 0x02405030;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02405030 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02405030, 7)) {
            NWII_MUSTTAIL return fv_live_10_02405030_p(NWII_PIN_PASS_LIVE(0xFFFFFDEFu, 0xFFFFFCCFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_10_02405018(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_10_02405018_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_10_0240504C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_10_02405030_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405030};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405030: 0x112609FA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405030}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 9, 6, 7, 1); }
    // 0x02405034: 0x10E20058
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405034}; nwii::runtime::pin::leaff::ppc::nopc::ps_muls0(nwii_v, 7, 2, 1); }
    // 0x02405038: 0xFCE8316E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405038}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 7, 8, 5, 6); }
    // 0x0240503C: 0xED02417C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240503C}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 8, 2, 8, 5); }
    // 0x02405040: 0xC0540160
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405040}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 2, 20, 352); }
    // 0x02405044: 0xD8F40520
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405044}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 7, 20, 1312); }
    // 0x02405048: 0x11203890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405048}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 9, 7); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405030);
        throw;
    } catch (...) {
        cpu.pc = 0x02405030;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405030);
        throw;
    }
    cpu.account(7);
    nwii_next = 0x0240504C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240504C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240504C, 7)) {
            NWII_MUSTTAIL return fv_live_10_0240504C_p(NWII_PIN_PASS_LIVE(0xFFFFFF8Du, 0xFFFFFE8Du));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_10_02405030(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_10_02405030_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_10_02405068_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_10_0240504C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240504C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240504C: 0xE0B402B0
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(688);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 5, nwii_ea, 0x0240504C)) [[unlikely]] {
            cpu.pc = 0x0240504C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240504C);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 5, nwii_ea);
#endif
        }
    }
    // 0x02405050: 0x10831014
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405050}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 4, 3, 0, 2); }
    // 0x02405054: 0xF0748578
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1400);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<true>(cpu, memory, 3, nwii_ea, 0x02405054)) [[unlikely]] {
            cpu.pc = 0x02405054;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405054);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<true>(cpu, memory, 3, nwii_ea);
#endif
        }
    }
    // 0x02405058: 0xEC2410FC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405058}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 1, 4, 2, 3); }
    // 0x0240505C: 0xE0D402C8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(712);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 6, nwii_ea, 0x0240505C)) [[unlikely]] {
            cpu.pc = 0x0240505C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240505C);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 6, nwii_ea);
#endif
        }
    }
    // 0x02405060: 0xEC67402A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405060}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 3, 7, 8); }
    // 0x02405064: 0xD0B40630
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405064}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 5, 20, 1584); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240504C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240504C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240504C);
        throw;
    }
    cpu.account(7);
    nwii_next = 0x02405068;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02405068 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02405068, 5)) {
            NWII_MUSTTAIL return fv_live_10_02405068_p(NWII_PIN_PASS_LIVE(0xFFFFFFBDu, 0xFFFFFEEDu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_10_0240504C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_10_0240504C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_10_02405068_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405068};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405068: 0xFCC8192E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405068}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 6, 8, 4, 3); }
    // 0x0240506C: 0xE0940150
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(336);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 4, nwii_ea, 0x0240506C)) [[unlikely]] {
            cpu.pc = 0x0240506C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240506C);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 4, nwii_ea);
#endif
        }
    }
    // 0x02405070: 0x11041194
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405070}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 8, 4, 6, 2); }
    // 0x02405074: 0x102904A0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405074}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge10(nwii_v, 1, 9, 0); }
    // 0x02405078: 0x480FAF88
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405078}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405068);
        throw;
    } catch (...) {
        cpu.pc = 0x02405068;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405068);
        throw;
    }
    cpu.account(5);
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_live_10_02405068(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_10_02405068_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_10_0240507C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240507C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240507C: 0x10C72094
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240507C}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 6, 7, 2, 4); }
    // 0x02405080: 0xF13486C0
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1728);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<true>(cpu, memory, 9, nwii_ea, 0x02405080)) [[unlikely]] {
            cpu.pc = 0x02405080;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405080);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<true>(cpu, memory, 9, nwii_ea);
#endif
        }
    }
    // 0x02405084: 0xFC4441AE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405084}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 2, 4, 6, 8); }
    // 0x02405088: 0x4E800020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405088}; nwii::runtime::pin::leaff::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240507C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240507C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240507C);
        throw;
    }
    cpu.account(4);
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_live_10_0240507C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_10_0240507C_p, cpu, memory);
}
// program 11 loc
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_11_0240581C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_11_02405800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405800: 0xEC89123C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405800}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 4, 9, 2, 8); }
    // 0x02405804: 0xFCE03018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405804}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 7, 6); }
    // 0x02405808: 0xE0D401D8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(472);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 6, nwii_ea, 0x02405808)) [[unlikely]] {
            cpu.pc = 0x02405808;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405808);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 6, nwii_ea);
#endif
        }
    }
    // 0x0240580C: 0x10092254
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240580C}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 0, 9, 9, 4); }
    // 0x02405810: 0xE0548388
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(904);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<true>(cpu, memory, 2, nwii_ea, 0x02405810)) [[unlikely]] {
            cpu.pc = 0x02405810;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405810);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<true>(cpu, memory, 2, nwii_ea);
#endif
        }
    }
    // 0x02405814: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02405818: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405800);
        throw;
    } catch (...) {
        cpu.pc = 0x02405800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405800);
        throw;
    }
    cpu.account(7);
    nwii_next = 0x0240581C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240581C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240581C, 8)) {
            NWII_MUSTTAIL return fv_loc_11_0240581C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_11_02405800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_11_02405800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_11_02405850_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_11_0240583C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_11_0240581C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240581C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240581C: 0xD0740778
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240581C}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 3, 20, 1912); }
    // 0x02405820: 0xE05401B8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(440);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 2, nwii_ea, 0x02405820)) [[unlikely]] {
            cpu.pc = 0x02405820;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405820);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 2, nwii_ea);
#endif
        }
    }
    // 0x02405824: 0xFCC601F2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405824}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 6, 6, 7); }
    // 0x02405828: 0xD0540698
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405828}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 2, 20, 1688); }
    // 0x0240582C: 0xFC004890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240582C}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 0, 9); }
    // 0x02405830: 0xEC66202A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405830}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 3, 6, 4); }
    // 0x02405834: 0x70600200
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405834}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 512); }
    // 0x02405838: 0x41820018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405838}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02405850, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240581C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240581C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240581C);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02405850 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02405850, 8)) {
            NWII_MUSTTAIL return fv_loc_11_02405850_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x0240583C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240583C, 5)) {
            NWII_MUSTTAIL return fv_loc_11_0240583C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_loc_11_0240581C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_11_0240581C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_11_0240587C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_11_0240583C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240583C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240583C: 0xED071024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240583C}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 8, 7, 2); }
    // 0x02405840: 0xEC63482A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405840}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 3, 3, 9); }
    // 0x02405844: 0x1063482A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405844}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 3, 3, 9); }
    // 0x02405848: 0xFCC01818
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405848}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 6, 3); }
    // 0x0240584C: 0x48000030
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240584C}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x0240587C, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240583C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240583C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240583C);
        throw;
    }
    cpu.account(5);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240587C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240587C, 6)) {
            NWII_MUSTTAIL return fv_loc_11_0240587C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_loc_11_0240583C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_11_0240583C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_11_0240587C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_11_02405870_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_11_02405850_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405850};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405850: 0xEC26483A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405850}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 1, 6, 9, 0); }
    // 0x02405854: 0xC05400B8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405854}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 2, 20, 184); }
    // 0x02405858: 0xEC070172
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405858}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 0, 7, 5); }
    // 0x0240585C: 0xE0540008
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(8);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 2, nwii_ea, 0x0240585C)) [[unlikely]] {
            cpu.pc = 0x0240585C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240585C);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 2, nwii_ea);
#endif
        }
    }
    // 0x02405860: 0xFC86382A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405860}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 4, 6, 7); }
    // 0x02405864: 0xF1340438
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1080);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 9, nwii_ea, 0x02405864)) [[unlikely]] {
            cpu.pc = 0x02405864;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405864);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 9, nwii_ea);
#endif
        }
    }
    // 0x02405868: 0x70604000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405868}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 16384); }
    // 0x0240586C: 0x41820010
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240586C}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240587C, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405850);
        throw;
    } catch (...) {
        cpu.pc = 0x02405850;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405850);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240587C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240587C, 6)) {
            NWII_MUSTTAIL return fv_loc_11_0240587C_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x02405870 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02405870, 3)) {
            NWII_MUSTTAIL return fv_loc_11_02405870_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_loc_11_02405850(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_11_02405850_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_11_0240581C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_11_0240587C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_11_02405870_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405870};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405870: 0xEC620028
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405870}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 3, 2, 0); }
    // 0x02405874: 0xFC0238EE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405874}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 0, 2, 3, 7); }
    // 0x02405878: 0x4200FFA4
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405878}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240581C, 16, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405870);
        throw;
    } catch (...) {
        cpu.pc = 0x02405870;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405870);
        throw;
    }
    cpu.account(3);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240581C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240581C, 8)) {
            NWII_MUSTTAIL return fv_loc_11_0240581C_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x0240587C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240587C, 6)) {
            NWII_MUSTTAIL return fv_loc_11_0240587C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_loc_11_02405870(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_11_02405870_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_11_0240587C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240587C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240587C: 0xC1340000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240587C}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 9, 20, 0); }
    // 0x02405880: 0xECC1203A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405880}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 6, 1, 4, 0); }
    // 0x02405884: 0xECA04024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405884}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 5, 0, 8); }
    // 0x02405888: 0xE01401C0
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(448);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 0, nwii_ea, 0x02405888)) [[unlikely]] {
            cpu.pc = 0x02405888;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405888);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 0, nwii_ea);
#endif
        }
    }
    // 0x0240588C: 0x10401090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240588C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 2, 2); }
    // 0x02405890: 0x480FA770
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405890}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240587C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240587C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240587C);
        throw;
    }
    cpu.account(6);
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_11_0240587C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_11_0240587C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_11_02405894_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405894};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405894: 0xC0D403D8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405894}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 6, 20, 984); }
    // 0x02405898: 0xD9140430
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405898}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 8, 20, 1072); }
    // 0x0240589C: 0xFCA50232
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240589C}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 5, 5, 8); }
    // 0x024058A0: 0xFF884800
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024058A0}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 7, 8, 9); }
    // 0x024058A4: 0xECE9103C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024058A4}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 7, 9, 2, 0); }
    // 0x024058A8: 0x4E800020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024058A8}; nwii::runtime::pin::leaff::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405894);
        throw;
    } catch (...) {
        cpu.pc = 0x02405894;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405894);
        throw;
    }
    cpu.account(6);
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_11_02405894(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_11_02405894_p, cpu, memory);
}
// program 11 live
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_11_0240581C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_11_02405800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405800: 0xEC89123C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405800}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 4, 9, 2, 8); }
    // 0x02405804: 0xFCE03018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405804}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 7, 6); }
    // 0x02405808: 0xE0D401D8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(472);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 6, nwii_ea, 0x02405808)) [[unlikely]] {
            cpu.pc = 0x02405808;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405808);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 6, nwii_ea);
#endif
        }
    }
    // 0x0240580C: 0x10092254
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240580C}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 0, 9, 9, 4); }
    // 0x02405810: 0xE0548388
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(904);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<true>(cpu, memory, 2, nwii_ea, 0x02405810)) [[unlikely]] {
            cpu.pc = 0x02405810;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405810);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<true>(cpu, memory, 2, nwii_ea);
#endif
        }
    }
    // 0x02405814: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02405818: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405800);
        throw;
    } catch (...) {
        cpu.pc = 0x02405800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405800);
        throw;
    }
    cpu.account(7);
    nwii_next = 0x0240581C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240581C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240581C, 8)) {
            NWII_MUSTTAIL return fv_live_11_0240581C_p(NWII_PIN_PASS_LIVE(0xFFFFFFFAu, 0xFFFFFF92u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_11_02405800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_11_02405800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_11_02405850_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_11_0240583C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_11_0240581C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240581C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240581C: 0xD0740778
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240581C}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 3, 20, 1912); }
    // 0x02405820: 0xE05401B8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(440);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 2, nwii_ea, 0x02405820)) [[unlikely]] {
            cpu.pc = 0x02405820;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405820);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 2, nwii_ea);
#endif
        }
    }
    // 0x02405824: 0xFCC601F2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405824}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 6, 6, 7); }
    // 0x02405828: 0xD0540698
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405828}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 2, 20, 1688); }
    // 0x0240582C: 0xFC004890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240582C}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 0, 9); }
    // 0x02405830: 0xEC66202A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405830}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 3, 6, 4); }
    // 0x02405834: 0x70600200
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405834}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 512); }
    // 0x02405838: 0x41820018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405838}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02405850, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240581C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240581C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240581C);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02405850 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02405850, 8)) {
            NWII_MUSTTAIL return fv_live_11_02405850_p(NWII_PIN_PASS_LIVE(0xFFFFFFE9u, 0xFFFFFF98u));
        }
        if (nwii_next == 0x0240583C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240583C, 5)) {
            NWII_MUSTTAIL return fv_live_11_0240583C_p(NWII_PIN_PASS_LIVE(0xFFFFFE9Fu, 0xFFFFFE96u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_live_11_0240581C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_11_0240581C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_11_0240587C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_11_0240583C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240583C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240583C: 0xED071024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240583C}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 8, 7, 2); }
    // 0x02405840: 0xEC63482A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405840}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 3, 3, 9); }
    // 0x02405844: 0x1063482A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405844}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 3, 3, 9); }
    // 0x02405848: 0xFCC01818
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405848}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 6, 3); }
    // 0x0240584C: 0x48000030
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240584C}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x0240587C, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240583C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240583C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240583C);
        throw;
    }
    cpu.account(5);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240587C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240587C, 6)) {
            NWII_MUSTTAIL return fv_live_11_0240587C_p(NWII_PIN_PASS_LIVE(0xFFFFFD9Fu, 0xFFFFFD9Eu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_live_11_0240583C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_11_0240583C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_11_0240587C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_11_02405870_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_11_02405850_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405850};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405850: 0xEC26483A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405850}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 1, 6, 9, 0); }
    // 0x02405854: 0xC05400B8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405854}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 2, 20, 184); }
    // 0x02405858: 0xEC070172
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405858}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 0, 7, 5); }
    // 0x0240585C: 0xE0540008
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(8);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 2, nwii_ea, 0x0240585C)) [[unlikely]] {
            cpu.pc = 0x0240585C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240585C);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 2, nwii_ea);
#endif
        }
    }
    // 0x02405860: 0xFC86382A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405860}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 4, 6, 7); }
    // 0x02405864: 0xF1340438
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1080);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 9, nwii_ea, 0x02405864)) [[unlikely]] {
            cpu.pc = 0x02405864;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405864);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 9, nwii_ea);
#endif
        }
    }
    // 0x02405868: 0x70604000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405868}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 16384); }
    // 0x0240586C: 0x41820010
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240586C}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240587C, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405850);
        throw;
    } catch (...) {
        cpu.pc = 0x02405850;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405850);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240587C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240587C, 6)) {
            NWII_MUSTTAIL return fv_live_11_0240587C_p(NWII_PIN_PASS_LIVE(0xFFFFFD9Fu, 0xFFFFFD9Eu));
        }
        if (nwii_next == 0x02405870 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02405870, 3)) {
            NWII_MUSTTAIL return fv_live_11_02405870_p(NWII_PIN_PASS_LIVE(0xFFFFFFF7u, 0xFFFFFF96u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_live_11_02405850(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_11_02405850_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_11_0240581C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_11_0240587C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_11_02405870_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405870};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405870: 0xEC620028
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405870}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 3, 2, 0); }
    // 0x02405874: 0xFC0238EE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405874}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 0, 2, 3, 7); }
    // 0x02405878: 0x4200FFA4
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405878}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240581C, 16, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405870);
        throw;
    } catch (...) {
        cpu.pc = 0x02405870;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405870);
        throw;
    }
    cpu.account(3);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240581C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240581C, 8)) {
            NWII_MUSTTAIL return fv_live_11_0240581C_p(NWII_PIN_PASS_LIVE(0xFFFFFFFAu, 0xFFFFFF92u));
        }
        if (nwii_next == 0x0240587C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240587C, 6)) {
            NWII_MUSTTAIL return fv_live_11_0240587C_p(NWII_PIN_PASS_LIVE(0xFFFFFD9Fu, 0xFFFFFD9Eu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_live_11_02405870(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_11_02405870_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_11_0240587C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240587C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240587C: 0xC1340000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240587C}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 9, 20, 0); }
    // 0x02405880: 0xECC1203A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405880}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 6, 1, 4, 0); }
    // 0x02405884: 0xECA04024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405884}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 5, 0, 8); }
    // 0x02405888: 0xE01401C0
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(448);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 0, nwii_ea, 0x02405888)) [[unlikely]] {
            cpu.pc = 0x02405888;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405888);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 0, nwii_ea);
#endif
        }
    }
    // 0x0240588C: 0x10401090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240588C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 2, 2); }
    // 0x02405890: 0x480FA770
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405890}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240587C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240587C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240587C);
        throw;
    }
    cpu.account(6);
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_11_0240587C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_11_0240587C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_11_02405894_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405894};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405894: 0xC0D403D8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405894}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 6, 20, 984); }
    // 0x02405898: 0xD9140430
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405898}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 8, 20, 1072); }
    // 0x0240589C: 0xFCA50232
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240589C}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 5, 5, 8); }
    // 0x024058A0: 0xFF884800
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024058A0}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 7, 8, 9); }
    // 0x024058A4: 0xECE9103C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024058A4}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 7, 9, 2, 0); }
    // 0x024058A8: 0x4E800020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024058A8}; nwii::runtime::pin::leaff::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405894);
        throw;
    } catch (...) {
        cpu.pc = 0x02405894;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405894);
        throw;
    }
    cpu.account(6);
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_11_02405894(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_11_02405894_p, cpu, memory);
}
// program 11 mut (lane 3 removed at fv_live_11_0240581C)
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_11_0240581C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_11_02405800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405800: 0xEC89123C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405800}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 4, 9, 2, 8); }
    // 0x02405804: 0xFCE03018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405804}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 7, 6); }
    // 0x02405808: 0xE0D401D8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(472);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 6, nwii_ea, 0x02405808)) [[unlikely]] {
            cpu.pc = 0x02405808;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405808);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 6, nwii_ea);
#endif
        }
    }
    // 0x0240580C: 0x10092254
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240580C}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 0, 9, 9, 4); }
    // 0x02405810: 0xE0548388
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(904);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<true>(cpu, memory, 2, nwii_ea, 0x02405810)) [[unlikely]] {
            cpu.pc = 0x02405810;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405810);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<true>(cpu, memory, 2, nwii_ea);
#endif
        }
    }
    // 0x02405814: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02405818: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405800);
        throw;
    } catch (...) {
        cpu.pc = 0x02405800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405800);
        throw;
    }
    cpu.account(7);
    nwii_next = 0x0240581C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240581C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240581C, 8)) {
            NWII_MUSTTAIL return fv_mut_11_0240581C_p(NWII_PIN_PASS_LIVE(0xFFFFFFF2u, 0xFFFFFF92u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_mut_11_02405800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_11_02405800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_11_02405850_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_mut_11_0240583C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_11_0240581C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240581C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240581C: 0xD0740778
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240581C}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 3, 20, 1912); }
    // 0x02405820: 0xE05401B8
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(440);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 2, nwii_ea, 0x02405820)) [[unlikely]] {
            cpu.pc = 0x02405820;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405820);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 2, nwii_ea);
#endif
        }
    }
    // 0x02405824: 0xFCC601F2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405824}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 6, 6, 7); }
    // 0x02405828: 0xD0540698
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405828}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 2, 20, 1688); }
    // 0x0240582C: 0xFC004890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240582C}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 0, 9); }
    // 0x02405830: 0xEC66202A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405830}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 3, 6, 4); }
    // 0x02405834: 0x70600200
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405834}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 512); }
    // 0x02405838: 0x41820018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405838}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02405850, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240581C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240581C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240581C);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02405850 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02405850, 8)) {
            NWII_MUSTTAIL return fv_mut_11_02405850_p(NWII_PIN_PASS_LIVE(0xFFFFFFE9u, 0xFFFFFF98u));
        }
        if (nwii_next == 0x0240583C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240583C, 5)) {
            NWII_MUSTTAIL return fv_mut_11_0240583C_p(NWII_PIN_PASS_LIVE(0xFFFFFE9Fu, 0xFFFFFE96u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_mut_11_0240581C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_11_0240581C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_11_0240587C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_11_0240583C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240583C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240583C: 0xED071024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240583C}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 8, 7, 2); }
    // 0x02405840: 0xEC63482A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405840}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 3, 3, 9); }
    // 0x02405844: 0x1063482A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405844}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 3, 3, 9); }
    // 0x02405848: 0xFCC01818
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405848}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 6, 3); }
    // 0x0240584C: 0x48000030
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240584C}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x0240587C, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240583C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240583C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240583C);
        throw;
    }
    cpu.account(5);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240587C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240587C, 6)) {
            NWII_MUSTTAIL return fv_mut_11_0240587C_p(NWII_PIN_PASS_LIVE(0xFFFFFD9Fu, 0xFFFFFD9Eu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_mut_11_0240583C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_11_0240583C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_11_0240587C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_mut_11_02405870_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_11_02405850_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405850};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405850: 0xEC26483A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405850}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 1, 6, 9, 0); }
    // 0x02405854: 0xC05400B8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405854}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 2, 20, 184); }
    // 0x02405858: 0xEC070172
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405858}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 0, 7, 5); }
    // 0x0240585C: 0xE0540008
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(8);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 2, nwii_ea, 0x0240585C)) [[unlikely]] {
            cpu.pc = 0x0240585C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240585C);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 2, nwii_ea);
#endif
        }
    }
    // 0x02405860: 0xFC86382A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405860}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 4, 6, 7); }
    // 0x02405864: 0xF1340438
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1080);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 9, nwii_ea, 0x02405864)) [[unlikely]] {
            cpu.pc = 0x02405864;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405864);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 9, nwii_ea);
#endif
        }
    }
    // 0x02405868: 0x70604000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405868}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 16384); }
    // 0x0240586C: 0x41820010
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240586C}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240587C, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405850);
        throw;
    } catch (...) {
        cpu.pc = 0x02405850;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405850);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240587C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240587C, 6)) {
            NWII_MUSTTAIL return fv_mut_11_0240587C_p(NWII_PIN_PASS_LIVE(0xFFFFFD9Fu, 0xFFFFFD9Eu));
        }
        if (nwii_next == 0x02405870 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02405870, 3)) {
            NWII_MUSTTAIL return fv_mut_11_02405870_p(NWII_PIN_PASS_LIVE(0xFFFFFFF7u, 0xFFFFFF96u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_mut_11_02405850(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_11_02405850_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_11_0240581C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_mut_11_0240587C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_11_02405870_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405870};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405870: 0xEC620028
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405870}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 3, 2, 0); }
    // 0x02405874: 0xFC0238EE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405874}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 0, 2, 3, 7); }
    // 0x02405878: 0x4200FFA4
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405878}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240581C, 16, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405870);
        throw;
    } catch (...) {
        cpu.pc = 0x02405870;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405870);
        throw;
    }
    cpu.account(3);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240581C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240581C, 8)) {
            NWII_MUSTTAIL return fv_mut_11_0240581C_p(NWII_PIN_PASS_LIVE(0xFFFFFFF2u, 0xFFFFFF92u));
        }
        if (nwii_next == 0x0240587C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240587C, 6)) {
            NWII_MUSTTAIL return fv_mut_11_0240587C_p(NWII_PIN_PASS_LIVE(0xFFFFFD9Fu, 0xFFFFFD9Eu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_mut_11_02405870(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_11_02405870_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_mut_11_0240587C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240587C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240587C: 0xC1340000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240587C}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 9, 20, 0); }
    // 0x02405880: 0xECC1203A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405880}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 6, 1, 4, 0); }
    // 0x02405884: 0xECA04024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405884}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 5, 0, 8); }
    // 0x02405888: 0xE01401C0
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(448);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 0, nwii_ea, 0x02405888)) [[unlikely]] {
            cpu.pc = 0x02405888;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02405888);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 0, nwii_ea);
#endif
        }
    }
    // 0x0240588C: 0x10401090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240588C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 2, 2); }
    // 0x02405890: 0x480FA770
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405890}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240587C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240587C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240587C);
        throw;
    }
    cpu.account(6);
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_mut_11_0240587C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_11_0240587C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_mut_11_02405894_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02405894};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02405894: 0xC0D403D8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405894}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 6, 20, 984); }
    // 0x02405898: 0xD9140430
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02405898}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 8, 20, 1072); }
    // 0x0240589C: 0xFCA50232
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240589C}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 5, 5, 8); }
    // 0x024058A0: 0xFF884800
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024058A0}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 7, 8, 9); }
    // 0x024058A4: 0xECE9103C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024058A4}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 7, 9, 2, 0); }
    // 0x024058A8: 0x4E800020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x024058A8}; nwii::runtime::pin::leaff::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02405894);
        throw;
    } catch (...) {
        cpu.pc = 0x02405894;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02405894);
        throw;
    }
    cpu.account(6);
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_mut_11_02405894(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_11_02405894_p, cpu, memory);
}
// program 12 loc
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_12_02406034_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_12_02406014_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_12_02406000_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02406000};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02406000: 0xFCC7282A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406000}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 6, 7, 5); }
    // 0x02406004: 0xFCE410AE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406004}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 7, 4, 2, 2); }
    // 0x02406008: 0xD83405D0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406008}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 1, 20, 1488); }
    // 0x0240600C: 0x70604000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240600C}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 16384); }
    // 0x02406010: 0x41820024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406010}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02406034, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02406000);
        throw;
    } catch (...) {
        cpu.pc = 0x02406000;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02406000);
        throw;
    }
    cpu.account(5);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02406034 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406034, 6)) {
            NWII_MUSTTAIL return fv_loc_12_02406034_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x02406014 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406014, 8)) {
            NWII_MUSTTAIL return fv_loc_12_02406014_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_loc_12_02406000(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_12_02406000_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_12_02406014_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_12_02406034_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_12_02406014_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02406014};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02406014: 0xC09403E0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406014}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 4, 20, 992); }
    // 0x02406018: 0xE1140228
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(552);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 8, nwii_ea, 0x02406018)) [[unlikely]] {
            cpu.pc = 0x02406018;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02406018);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 8, nwii_ea);
#endif
        }
    }
    // 0x0240601C: 0x10483C60
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240601C}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge01(nwii_v, 2, 8, 7); }
    // 0x02406020: 0xE0740370
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(880);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 3, nwii_ea, 0x02406020)) [[unlikely]] {
            cpu.pc = 0x02406020;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02406020);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 3, nwii_ea);
#endif
        }
    }
    // 0x02406024: 0xEC601028
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406024}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 3, 0, 2); }
    // 0x02406028: 0xC0D402A0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406028}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 6, 20, 672); }
    // 0x0240602C: 0xE0D401A0
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(416);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 6, nwii_ea, 0x0240602C)) [[unlikely]] {
            cpu.pc = 0x0240602C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240602C);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 6, nwii_ea);
#endif
        }
    }
    // 0x02406030: 0x4200FFE4
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406030}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02406014, 16, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02406014);
        throw;
    } catch (...) {
        cpu.pc = 0x02406014;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02406014);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02406014 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406014, 8)) {
            NWII_MUSTTAIL return fv_loc_12_02406014_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x02406034 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406034, 6)) {
            NWII_MUSTTAIL return fv_loc_12_02406034_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_loc_12_02406014(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_12_02406014_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_12_0240604C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_12_02406034_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02406034};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02406034: 0xEC8600B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406034}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 4, 6, 2); }
    // 0x02406038: 0x10802090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406038}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 4, 4); }
    // 0x0240603C: 0x10202890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240603C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 1, 5); }
    // 0x02406040: 0xECE91024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406040}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 7, 9, 2); }
    // 0x02406044: 0x10A03090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406044}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 5, 6); }
    // 0x02406048: 0xFC2701F2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406048}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 1, 7, 7); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02406034);
        throw;
    } catch (...) {
        cpu.pc = 0x02406034;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02406034);
        throw;
    }
    cpu.account(6);
    nwii_next = 0x0240604C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240604C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240604C, 3)) {
            NWII_MUSTTAIL return fv_loc_12_0240604C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_12_02406034(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_12_02406034_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_12_0240604C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240604C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240604C: 0x10C600F2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240604C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 6, 6, 3); }
    // 0x02406050: 0xFCE1416E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406050}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 7, 1, 5, 8); }
    // 0x02406054: 0x480F9FAC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406054}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240604C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240604C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240604C);
        throw;
    }
    cpu.account(3);
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_loc_12_0240604C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_12_0240604C_p, cpu, memory);
}
// program 12 live
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_12_02406034_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_12_02406014_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_12_02406000_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02406000};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02406000: 0xFCC7282A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406000}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 6, 7, 5); }
    // 0x02406004: 0xFCE410AE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406004}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 7, 4, 2, 2); }
    // 0x02406008: 0xD83405D0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406008}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 1, 20, 1488); }
    // 0x0240600C: 0x70604000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240600C}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 16384); }
    // 0x02406010: 0x41820024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406010}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02406034, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02406000);
        throw;
    } catch (...) {
        cpu.pc = 0x02406000;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02406000);
        throw;
    }
    cpu.account(5);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02406034 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406034, 6)) {
            NWII_MUSTTAIL return fv_live_12_02406034_p(NWII_PIN_PASS_LIVE(0xFFFFFF6Du, 0xFFFFFF6Du));
        }
        if (nwii_next == 0x02406014 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406014, 8)) {
            NWII_MUSTTAIL return fv_live_12_02406014_p(NWII_PIN_PASS_LIVE(0xFFFFFE21u, 0xFFFFFEA1u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_live_12_02406000(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_12_02406000_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_12_02406014_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_12_02406034_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_12_02406014_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02406014};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02406014: 0xC09403E0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406014}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 4, 20, 992); }
    // 0x02406018: 0xE1140228
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(552);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 8, nwii_ea, 0x02406018)) [[unlikely]] {
            cpu.pc = 0x02406018;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02406018);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 8, nwii_ea);
#endif
        }
    }
    // 0x0240601C: 0x10483C60
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240601C}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge01(nwii_v, 2, 8, 7); }
    // 0x02406020: 0xE0740370
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(880);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 3, nwii_ea, 0x02406020)) [[unlikely]] {
            cpu.pc = 0x02406020;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02406020);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 3, nwii_ea);
#endif
        }
    }
    // 0x02406024: 0xEC601028
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406024}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 3, 0, 2); }
    // 0x02406028: 0xC0D402A0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406028}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 6, 20, 672); }
    // 0x0240602C: 0xE0D401A0
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(416);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 6, nwii_ea, 0x0240602C)) [[unlikely]] {
            cpu.pc = 0x0240602C;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x0240602C);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 6, nwii_ea);
#endif
        }
    }
    // 0x02406030: 0x4200FFE4
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406030}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02406014, 16, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02406014);
        throw;
    } catch (...) {
        cpu.pc = 0x02406014;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02406014);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02406014 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406014, 8)) {
            NWII_MUSTTAIL return fv_live_12_02406014_p(NWII_PIN_PASS_LIVE(0xFFFFFE21u, 0xFFFFFEA1u));
        }
        if (nwii_next == 0x02406034 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406034, 6)) {
            NWII_MUSTTAIL return fv_live_12_02406034_p(NWII_PIN_PASS_LIVE(0xFFFFFF6Du, 0xFFFFFF6Du));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_live_12_02406014(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_12_02406014_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_12_0240604C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_12_02406034_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02406034};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02406034: 0xEC8600B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406034}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 4, 6, 2); }
    // 0x02406038: 0x10802090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406038}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 4, 4); }
    // 0x0240603C: 0x10202890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240603C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 1, 5); }
    // 0x02406040: 0xECE91024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406040}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 7, 9, 2); }
    // 0x02406044: 0x10A03090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406044}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 5, 6); }
    // 0x02406048: 0xFC2701F2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406048}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 1, 7, 7); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02406034);
        throw;
    } catch (...) {
        cpu.pc = 0x02406034;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02406034);
        throw;
    }
    cpu.account(6);
    nwii_next = 0x0240604C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240604C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240604C, 3)) {
            NWII_MUSTTAIL return fv_live_12_0240604C_p(NWII_PIN_PASS_LIVE(0xFFFFFF7Fu, 0xFFFFFFFFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_12_02406034(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_12_02406034_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_12_0240604C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240604C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240604C: 0x10C600F2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240604C}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 6, 6, 3); }
    // 0x02406050: 0xFCE1416E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406050}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 7, 1, 5, 8); }
    // 0x02406054: 0x480F9FAC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406054}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240604C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240604C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240604C);
        throw;
    }
    cpu.account(3);
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_live_12_0240604C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_12_0240604C_p, cpu, memory);
}
// program 13 loc
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_13_02406888_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_13_0240681C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_13_02406800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02406800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02406800: 0x100424E0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406800}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge11(nwii_v, 0, 4, 4); }
    // 0x02406804: 0xE0F48210
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(528);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<true>(cpu, memory, 7, nwii_ea, 0x02406804)) [[unlikely]] {
            cpu.pc = 0x02406804;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02406804);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<true>(cpu, memory, 7, nwii_ea);
#endif
        }
    }
    // 0x02406808: 0xEC200132
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406808}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 1, 0, 4); }
    // 0x0240680C: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02406810: 0xED053828
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406810}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 8, 5, 7); }
    // 0x02406814: 0x70600001
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406814}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 1); }
    // 0x02406818: 0x41820070
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406818}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02406888, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02406800);
        throw;
    } catch (...) {
        cpu.pc = 0x02406800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02406800);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02406888 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406888, 2)) {
            NWII_MUSTTAIL return fv_loc_13_02406888_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x0240681C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240681C, 6)) {
            NWII_MUSTTAIL return fv_loc_13_0240681C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_13_02406800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_13_02406800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_13_02406834_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_13_0240681C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240681C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240681C: 0xD0540438
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240681C}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 2, 20, 1080); }
    // 0x02406820: 0x10C1282A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406820}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 6, 1, 5); }
    // 0x02406824: 0x112010D4
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406824}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 9, 0, 3, 2); }
    // 0x02406828: 0xECC90024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406828}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 6, 9, 0); }
    // 0x0240682C: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02406830: 0xFC03202A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406830}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 0, 3, 4); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240681C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240681C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240681C);
        throw;
    }
    cpu.account(6);
    nwii_next = 0x02406834;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02406834 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406834, 8)) {
            NWII_MUSTTAIL return fv_loc_13_02406834_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_13_0240681C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_13_0240681C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_13_02406888_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_13_02406854_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_13_02406834_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02406834};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02406834: 0xFCE5102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406834}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 7, 5, 2); }
    // 0x02406838: 0x10003890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406838}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 0, 7); }
    // 0x0240683C: 0xC8F401C8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240683C}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 7, 20, 456); }
    // 0x02406840: 0x10A501B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406840}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 5, 5, 6); }
    // 0x02406844: 0xEC86487A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406844}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 4, 6, 9, 1); }
    // 0x02406848: 0xE0B401B0
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(432);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 5, nwii_ea, 0x02406848)) [[unlikely]] {
            cpu.pc = 0x02406848;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02406848);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 5, nwii_ea);
#endif
        }
    }
    // 0x0240684C: 0x70600001
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240684C}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 1); }
    // 0x02406850: 0x41820038
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406850}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02406888, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02406834);
        throw;
    } catch (...) {
        cpu.pc = 0x02406834;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02406834);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02406888 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406888, 2)) {
            NWII_MUSTTAIL return fv_loc_13_02406888_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x02406854 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406854, 8)) {
            NWII_MUSTTAIL return fv_loc_13_02406854_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_loc_13_02406834(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_13_02406834_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_13_02406888_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_13_02406854_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02406854};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02406854: 0xEC87103C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406854}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 4, 7, 2, 0); }
    // 0x02406858: 0xEC66123C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406858}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 3, 6, 2, 8); }
    // 0x0240685C: 0xECA9202A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240685C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 5, 9, 4); }
    // 0x02406860: 0x1063102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406860}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 3, 3, 2); }
    // 0x02406864: 0xED21327A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406864}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 9, 1, 6, 9); }
    // 0x02406868: 0x10C60132
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406868}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 6, 6, 4); }
    // 0x0240686C: 0xFC844000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240686C}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 1, 4, 8); }
    // 0x02406870: 0x48000018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406870}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02406888, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02406854);
        throw;
    } catch (...) {
        cpu.pc = 0x02406854;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02406854);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02406888 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406888, 2)) {
            NWII_MUSTTAIL return fv_loc_13_02406888_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_loc_13_02406854(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_13_02406854_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_13_02406890_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_13_02406888_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_13_02406874_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02406874};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02406874: 0xC8340060
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406874}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 1, 20, 96); }
    // 0x02406878: 0x10E34420
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406878}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 7, 3, 8); }
    // 0x0240687C: 0x10A7382A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240687C}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 5, 7, 7); }
    // 0x02406880: 0x70600008
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406880}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 8); }
    // 0x02406884: 0x4182000C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406884}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02406890, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02406874);
        throw;
    } catch (...) {
        cpu.pc = 0x02406874;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02406874);
        throw;
    }
    cpu.account(5);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02406890 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406890, 3)) {
            NWII_MUSTTAIL return fv_loc_13_02406890_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x02406888 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406888, 2)) {
            NWII_MUSTTAIL return fv_loc_13_02406888_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_loc_13_02406874(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_13_02406874_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_13_02406890_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_13_02406888_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02406888};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02406888: 0xE09403D0
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(976);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 4, nwii_ea, 0x02406888)) [[unlikely]] {
            cpu.pc = 0x02406888;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02406888);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 4, nwii_ea);
#endif
        }
    }
    // 0x0240688C: 0xECC71828
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240688C}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 6, 7, 3); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02406888);
        throw;
    } catch (...) {
        cpu.pc = 0x02406888;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02406888);
        throw;
    }
    cpu.account(2);
    nwii_next = 0x02406890;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02406890 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406890, 3)) {
            NWII_MUSTTAIL return fv_loc_13_02406890_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(2);
}

extern "C" void fv_loc_13_02406888(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_13_02406888_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_13_02406890_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02406890};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02406890: 0xECA74028
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406890}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 5, 7, 8); }
    // 0x02406894: 0x11084894
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406894}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 8, 8, 2, 9); }
    // 0x02406898: 0x480F9768
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406898}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02406890);
        throw;
    } catch (...) {
        cpu.pc = 0x02406890;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02406890);
        throw;
    }
    cpu.account(3);
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_loc_13_02406890(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_13_02406890_p, cpu, memory);
}
// program 13 live
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_13_02406888_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_13_0240681C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_13_02406800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02406800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02406800: 0x100424E0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406800}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge11(nwii_v, 0, 4, 4); }
    // 0x02406804: 0xE0F48210
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(528);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<true>(cpu, memory, 7, nwii_ea, 0x02406804)) [[unlikely]] {
            cpu.pc = 0x02406804;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02406804);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<true>(cpu, memory, 7, nwii_ea);
#endif
        }
    }
    // 0x02406808: 0xEC200132
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406808}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 1, 0, 4); }
    // 0x0240680C: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02406810: 0xED053828
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406810}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 8, 5, 7); }
    // 0x02406814: 0x70600001
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406814}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 1); }
    // 0x02406818: 0x41820070
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406818}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02406888, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02406800);
        throw;
    } catch (...) {
        cpu.pc = 0x02406800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02406800);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02406888 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406888, 2)) {
            NWII_MUSTTAIL return fv_live_13_02406888_p(NWII_PIN_PASS_LIVE(0xFFFFFF8Fu, 0xFFFFFE8Fu));
        }
        if (nwii_next == 0x0240681C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240681C, 6)) {
            NWII_MUSTTAIL return fv_live_13_0240681C_p(NWII_PIN_PASS_LIVE(0xFFFFFD3Fu, 0xFFFFFCAEu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_13_02406800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_13_02406800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_13_02406834_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_13_0240681C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240681C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240681C: 0xD0540438
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240681C}; nwii::runtime::pin::leaff::ppc::nopc::stfs(nwii_v, memory, 2, 20, 1080); }
    // 0x02406820: 0x10C1282A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406820}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 6, 1, 5); }
    // 0x02406824: 0x112010D4
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406824}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 9, 0, 3, 2); }
    // 0x02406828: 0xECC90024
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406828}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 6, 9, 0); }
    // 0x0240682C: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02406830: 0xFC03202A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406830}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 0, 3, 4); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240681C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240681C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240681C);
        throw;
    }
    cpu.account(6);
    nwii_next = 0x02406834;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02406834 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406834, 8)) {
            NWII_MUSTTAIL return fv_live_13_02406834_p(NWII_PIN_PASS_LIVE(0xFFFFFF6Eu, 0xFFFFFEEEu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_13_0240681C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_13_0240681C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_13_02406888_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_13_02406854_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_13_02406834_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02406834};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02406834: 0xFCE5102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406834}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 7, 5, 2); }
    // 0x02406838: 0x10003890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406838}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 0, 7); }
    // 0x0240683C: 0xC8F401C8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240683C}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 7, 20, 456); }
    // 0x02406840: 0x10A501B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406840}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 5, 5, 6); }
    // 0x02406844: 0xEC86487A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406844}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 4, 6, 9, 1); }
    // 0x02406848: 0xE0B401B0
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(432);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 5, nwii_ea, 0x02406848)) [[unlikely]] {
            cpu.pc = 0x02406848;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02406848);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 5, nwii_ea);
#endif
        }
    }
    // 0x0240684C: 0x70600001
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240684C}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 1); }
    // 0x02406850: 0x41820038
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406850}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02406888, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02406834);
        throw;
    } catch (...) {
        cpu.pc = 0x02406834;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02406834);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02406888 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406888, 2)) {
            NWII_MUSTTAIL return fv_live_13_02406888_p(NWII_PIN_PASS_LIVE(0xFFFFFF8Fu, 0xFFFFFE8Fu));
        }
        if (nwii_next == 0x02406854 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406854, 8)) {
            NWII_MUSTTAIL return fv_live_13_02406854_p(NWII_PIN_PASS_LIVE(0xFFFFFFC7u, 0xFFFFFCC7u));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_live_13_02406834(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_13_02406834_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_13_02406888_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_13_02406854_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02406854};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02406854: 0xEC87103C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406854}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 4, 7, 2, 0); }
    // 0x02406858: 0xEC66123C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406858}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 3, 6, 2, 8); }
    // 0x0240685C: 0xECA9202A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240685C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 5, 9, 4); }
    // 0x02406860: 0x1063102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406860}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 3, 3, 2); }
    // 0x02406864: 0xED21327A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406864}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 9, 1, 6, 9); }
    // 0x02406868: 0x10C60132
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406868}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 6, 6, 4); }
    // 0x0240686C: 0xFC844000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240686C}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 1, 4, 8); }
    // 0x02406870: 0x48000018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406870}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02406888, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02406854);
        throw;
    } catch (...) {
        cpu.pc = 0x02406854;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02406854);
        throw;
    }
    cpu.account(8);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02406888 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406888, 2)) {
            NWII_MUSTTAIL return fv_live_13_02406888_p(NWII_PIN_PASS_LIVE(0xFFFFFF8Fu, 0xFFFFFE8Fu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_live_13_02406854(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_13_02406854_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_13_02406890_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_13_02406888_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_13_02406874_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02406874};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02406874: 0xC8340060
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406874}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 1, 20, 96); }
    // 0x02406878: 0x10E34420
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406878}; nwii::runtime::pin::leaff::ppc::nopc::ps_merge00(nwii_v, 7, 3, 8); }
    // 0x0240687C: 0x10A7382A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240687C}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 5, 7, 7); }
    // 0x02406880: 0x70600008
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406880}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 8); }
    // 0x02406884: 0x4182000C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406884}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02406890, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02406874);
        throw;
    } catch (...) {
        cpu.pc = 0x02406874;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02406874);
        throw;
    }
    cpu.account(5);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02406890 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406890, 3)) {
            NWII_MUSTTAIL return fv_live_13_02406890_p(NWII_PIN_PASS_LIVE(0xFFFFFFDFu, 0xFFFFFEDFu));
        }
        if (nwii_next == 0x02406888 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406888, 2)) {
            NWII_MUSTTAIL return fv_live_13_02406888_p(NWII_PIN_PASS_LIVE(0xFFFFFF8Fu, 0xFFFFFE8Fu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_live_13_02406874(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_13_02406874_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_13_02406890_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_13_02406888_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02406888};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02406888: 0xE09403D0
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(976);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 4, nwii_ea, 0x02406888)) [[unlikely]] {
            cpu.pc = 0x02406888;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02406888);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 4, nwii_ea);
#endif
        }
    }
    // 0x0240688C: 0xECC71828
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240688C}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 6, 7, 3); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02406888);
        throw;
    } catch (...) {
        cpu.pc = 0x02406888;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02406888);
        throw;
    }
    cpu.account(2);
    nwii_next = 0x02406890;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02406890 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02406890, 3)) {
            NWII_MUSTTAIL return fv_live_13_02406890_p(NWII_PIN_PASS_LIVE(0xFFFFFFDFu, 0xFFFFFEDFu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(2);
}

extern "C" void fv_live_13_02406888(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_13_02406888_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_13_02406890_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02406890};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02406890: 0xECA74028
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406890}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 5, 7, 8); }
    // 0x02406894: 0x11084894
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406894}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 8, 8, 2, 9); }
    // 0x02406898: 0x480F9768
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02406898}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02406890);
        throw;
    } catch (...) {
        cpu.pc = 0x02406890;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02406890);
        throw;
    }
    cpu.account(3);
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_live_13_02406890(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_13_02406890_p, cpu, memory);
}
// program 14 loc
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_14_0240703C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_14_02407000_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407000};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407000: 0xC0940008
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407000}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 4, 20, 8); }
    // 0x02407004: 0x10801890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407004}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 4, 3); }
    // 0x02407008: 0x48000034
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407008}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x0240703C, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407000);
        throw;
    } catch (...) {
        cpu.pc = 0x02407000;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407000);
        throw;
    }
    cpu.account(3);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240703C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240703C, 6)) {
            NWII_MUSTTAIL return fv_loc_14_0240703C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_loc_14_02407000(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_14_02407000_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_14_02407054_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_14_02407030_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_14_0240700C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240700C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240700C: 0xEC88102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240700C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 4, 8, 2); }
    // 0x02407010: 0x110200B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407010}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 8, 2, 2); }
    // 0x02407014: 0xD9140430
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407014}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 8, 20, 1072); }
    // 0x02407018: 0xFC802978
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407018}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 4, 0, 5, 5); }
    // 0x0240701C: 0xFE002000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240701C}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 4, 0, 4); }
    // 0x02407020: 0x1007223A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407020}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 0, 7, 8, 4); }
    // 0x02407024: 0xFC02286E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407024}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 0, 2, 1, 5); }
    // 0x02407028: 0x70600800
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407028}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 2048); }
    // 0x0240702C: 0x41820028
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240702C}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02407054, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240700C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240700C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240700C);
        throw;
    }
    cpu.account(9);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02407054 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407054, 7)) {
            NWII_MUSTTAIL return fv_loc_14_02407054_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x02407030 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407030, 3)) {
            NWII_MUSTTAIL return fv_loc_14_02407030_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(9);
}

extern "C" void fv_loc_14_0240700C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_14_0240700C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_14_0240703C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_14_02407030_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407030};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407030: 0xEC83087A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407030}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 4, 3, 1, 1); }
    // 0x02407034: 0xFD200018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407034}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 9, 0); }
    // 0x02407038: 0xFCC84038
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407038}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 6, 8, 8, 0); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407030);
        throw;
    } catch (...) {
        cpu.pc = 0x02407030;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407030);
        throw;
    }
    cpu.account(3);
    nwii_next = 0x0240703C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240703C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240703C, 6)) {
            NWII_MUSTTAIL return fv_loc_14_0240703C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_loc_14_02407030(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_14_02407030_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_14_02407070_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_14_0240703C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240703C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240703C: 0xFCA230AE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240703C}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 5, 2, 2, 6); }
    // 0x02407040: 0xEC030232
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407040}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 0, 3, 8); }
    // 0x02407044: 0x11001890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407044}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 8, 3); }
    // 0x02407048: 0xED2419BC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407048}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 9, 4, 3, 6); }
    // 0x0240704C: 0xEC002828
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240704C}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 0, 0, 5); }
    // 0x02407050: 0x48000020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407050}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02407070, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240703C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240703C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240703C);
        throw;
    }
    cpu.account(6);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02407070 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407070, 3)) {
            NWII_MUSTTAIL return fv_loc_14_02407070_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_14_0240703C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_14_0240703C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_14_0240703C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_14_02407070_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_14_02407054_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407054};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407054: 0xFD894800
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407054}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 3, 9, 9); }
    // 0x02407058: 0xEC220132
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407058}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 1, 2, 4); }
    // 0x0240705C: 0xFC0201F2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240705C}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 0, 2, 7); }
    // 0x02407060: 0xED00023A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407060}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 8, 0, 0, 8); }
    // 0x02407064: 0x10A04090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407064}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 5, 8); }
    // 0x02407068: 0xC0740148
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407068}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 3, 20, 328); }
    // 0x0240706C: 0x4200FFD0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240706C}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240703C, 16, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407054);
        throw;
    } catch (...) {
        cpu.pc = 0x02407054;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407054);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240703C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240703C, 6)) {
            NWII_MUSTTAIL return fv_loc_14_0240703C_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x02407070 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407070, 3)) {
            NWII_MUSTTAIL return fv_loc_14_02407070_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_14_02407054(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_14_02407054_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_14_02407070_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407070};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407070: 0xECA00132
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407070}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 5, 0, 4); }
    // 0x02407074: 0x1004082A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407074}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 0, 4, 1); }
    // 0x02407078: 0x480F8F88
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407078}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407070);
        throw;
    } catch (...) {
        cpu.pc = 0x02407070;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407070);
        throw;
    }
    cpu.account(3);
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_loc_14_02407070(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_14_02407070_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_14_0240707C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240707C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240707C: 0xECA30072
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240707C}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 5, 3, 1); }
    // 0x02407080: 0x10C00018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407080}; nwii::runtime::pin::leaff::ppc::nopc::ps_muls0(nwii_v, 6, 0, 0); }
    // 0x02407084: 0xEC03282A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407084}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 0, 3, 5); }
    // 0x02407088: 0xECC90172
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407088}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 6, 9, 5); }
    // 0x0240708C: 0xFD204018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240708C}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 9, 8); }
    // 0x02407090: 0x4E800020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407090}; nwii::runtime::pin::leaff::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240707C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240707C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240707C);
        throw;
    }
    cpu.account(6);
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_loc_14_0240707C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_14_0240707C_p, cpu, memory);
}
// program 14 live
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_14_0240703C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_14_02407000_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407000};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407000: 0xC0940008
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407000}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 4, 20, 8); }
    // 0x02407004: 0x10801890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407004}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 4, 3); }
    // 0x02407008: 0x48000034
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407008}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x0240703C, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407000);
        throw;
    } catch (...) {
        cpu.pc = 0x02407000;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407000);
        throw;
    }
    cpu.account(3);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240703C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240703C, 6)) {
            NWII_MUSTTAIL return fv_live_14_0240703C_p(NWII_PIN_PASS_LIVE(0xFFFFFDDEu, 0xFFFFFCDEu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_live_14_02407000(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_14_02407000_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_14_02407054_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_14_02407030_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_14_0240700C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240700C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240700C: 0xEC88102A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240700C}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 4, 8, 2); }
    // 0x02407010: 0x110200B2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407010}; nwii::runtime::pin::leaff::ppc::nopc::ps_mul(nwii_v, 8, 2, 2); }
    // 0x02407014: 0xD9140430
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407014}; nwii::runtime::pin::leaff::ppc::nopc::stfd(nwii_v, memory, 8, 20, 1072); }
    // 0x02407018: 0xFC802978
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407018}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 4, 0, 5, 5); }
    // 0x0240701C: 0xFE002000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240701C}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 4, 0, 4); }
    // 0x02407020: 0x1007223A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407020}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 0, 7, 8, 4); }
    // 0x02407024: 0xFC02286E
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407024}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 0, 2, 1, 5); }
    // 0x02407028: 0x70600800
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407028}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 2048); }
    // 0x0240702C: 0x41820028
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240702C}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02407054, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240700C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240700C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240700C);
        throw;
    }
    cpu.account(9);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02407054 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407054, 7)) {
            NWII_MUSTTAIL return fv_live_14_02407054_p(NWII_PIN_PASS_LIVE(0xFFFFFFD4u, 0xFFFFFED4u));
        }
        if (nwii_next == 0x02407030 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407030, 3)) {
            NWII_MUSTTAIL return fv_live_14_02407030_p(NWII_PIN_PASS_LIVE(0xFFFFFD8Fu, 0xFFFFFCCEu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(9);
}

extern "C" void fv_live_14_0240700C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_14_0240700C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_14_0240703C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_14_02407030_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407030};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407030: 0xEC83087A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407030}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 4, 3, 1, 1); }
    // 0x02407034: 0xFD200018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407034}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 9, 0); }
    // 0x02407038: 0xFCC84038
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407038}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 6, 8, 8, 0); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407030);
        throw;
    } catch (...) {
        cpu.pc = 0x02407030;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407030);
        throw;
    }
    cpu.account(3);
    nwii_next = 0x0240703C;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240703C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240703C, 6)) {
            NWII_MUSTTAIL return fv_live_14_0240703C_p(NWII_PIN_PASS_LIVE(0xFFFFFDDEu, 0xFFFFFCDEu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_live_14_02407030(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_14_02407030_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_14_02407070_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_14_0240703C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240703C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240703C: 0xFCA230AE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240703C}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 5, 2, 2, 6); }
    // 0x02407040: 0xEC030232
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407040}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 0, 3, 8); }
    // 0x02407044: 0x11001890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407044}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 8, 3); }
    // 0x02407048: 0xED2419BC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407048}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 9, 4, 3, 6); }
    // 0x0240704C: 0xEC002828
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240704C}; nwii::runtime::pin::leaff::ppc::nopc::fsubs(nwii_v, 0, 0, 5); }
    // 0x02407050: 0x48000020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407050}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02407070, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240703C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240703C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240703C);
        throw;
    }
    cpu.account(6);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02407070 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407070, 3)) {
            NWII_MUSTTAIL return fv_live_14_02407070_p(NWII_PIN_PASS_LIVE(0xFFFFFFDFu, 0xFFFFFFDEu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_14_0240703C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_14_0240703C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_14_0240703C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_14_02407070_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_14_02407054_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407054};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407054: 0xFD894800
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407054}; nwii::runtime::pin::leaff::ppc::nopc::fcmpu(nwii_v, 3, 9, 9); }
    // 0x02407058: 0xEC220132
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407058}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 1, 2, 4); }
    // 0x0240705C: 0xFC0201F2
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240705C}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 0, 2, 7); }
    // 0x02407060: 0xED00023A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407060}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 8, 0, 0, 8); }
    // 0x02407064: 0x10A04090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407064}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 5, 8); }
    // 0x02407068: 0xC0740148
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407068}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 3, 20, 328); }
    // 0x0240706C: 0x4200FFD0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240706C}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240703C, 16, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407054);
        throw;
    } catch (...) {
        cpu.pc = 0x02407054;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407054);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240703C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240703C, 6)) {
            NWII_MUSTTAIL return fv_live_14_0240703C_p(NWII_PIN_PASS_LIVE(0xFFFFFDDEu, 0xFFFFFCDEu));
        }
        if (nwii_next == 0x02407070 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407070, 3)) {
            NWII_MUSTTAIL return fv_live_14_02407070_p(NWII_PIN_PASS_LIVE(0xFFFFFFDFu, 0xFFFFFFDEu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_14_02407054(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_14_02407054_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_14_02407070_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407070};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407070: 0xECA00132
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407070}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 5, 0, 4); }
    // 0x02407074: 0x1004082A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407074}; nwii::runtime::pin::leaff::ppc::nopc::ps_add(nwii_v, 0, 4, 1); }
    // 0x02407078: 0x480F8F88
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407078}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407070);
        throw;
    } catch (...) {
        cpu.pc = 0x02407070;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407070);
        throw;
    }
    cpu.account(3);
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_live_14_02407070(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_14_02407070_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_14_0240707C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240707C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240707C: 0xECA30072
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240707C}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 5, 3, 1); }
    // 0x02407080: 0x10C00018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407080}; nwii::runtime::pin::leaff::ppc::nopc::ps_muls0(nwii_v, 6, 0, 0); }
    // 0x02407084: 0xEC03282A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407084}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 0, 3, 5); }
    // 0x02407088: 0xECC90172
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407088}; nwii::runtime::pin::leaff::ppc::nopc::fmuls(nwii_v, 6, 9, 5); }
    // 0x0240708C: 0xFD204018
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240708C}; nwii::runtime::pin::leaff::ppc::nopc::frsp(nwii_v, 9, 8); }
    // 0x02407090: 0x4E800020
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407090}; nwii::runtime::pin::leaff::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240707C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240707C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240707C);
        throw;
    }
    cpu.account(6);
    cpu.pc = nwii_next;
    cpu.flush_exit(6);
}

extern "C" void fv_live_14_0240707C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_14_0240707C_p, cpu, memory);
}
// program 15 loc
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_15_02407810_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_15_02407800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407800: 0x10E931FA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407800}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 7, 9, 7, 6); }
    // 0x02407804: 0xED0248FC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407804}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 8, 2, 9, 3); }
    // 0x02407808: 0xEC293A7C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407808}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 1, 9, 7, 9); }
    // 0x0240780C: 0x10482014
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240780C}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 2, 8, 0, 4); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407800);
        throw;
    } catch (...) {
        cpu.pc = 0x02407800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407800);
        throw;
    }
    cpu.account(4);
    nwii_next = 0x02407810;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02407810 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407810, 5)) {
            NWII_MUSTTAIL return fv_loc_15_02407810_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_loc_15_02407800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_15_02407800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_15_0240784C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_15_02407824_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_15_02407810_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407810};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407810: 0xFC81282A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407810}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 4, 1, 5); }
    // 0x02407814: 0xEC4010BC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407814}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 2, 0, 2, 2); }
    // 0x02407818: 0xFD060072
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407818}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 8, 6, 1); }
    // 0x0240781C: 0x70600008
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240781C}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 8); }
    // 0x02407820: 0x4182002C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407820}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240784C, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407810);
        throw;
    } catch (...) {
        cpu.pc = 0x02407810;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407810);
        throw;
    }
    cpu.account(5);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240784C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240784C, 8)) {
            NWII_MUSTTAIL return fv_loc_15_0240784C_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x02407824 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407824, 7)) {
            NWII_MUSTTAIL return fv_loc_15_02407824_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_loc_15_02407810(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_15_02407810_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_15_0240784C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_15_02407840_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_15_02407824_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407824};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407824: 0x10004090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407824}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 0, 8); }
    // 0x02407828: 0xC13403F0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407828}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 9, 20, 1008); }
    // 0x0240782C: 0xFCE01090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240782C}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 7, 2); }
    // 0x02407830: 0xF0940570
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1392);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 4, nwii_ea, 0x02407830)) [[unlikely]] {
            cpu.pc = 0x02407830;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02407830);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 4, nwii_ea);
#endif
        }
    }
    // 0x02407834: 0xFCE72838
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407834}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 7, 7, 5, 0); }
    // 0x02407838: 0x70604000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407838}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 16384); }
    // 0x0240783C: 0x41820010
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240783C}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240784C, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407824);
        throw;
    } catch (...) {
        cpu.pc = 0x02407824;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407824);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240784C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240784C, 8)) {
            NWII_MUSTTAIL return fv_loc_15_0240784C_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x02407840 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407840, 3)) {
            NWII_MUSTTAIL return fv_loc_15_02407840_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_loc_15_02407824(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_15_02407824_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_loc_15_02407800_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_loc_15_0240784C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_loc_15_02407840_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407840};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407840: 0xFC6419EE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407840}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 3, 4, 7, 3); }
    // 0x02407844: 0xFD004890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407844}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 8, 9); }
    // 0x02407848: 0x4200FFB8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407848}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02407800, 16, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407840);
        throw;
    } catch (...) {
        cpu.pc = 0x02407840;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407840);
        throw;
    }
    cpu.account(3);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02407800 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407800, 4)) {
            NWII_MUSTTAIL return fv_loc_15_02407800_p(NWII_PIN_PASS);
        }
        if (nwii_next == 0x0240784C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240784C, 8)) {
            NWII_MUSTTAIL return fv_loc_15_0240784C_p(NWII_PIN_PASS);
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_loc_15_02407840(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_15_02407840_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_15_0240784C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240784C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240784C: 0x10471A7A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240784C}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 2, 7, 9, 3); }
    // 0x02407850: 0xE1340348
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(840);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 9, nwii_ea, 0x02407850)) [[unlikely]] {
            cpu.pc = 0x02407850;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02407850);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 9, nwii_ea);
#endif
        }
    }
    // 0x02407854: 0xEC470824
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407854}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 2, 7, 1); }
    // 0x02407858: 0xEC49302A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407858}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 2, 9, 6); }
    // 0x0240785C: 0xC8B400D0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240785C}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 5, 20, 208); }
    // 0x02407860: 0xFCE00072
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407860}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 7, 0, 1); }
    // 0x02407864: 0xED08493A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407864}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 8, 8, 9, 4); }
    // 0x02407868: 0x480F8798
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407868}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240784C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240784C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240784C);
        throw;
    }
    cpu.account(8);
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_loc_15_0240784C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_15_0240784C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_loc_15_0240786C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextView cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaf::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240786C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240786C: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02407870: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02407874: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02407878: 0x4E800020
    { nwii::runtime::pin::leaf::ppc::nopc::Ctx nwii_v{cpu, 0x02407878}; nwii::runtime::pin::leaf::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240786C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240786C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240786C);
        throw;
    }
    cpu.account(4);
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_loc_15_0240786C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_loc_15_0240786C_p, cpu, memory);
}
// program 15 live
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_15_02407810_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_15_02407800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407800: 0x10E931FA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407800}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 7, 9, 7, 6); }
    // 0x02407804: 0xED0248FC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407804}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 8, 2, 9, 3); }
    // 0x02407808: 0xEC293A7C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407808}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 1, 9, 7, 9); }
    // 0x0240780C: 0x10482014
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240780C}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 2, 8, 0, 4); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407800);
        throw;
    } catch (...) {
        cpu.pc = 0x02407800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407800);
        throw;
    }
    cpu.account(4);
    nwii_next = 0x02407810;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02407810 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407810, 5)) {
            NWII_MUSTTAIL return fv_live_15_02407810_p(NWII_PIN_PASS_LIVE(0xFFFFFEEFu, 0xFFFFFFFBu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_live_15_02407800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_15_02407800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_15_0240784C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_15_02407824_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_15_02407810_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407810};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407810: 0xFC81282A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407810}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 4, 1, 5); }
    // 0x02407814: 0xEC4010BC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407814}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 2, 0, 2, 2); }
    // 0x02407818: 0xFD060072
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407818}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 8, 6, 1); }
    // 0x0240781C: 0x70600008
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240781C}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 8); }
    // 0x02407820: 0x4182002C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407820}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240784C, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407810);
        throw;
    } catch (...) {
        cpu.pc = 0x02407810;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407810);
        throw;
    }
    cpu.account(5);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240784C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240784C, 8)) {
            NWII_MUSTTAIL return fv_live_15_0240784C_p(NWII_PIN_PASS_LIVE(0xFFFFFFDBu, 0xFFFFFEFBu));
        }
        if (nwii_next == 0x02407824 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407824, 7)) {
            NWII_MUSTTAIL return fv_live_15_02407824_p(NWII_PIN_PASS_LIVE(0xFFFFFD7Eu, 0xFFFFFDFAu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_live_15_02407810(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_15_02407810_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_15_0240784C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_15_02407840_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_15_02407824_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407824};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407824: 0x10004090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407824}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 0, 8); }
    // 0x02407828: 0xC13403F0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407828}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 9, 20, 1008); }
    // 0x0240782C: 0xFCE01090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240782C}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 7, 2); }
    // 0x02407830: 0xF0940570
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1392);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 4, nwii_ea, 0x02407830)) [[unlikely]] {
            cpu.pc = 0x02407830;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02407830);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 4, nwii_ea);
#endif
        }
    }
    // 0x02407834: 0xFCE72838
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407834}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 7, 7, 5, 0); }
    // 0x02407838: 0x70604000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407838}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 16384); }
    // 0x0240783C: 0x41820010
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240783C}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240784C, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407824);
        throw;
    } catch (...) {
        cpu.pc = 0x02407824;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407824);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240784C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240784C, 8)) {
            NWII_MUSTTAIL return fv_live_15_0240784C_p(NWII_PIN_PASS_LIVE(0xFFFFFFDBu, 0xFFFFFEFBu));
        }
        if (nwii_next == 0x02407840 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407840, 3)) {
            NWII_MUSTTAIL return fv_live_15_02407840_p(NWII_PIN_PASS_LIVE(0xFFFFFEFFu, 0xFFFFFEFBu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_live_15_02407824(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_15_02407824_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_live_15_02407800_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_live_15_0240784C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_live_15_02407840_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407840};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407840: 0xFC6419EE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407840}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 3, 4, 7, 3); }
    // 0x02407844: 0xFD004890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407844}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 8, 9); }
    // 0x02407848: 0x4200FFB8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407848}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02407800, 16, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407840);
        throw;
    } catch (...) {
        cpu.pc = 0x02407840;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407840);
        throw;
    }
    cpu.account(3);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02407800 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407800, 4)) {
            NWII_MUSTTAIL return fv_live_15_02407800_p(NWII_PIN_PASS_LIVE(0xFFFFFEEDu, 0xFFFFFEF9u));
        }
        if (nwii_next == 0x0240784C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240784C, 8)) {
            NWII_MUSTTAIL return fv_live_15_0240784C_p(NWII_PIN_PASS_LIVE(0xFFFFFFDBu, 0xFFFFFEFBu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_live_15_02407840(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_15_02407840_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_15_0240784C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240784C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240784C: 0x10471A7A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240784C}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 2, 7, 9, 3); }
    // 0x02407850: 0xE1340348
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(840);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 9, nwii_ea, 0x02407850)) [[unlikely]] {
            cpu.pc = 0x02407850;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02407850);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 9, nwii_ea);
#endif
        }
    }
    // 0x02407854: 0xEC470824
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407854}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 2, 7, 1); }
    // 0x02407858: 0xEC49302A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407858}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 2, 9, 6); }
    // 0x0240785C: 0xC8B400D0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240785C}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 5, 20, 208); }
    // 0x02407860: 0xFCE00072
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407860}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 7, 0, 1); }
    // 0x02407864: 0xED08493A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407864}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 8, 8, 9, 4); }
    // 0x02407868: 0x480F8798
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407868}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240784C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240784C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240784C);
        throw;
    }
    cpu.account(8);
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_live_15_0240784C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_15_0240784C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_live_15_0240786C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextView cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaf::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240786C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240786C: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02407870: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02407874: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02407878: 0x4E800020
    { nwii::runtime::pin::leaf::ppc::nopc::Ctx nwii_v{cpu, 0x02407878}; nwii::runtime::pin::leaf::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240786C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240786C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240786C);
        throw;
    }
    cpu.account(4);
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_live_15_0240786C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_live_15_0240786C_p, cpu, memory);
}
// program 15 mut (lane 4 removed at fv_live_15_02407824)
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_15_02407810_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_15_02407800_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407800};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407800: 0x10E931FA
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407800}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 7, 9, 7, 6); }
    // 0x02407804: 0xED0248FC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407804}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 8, 2, 9, 3); }
    // 0x02407808: 0xEC293A7C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407808}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 1, 9, 7, 9); }
    // 0x0240780C: 0x10482014
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240780C}; nwii::runtime::pin::leaff::ppc::nopc::ps_sum0(nwii_v, 2, 8, 0, 4); }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407800);
        throw;
    } catch (...) {
        cpu.pc = 0x02407800;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407800);
        throw;
    }
    cpu.account(4);
    nwii_next = 0x02407810;
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02407810 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407810, 5)) {
            NWII_MUSTTAIL return fv_mut_15_02407810_p(NWII_PIN_PASS_LIVE(0xFFFFFEEFu, 0xFFFFFFFBu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_mut_15_02407800(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_15_02407800_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_15_0240784C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_mut_15_02407824_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_15_02407810_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407810};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407810: 0xFC81282A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407810}; nwii::runtime::pin::leaff::ppc::nopc::fadd(nwii_v, 4, 1, 5); }
    // 0x02407814: 0xEC4010BC
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407814}; nwii::runtime::pin::leaff::ppc::nopc::fnmsubs(nwii_v, 2, 0, 2, 2); }
    // 0x02407818: 0xFD060072
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407818}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 8, 6, 1); }
    // 0x0240781C: 0x70600008
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240781C}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 8); }
    // 0x02407820: 0x4182002C
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407820}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240784C, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407810);
        throw;
    } catch (...) {
        cpu.pc = 0x02407810;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407810);
        throw;
    }
    cpu.account(5);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240784C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240784C, 8)) {
            NWII_MUSTTAIL return fv_mut_15_0240784C_p(NWII_PIN_PASS_LIVE(0xFFFFFFDBu, 0xFFFFFEFBu));
        }
        if (nwii_next == 0x02407824 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407824, 7)) {
            NWII_MUSTTAIL return fv_mut_15_02407824_p(NWII_PIN_PASS_LIVE(0xFFFFFD6Eu, 0xFFFFFDFAu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(5);
}

extern "C" void fv_mut_15_02407810(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_15_02407810_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_15_0240784C_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_mut_15_02407840_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_15_02407824_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407824};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407824: 0x10004090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407824}; nwii::runtime::pin::leaff::ppc::nopc::ps_mr(nwii_v, 0, 8); }
    // 0x02407828: 0xC13403F0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407828}; nwii::runtime::pin::leaff::ppc::nopc::lfs(nwii_v, memory, 9, 20, 1008); }
    // 0x0240782C: 0xFCE01090
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240782C}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 7, 2); }
    // 0x02407830: 0xF0940570
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(1392);
        if (!nwii::runtime::pin::leaff::ppc::psq_st_gqr0<false>(cpu, memory, 4, nwii_ea, 0x02407830)) [[unlikely]] {
            cpu.pc = 0x02407830;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02407830);
#else
            nwii::runtime::pin::leaff::ppc::psq_st_miss<false>(cpu, memory, 4, nwii_ea);
#endif
        }
    }
    // 0x02407834: 0xFCE72838
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407834}; nwii::runtime::pin::leaff::ppc::nopc::fmsub(nwii_v, 7, 7, 5, 0); }
    // 0x02407838: 0x70604000
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407838}; nwii::runtime::pin::leaff::ppc::nopc::andi_dot(nwii_v, 0, 3, 16384); }
    // 0x0240783C: 0x41820010
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240783C}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x0240784C, 12, 2, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407824);
        throw;
    } catch (...) {
        cpu.pc = 0x02407824;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407824);
        throw;
    }
    cpu.account(7);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x0240784C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240784C, 8)) {
            NWII_MUSTTAIL return fv_mut_15_0240784C_p(NWII_PIN_PASS_LIVE(0xFFFFFFDBu, 0xFFFFFEFBu));
        }
        if (nwii_next == 0x02407840 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407840, 3)) {
            NWII_MUSTTAIL return fv_mut_15_02407840_p(NWII_PIN_PASS_LIVE(0xFFFFFEFFu, 0xFFFFFEFBu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(7);
}

extern "C" void fv_mut_15_02407824(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_15_02407824_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"
#include "runtime/block_chain.h"
#if NWII_CAN_CHAIN
extern "C" NWII_PIN_CC void fv_mut_15_02407800_p(NWII_PIN_TYPES);
extern "C" NWII_PIN_CC void fv_mut_15_0240784C_p(NWII_PIN_TYPES);
#endif

extern "C" NWII_PIN_CC void fv_mut_15_02407840_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x02407840};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x02407840: 0xFC6419EE
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407840}; nwii::runtime::pin::leaff::ppc::nopc::fsel(nwii_v, 3, 4, 7, 3); }
    // 0x02407844: 0xFD004890
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407844}; nwii::runtime::pin::leaff::ppc::nopc::fmr(nwii_v, 8, 9); }
    // 0x02407848: 0x4200FFB8
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407848}; nwii::runtime::pin::leaff::ppc::nopc::bc(nwii_v, 0x02407800, 16, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x02407840);
        throw;
    } catch (...) {
        cpu.pc = 0x02407840;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x02407840);
        throw;
    }
    cpu.account(3);
#if NWII_CAN_CHAIN
    {
        if (nwii_next == 0x02407800 && nwii::runtime::pin::chain_lean(cpu.budget, 0x02407800, 4)) {
            NWII_MUSTTAIL return fv_mut_15_02407800_p(NWII_PIN_PASS_LIVE(0xFFFFFEEDu, 0xFFFFFEF9u));
        }
        if (nwii_next == 0x0240784C && nwii::runtime::pin::chain_lean(cpu.budget, 0x0240784C, 8)) {
            NWII_MUSTTAIL return fv_mut_15_0240784C_p(NWII_PIN_PASS_LIVE(0xFFFFFFDBu, 0xFFFFFEFBu));
        }
    }
#endif
    cpu.pc = nwii_next;
    cpu.flush_exit(3);
}

extern "C" void fv_mut_15_02407840(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_15_02407840_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/fpr_local.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_mut_15_0240784C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextViewF cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaff::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240784C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240784C: 0x10471A7A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240784C}; nwii::runtime::pin::leaff::ppc::nopc::ps_madd(nwii_v, 2, 7, 9, 3); }
    // 0x02407850: 0xE1340348
    {
        const uint32_t nwii_ea = cpu.gpr[20] + static_cast<uint32_t>(840);
        if (!nwii::runtime::pin::leaff::ppc::psq_l_gqr0<false>(cpu, memory, 9, nwii_ea, 0x02407850)) [[unlikely]] {
            cpu.pc = 0x02407850;
#if NWII_FAULT_UNCHECKED
            memory.bail_insn(0x02407850);
#else
            nwii::runtime::pin::leaff::ppc::psq_l_miss<false>(cpu, memory, 9, nwii_ea);
#endif
        }
    }
    // 0x02407854: 0xEC470824
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407854}; nwii::runtime::pin::leaff::ppc::nopc::fdivs(nwii_v, 2, 7, 1); }
    // 0x02407858: 0xEC49302A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407858}; nwii::runtime::pin::leaff::ppc::nopc::fadds(nwii_v, 2, 9, 6); }
    // 0x0240785C: 0xC8B400D0
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x0240785C}; nwii::runtime::pin::leaff::ppc::nopc::lfd(nwii_v, memory, 5, 20, 208); }
    // 0x02407860: 0xFCE00072
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407860}; nwii::runtime::pin::leaff::ppc::nopc::fmul(nwii_v, 7, 0, 1); }
    // 0x02407864: 0xED08493A
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407864}; nwii::runtime::pin::leaff::ppc::nopc::fmadds(nwii_v, 8, 8, 9, 4); }
    // 0x02407868: 0x480F8798
    { nwii::runtime::pin::leaff::ppc::nopc::Ctx nwii_v{cpu, 0x02407868}; nwii::runtime::pin::leaff::ppc::nopc::b(nwii_v, 0x02500000, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240784C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240784C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240784C);
        throw;
    }
    cpu.account(8);
    cpu.pc = nwii_next;
    cpu.flush_exit(8);
}

extern "C" void fv_mut_15_0240784C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_15_0240784C_p, cpu, memory);
}
#include "runtime/pinned_args.h"
#include "runtime/fault_access.h"
#include "runtime/leaf_access.h"
#include "runtime/cpu_context.h"
#include "runtime/memory.h"
#include "runtime/ppc_semantics.h"
#include "runtime/ppc_nopc.h"
#include "runtime/batch_accounting.h"

extern "C" NWII_PIN_CC void fv_mut_15_0240786C_p(NWII_PIN_PARAMS) {
    nwii::runtime::pin::CPUContextView cpu{nwii_pin_cpu, nwii_pin_budget,
        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};
    nwii::runtime::pin::leaf::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base, cpu, 0x0240786C};
    (void)memory;
    uint32_t nwii_next = 0;
    try {
    // 0x0240786C: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02407870: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02407874: 0x38A50001
    cpu.gpr[5] = cpu.gpr[5] + static_cast<uint32_t>(1);
    // 0x02407878: 0x4E800020
    { nwii::runtime::pin::leaf::ppc::nopc::Ctx nwii_v{cpu, 0x02407878}; nwii::runtime::pin::leaf::ppc::nopc::bclr(nwii_v, 0x14, 0, false); nwii_next = nwii_v.pc; }
    } catch (const nwii::runtime::GuestFault& fault) {
        cpu.flush_fault();
        cpu.pc = fault.pc;
        nwii::runtime::batch_fault(cpu.real, 0x0240786C);
        throw;
    } catch (...) {
        cpu.pc = 0x0240786C;
        cpu.flush_fault();
        nwii::runtime::batch_fault(cpu.real, 0x0240786C);
        throw;
    }
    cpu.account(4);
    cpu.pc = nwii_next;
    cpu.flush_exit(4);
}

extern "C" void fv_mut_15_0240786C(nwii::runtime::CPUContext& cpu,
                               nwii::runtime::GuestMemory& memory) {
    nwii::runtime::pin::enter(&fv_mut_15_0240786C_p, cpu, memory);
}

using FvEntry = void (*)(nwii::runtime::CPUContext&, nwii::runtime::GuestMemory&);
using FvPinned = void (*)();
struct FvBlock { unsigned program; unsigned flavour; unsigned start; unsigned count; FvEntry entry; FvPinned pinned; };
extern const FvBlock fv_blocks[] = {
    {0, 0, 37748736u, 7, &fv_loc_0_02400000, reinterpret_cast<FvPinned>(&fv_loc_0_02400000_p)},
    {0, 0, 37748764u, 3, &fv_loc_0_0240001C, reinterpret_cast<FvPinned>(&fv_loc_0_0240001C_p)},
    {0, 0, 37748776u, 2, &fv_loc_0_02400028, reinterpret_cast<FvPinned>(&fv_loc_0_02400028_p)},
    {0, 0, 37748784u, 6, &fv_loc_0_02400030, reinterpret_cast<FvPinned>(&fv_loc_0_02400030_p)},
    {0, 0, 37748808u, 2, &fv_loc_0_02400048, reinterpret_cast<FvPinned>(&fv_loc_0_02400048_p)},
    {0, 0, 37748816u, 3, &fv_loc_0_02400050, reinterpret_cast<FvPinned>(&fv_loc_0_02400050_p)},
    {0, 1, 37748736u, 7, &fv_live_0_02400000, reinterpret_cast<FvPinned>(&fv_live_0_02400000_p)},
    {0, 1, 37748764u, 3, &fv_live_0_0240001C, reinterpret_cast<FvPinned>(&fv_live_0_0240001C_p)},
    {0, 1, 37748776u, 2, &fv_live_0_02400028, reinterpret_cast<FvPinned>(&fv_live_0_02400028_p)},
    {0, 1, 37748784u, 6, &fv_live_0_02400030, reinterpret_cast<FvPinned>(&fv_live_0_02400030_p)},
    {0, 1, 37748808u, 2, &fv_live_0_02400048, reinterpret_cast<FvPinned>(&fv_live_0_02400048_p)},
    {0, 1, 37748816u, 3, &fv_live_0_02400050, reinterpret_cast<FvPinned>(&fv_live_0_02400050_p)},
    {1, 0, 37750784u, 5, &fv_loc_1_02400800, reinterpret_cast<FvPinned>(&fv_loc_1_02400800_p)},
    {1, 0, 37750804u, 6, &fv_loc_1_02400814, reinterpret_cast<FvPinned>(&fv_loc_1_02400814_p)},
    {1, 0, 37750828u, 5, &fv_loc_1_0240082C, reinterpret_cast<FvPinned>(&fv_loc_1_0240082C_p)},
    {1, 0, 37750848u, 7, &fv_loc_1_02400840, reinterpret_cast<FvPinned>(&fv_loc_1_02400840_p)},
    {1, 0, 37750876u, 7, &fv_loc_1_0240085C, reinterpret_cast<FvPinned>(&fv_loc_1_0240085C_p)},
    {1, 1, 37750784u, 5, &fv_live_1_02400800, reinterpret_cast<FvPinned>(&fv_live_1_02400800_p)},
    {1, 1, 37750804u, 6, &fv_live_1_02400814, reinterpret_cast<FvPinned>(&fv_live_1_02400814_p)},
    {1, 1, 37750828u, 5, &fv_live_1_0240082C, reinterpret_cast<FvPinned>(&fv_live_1_0240082C_p)},
    {1, 1, 37750848u, 7, &fv_live_1_02400840, reinterpret_cast<FvPinned>(&fv_live_1_02400840_p)},
    {1, 1, 37750876u, 7, &fv_live_1_0240085C, reinterpret_cast<FvPinned>(&fv_live_1_0240085C_p)},
    {2, 0, 37752832u, 3, &fv_loc_2_02401000, reinterpret_cast<FvPinned>(&fv_loc_2_02401000_p)},
    {2, 0, 37752844u, 4, &fv_loc_2_0240100C, reinterpret_cast<FvPinned>(&fv_loc_2_0240100C_p)},
    {2, 0, 37752860u, 2, &fv_loc_2_0240101C, reinterpret_cast<FvPinned>(&fv_loc_2_0240101C_p)},
    {2, 0, 37752868u, 4, &fv_loc_2_02401024, reinterpret_cast<FvPinned>(&fv_loc_2_02401024_p)},
    {2, 0, 37752884u, 8, &fv_loc_2_02401034, reinterpret_cast<FvPinned>(&fv_loc_2_02401034_p)},
    {2, 1, 37752832u, 3, &fv_live_2_02401000, reinterpret_cast<FvPinned>(&fv_live_2_02401000_p)},
    {2, 1, 37752844u, 4, &fv_live_2_0240100C, reinterpret_cast<FvPinned>(&fv_live_2_0240100C_p)},
    {2, 1, 37752860u, 2, &fv_live_2_0240101C, reinterpret_cast<FvPinned>(&fv_live_2_0240101C_p)},
    {2, 1, 37752868u, 4, &fv_live_2_02401024, reinterpret_cast<FvPinned>(&fv_live_2_02401024_p)},
    {2, 1, 37752884u, 8, &fv_live_2_02401034, reinterpret_cast<FvPinned>(&fv_live_2_02401034_p)},
    {3, 0, 37754880u, 7, &fv_loc_3_02401800, reinterpret_cast<FvPinned>(&fv_loc_3_02401800_p)},
    {3, 0, 37754908u, 8, &fv_loc_3_0240181C, reinterpret_cast<FvPinned>(&fv_loc_3_0240181C_p)},
    {3, 0, 37754940u, 7, &fv_loc_3_0240183C, reinterpret_cast<FvPinned>(&fv_loc_3_0240183C_p)},
    {3, 0, 37754968u, 7, &fv_loc_3_02401858, reinterpret_cast<FvPinned>(&fv_loc_3_02401858_p)},
    {3, 0, 37754996u, 7, &fv_loc_3_02401874, reinterpret_cast<FvPinned>(&fv_loc_3_02401874_p)},
    {3, 0, 37755024u, 7, &fv_loc_3_02401890, reinterpret_cast<FvPinned>(&fv_loc_3_02401890_p)},
    {3, 0, 37755052u, 6, &fv_loc_3_024018AC, reinterpret_cast<FvPinned>(&fv_loc_3_024018AC_p)},
    {3, 0, 37755076u, 3, &fv_loc_3_024018C4, reinterpret_cast<FvPinned>(&fv_loc_3_024018C4_p)},
    {3, 1, 37754880u, 7, &fv_live_3_02401800, reinterpret_cast<FvPinned>(&fv_live_3_02401800_p)},
    {3, 1, 37754908u, 8, &fv_live_3_0240181C, reinterpret_cast<FvPinned>(&fv_live_3_0240181C_p)},
    {3, 1, 37754940u, 7, &fv_live_3_0240183C, reinterpret_cast<FvPinned>(&fv_live_3_0240183C_p)},
    {3, 1, 37754968u, 7, &fv_live_3_02401858, reinterpret_cast<FvPinned>(&fv_live_3_02401858_p)},
    {3, 1, 37754996u, 7, &fv_live_3_02401874, reinterpret_cast<FvPinned>(&fv_live_3_02401874_p)},
    {3, 1, 37755024u, 7, &fv_live_3_02401890, reinterpret_cast<FvPinned>(&fv_live_3_02401890_p)},
    {3, 1, 37755052u, 6, &fv_live_3_024018AC, reinterpret_cast<FvPinned>(&fv_live_3_024018AC_p)},
    {3, 1, 37755076u, 3, &fv_live_3_024018C4, reinterpret_cast<FvPinned>(&fv_live_3_024018C4_p)},
    {4, 0, 37756928u, 7, &fv_loc_4_02402000, reinterpret_cast<FvPinned>(&fv_loc_4_02402000_p)},
    {4, 0, 37756956u, 6, &fv_loc_4_0240201C, reinterpret_cast<FvPinned>(&fv_loc_4_0240201C_p)},
    {4, 0, 37756980u, 4, &fv_loc_4_02402034, reinterpret_cast<FvPinned>(&fv_loc_4_02402034_p)},
    {4, 0, 37756996u, 8, &fv_loc_4_02402044, reinterpret_cast<FvPinned>(&fv_loc_4_02402044_p)},
    {4, 0, 37757028u, 6, &fv_loc_4_02402064, reinterpret_cast<FvPinned>(&fv_loc_4_02402064_p)},
    {4, 0, 37757052u, 8, &fv_loc_4_0240207C, reinterpret_cast<FvPinned>(&fv_loc_4_0240207C_p)},
    {4, 1, 37756928u, 7, &fv_live_4_02402000, reinterpret_cast<FvPinned>(&fv_live_4_02402000_p)},
    {4, 1, 37756956u, 6, &fv_live_4_0240201C, reinterpret_cast<FvPinned>(&fv_live_4_0240201C_p)},
    {4, 1, 37756980u, 4, &fv_live_4_02402034, reinterpret_cast<FvPinned>(&fv_live_4_02402034_p)},
    {4, 1, 37756996u, 8, &fv_live_4_02402044, reinterpret_cast<FvPinned>(&fv_live_4_02402044_p)},
    {4, 1, 37757028u, 6, &fv_live_4_02402064, reinterpret_cast<FvPinned>(&fv_live_4_02402064_p)},
    {4, 1, 37757052u, 8, &fv_live_4_0240207C, reinterpret_cast<FvPinned>(&fv_live_4_0240207C_p)},
    {5, 0, 37758976u, 5, &fv_loc_5_02402800, reinterpret_cast<FvPinned>(&fv_loc_5_02402800_p)},
    {5, 0, 37758996u, 4, &fv_loc_5_02402814, reinterpret_cast<FvPinned>(&fv_loc_5_02402814_p)},
    {5, 0, 37759012u, 4, &fv_loc_5_02402824, reinterpret_cast<FvPinned>(&fv_loc_5_02402824_p)},
    {5, 0, 37759028u, 5, &fv_loc_5_02402834, reinterpret_cast<FvPinned>(&fv_loc_5_02402834_p)},
    {5, 0, 37759048u, 4, &fv_loc_5_02402848, reinterpret_cast<FvPinned>(&fv_loc_5_02402848_p)},
    {5, 1, 37758976u, 5, &fv_live_5_02402800, reinterpret_cast<FvPinned>(&fv_live_5_02402800_p)},
    {5, 1, 37758996u, 4, &fv_live_5_02402814, reinterpret_cast<FvPinned>(&fv_live_5_02402814_p)},
    {5, 1, 37759012u, 4, &fv_live_5_02402824, reinterpret_cast<FvPinned>(&fv_live_5_02402824_p)},
    {5, 1, 37759028u, 5, &fv_live_5_02402834, reinterpret_cast<FvPinned>(&fv_live_5_02402834_p)},
    {5, 1, 37759048u, 4, &fv_live_5_02402848, reinterpret_cast<FvPinned>(&fv_live_5_02402848_p)},
    {6, 0, 37761024u, 3, &fv_loc_6_02403000, reinterpret_cast<FvPinned>(&fv_loc_6_02403000_p)},
    {6, 0, 37761036u, 4, &fv_loc_6_0240300C, reinterpret_cast<FvPinned>(&fv_loc_6_0240300C_p)},
    {6, 0, 37761052u, 5, &fv_loc_6_0240301C, reinterpret_cast<FvPinned>(&fv_loc_6_0240301C_p)},
    {6, 0, 37761072u, 2, &fv_loc_6_02403030, reinterpret_cast<FvPinned>(&fv_loc_6_02403030_p)},
    {6, 0, 37761080u, 7, &fv_loc_6_02403038, reinterpret_cast<FvPinned>(&fv_loc_6_02403038_p)},
    {6, 0, 37761108u, 4, &fv_loc_6_02403054, reinterpret_cast<FvPinned>(&fv_loc_6_02403054_p)},
    {6, 1, 37761024u, 3, &fv_live_6_02403000, reinterpret_cast<FvPinned>(&fv_live_6_02403000_p)},
    {6, 1, 37761036u, 4, &fv_live_6_0240300C, reinterpret_cast<FvPinned>(&fv_live_6_0240300C_p)},
    {6, 1, 37761052u, 5, &fv_live_6_0240301C, reinterpret_cast<FvPinned>(&fv_live_6_0240301C_p)},
    {6, 1, 37761072u, 2, &fv_live_6_02403030, reinterpret_cast<FvPinned>(&fv_live_6_02403030_p)},
    {6, 1, 37761080u, 7, &fv_live_6_02403038, reinterpret_cast<FvPinned>(&fv_live_6_02403038_p)},
    {6, 1, 37761108u, 4, &fv_live_6_02403054, reinterpret_cast<FvPinned>(&fv_live_6_02403054_p)},
    {7, 0, 37763072u, 3, &fv_loc_7_02403800, reinterpret_cast<FvPinned>(&fv_loc_7_02403800_p)},
    {7, 0, 37763084u, 6, &fv_loc_7_0240380C, reinterpret_cast<FvPinned>(&fv_loc_7_0240380C_p)},
    {7, 0, 37763108u, 7, &fv_loc_7_02403824, reinterpret_cast<FvPinned>(&fv_loc_7_02403824_p)},
    {7, 0, 37763136u, 8, &fv_loc_7_02403840, reinterpret_cast<FvPinned>(&fv_loc_7_02403840_p)},
    {7, 0, 37763168u, 6, &fv_loc_7_02403860, reinterpret_cast<FvPinned>(&fv_loc_7_02403860_p)},
    {7, 0, 37763192u, 8, &fv_loc_7_02403878, reinterpret_cast<FvPinned>(&fv_loc_7_02403878_p)},
    {7, 0, 37763224u, 6, &fv_loc_7_02403898, reinterpret_cast<FvPinned>(&fv_loc_7_02403898_p)},
    {7, 1, 37763072u, 3, &fv_live_7_02403800, reinterpret_cast<FvPinned>(&fv_live_7_02403800_p)},
    {7, 1, 37763084u, 6, &fv_live_7_0240380C, reinterpret_cast<FvPinned>(&fv_live_7_0240380C_p)},
    {7, 1, 37763108u, 7, &fv_live_7_02403824, reinterpret_cast<FvPinned>(&fv_live_7_02403824_p)},
    {7, 1, 37763136u, 8, &fv_live_7_02403840, reinterpret_cast<FvPinned>(&fv_live_7_02403840_p)},
    {7, 1, 37763168u, 6, &fv_live_7_02403860, reinterpret_cast<FvPinned>(&fv_live_7_02403860_p)},
    {7, 1, 37763192u, 8, &fv_live_7_02403878, reinterpret_cast<FvPinned>(&fv_live_7_02403878_p)},
    {7, 1, 37763224u, 6, &fv_live_7_02403898, reinterpret_cast<FvPinned>(&fv_live_7_02403898_p)},
    {7, 2, 37763072u, 3, &fv_mut_7_02403800, reinterpret_cast<FvPinned>(&fv_mut_7_02403800_p)},
    {7, 2, 37763084u, 6, &fv_mut_7_0240380C, reinterpret_cast<FvPinned>(&fv_mut_7_0240380C_p)},
    {7, 2, 37763108u, 7, &fv_mut_7_02403824, reinterpret_cast<FvPinned>(&fv_mut_7_02403824_p)},
    {7, 2, 37763136u, 8, &fv_mut_7_02403840, reinterpret_cast<FvPinned>(&fv_mut_7_02403840_p)},
    {7, 2, 37763168u, 6, &fv_mut_7_02403860, reinterpret_cast<FvPinned>(&fv_mut_7_02403860_p)},
    {7, 2, 37763192u, 8, &fv_mut_7_02403878, reinterpret_cast<FvPinned>(&fv_mut_7_02403878_p)},
    {7, 2, 37763224u, 6, &fv_mut_7_02403898, reinterpret_cast<FvPinned>(&fv_mut_7_02403898_p)},
    {8, 0, 37765120u, 5, &fv_loc_8_02404000, reinterpret_cast<FvPinned>(&fv_loc_8_02404000_p)},
    {8, 0, 37765140u, 5, &fv_loc_8_02404014, reinterpret_cast<FvPinned>(&fv_loc_8_02404014_p)},
    {8, 0, 37765160u, 5, &fv_loc_8_02404028, reinterpret_cast<FvPinned>(&fv_loc_8_02404028_p)},
    {8, 0, 37765180u, 6, &fv_loc_8_0240403C, reinterpret_cast<FvPinned>(&fv_loc_8_0240403C_p)},
    {8, 0, 37765204u, 6, &fv_loc_8_02404054, reinterpret_cast<FvPinned>(&fv_loc_8_02404054_p)},
    {8, 0, 37765228u, 7, &fv_loc_8_0240406C, reinterpret_cast<FvPinned>(&fv_loc_8_0240406C_p)},
    {8, 0, 37765256u, 3, &fv_loc_8_02404088, reinterpret_cast<FvPinned>(&fv_loc_8_02404088_p)},
    {8, 1, 37765120u, 5, &fv_live_8_02404000, reinterpret_cast<FvPinned>(&fv_live_8_02404000_p)},
    {8, 1, 37765140u, 5, &fv_live_8_02404014, reinterpret_cast<FvPinned>(&fv_live_8_02404014_p)},
    {8, 1, 37765160u, 5, &fv_live_8_02404028, reinterpret_cast<FvPinned>(&fv_live_8_02404028_p)},
    {8, 1, 37765180u, 6, &fv_live_8_0240403C, reinterpret_cast<FvPinned>(&fv_live_8_0240403C_p)},
    {8, 1, 37765204u, 6, &fv_live_8_02404054, reinterpret_cast<FvPinned>(&fv_live_8_02404054_p)},
    {8, 1, 37765228u, 7, &fv_live_8_0240406C, reinterpret_cast<FvPinned>(&fv_live_8_0240406C_p)},
    {8, 1, 37765256u, 3, &fv_live_8_02404088, reinterpret_cast<FvPinned>(&fv_live_8_02404088_p)},
    {8, 2, 37765120u, 5, &fv_mut_8_02404000, reinterpret_cast<FvPinned>(&fv_mut_8_02404000_p)},
    {8, 2, 37765140u, 5, &fv_mut_8_02404014, reinterpret_cast<FvPinned>(&fv_mut_8_02404014_p)},
    {8, 2, 37765160u, 5, &fv_mut_8_02404028, reinterpret_cast<FvPinned>(&fv_mut_8_02404028_p)},
    {8, 2, 37765180u, 6, &fv_mut_8_0240403C, reinterpret_cast<FvPinned>(&fv_mut_8_0240403C_p)},
    {8, 2, 37765204u, 6, &fv_mut_8_02404054, reinterpret_cast<FvPinned>(&fv_mut_8_02404054_p)},
    {8, 2, 37765228u, 7, &fv_mut_8_0240406C, reinterpret_cast<FvPinned>(&fv_mut_8_0240406C_p)},
    {8, 2, 37765256u, 3, &fv_mut_8_02404088, reinterpret_cast<FvPinned>(&fv_mut_8_02404088_p)},
    {9, 0, 37767168u, 3, &fv_loc_9_02404800, reinterpret_cast<FvPinned>(&fv_loc_9_02404800_p)},
    {9, 0, 37767180u, 7, &fv_loc_9_0240480C, reinterpret_cast<FvPinned>(&fv_loc_9_0240480C_p)},
    {9, 0, 37767208u, 4, &fv_loc_9_02404828, reinterpret_cast<FvPinned>(&fv_loc_9_02404828_p)},
    {9, 0, 37767224u, 6, &fv_loc_9_02404838, reinterpret_cast<FvPinned>(&fv_loc_9_02404838_p)},
    {9, 1, 37767168u, 3, &fv_live_9_02404800, reinterpret_cast<FvPinned>(&fv_live_9_02404800_p)},
    {9, 1, 37767180u, 7, &fv_live_9_0240480C, reinterpret_cast<FvPinned>(&fv_live_9_0240480C_p)},
    {9, 1, 37767208u, 4, &fv_live_9_02404828, reinterpret_cast<FvPinned>(&fv_live_9_02404828_p)},
    {9, 1, 37767224u, 6, &fv_live_9_02404838, reinterpret_cast<FvPinned>(&fv_live_9_02404838_p)},
    {9, 2, 37767168u, 3, &fv_mut_9_02404800, reinterpret_cast<FvPinned>(&fv_mut_9_02404800_p)},
    {9, 2, 37767180u, 7, &fv_mut_9_0240480C, reinterpret_cast<FvPinned>(&fv_mut_9_0240480C_p)},
    {9, 2, 37767208u, 4, &fv_mut_9_02404828, reinterpret_cast<FvPinned>(&fv_mut_9_02404828_p)},
    {9, 2, 37767224u, 6, &fv_mut_9_02404838, reinterpret_cast<FvPinned>(&fv_mut_9_02404838_p)},
    {10, 0, 37769216u, 6, &fv_loc_10_02405000, reinterpret_cast<FvPinned>(&fv_loc_10_02405000_p)},
    {10, 0, 37769240u, 6, &fv_loc_10_02405018, reinterpret_cast<FvPinned>(&fv_loc_10_02405018_p)},
    {10, 0, 37769264u, 7, &fv_loc_10_02405030, reinterpret_cast<FvPinned>(&fv_loc_10_02405030_p)},
    {10, 0, 37769292u, 7, &fv_loc_10_0240504C, reinterpret_cast<FvPinned>(&fv_loc_10_0240504C_p)},
    {10, 0, 37769320u, 5, &fv_loc_10_02405068, reinterpret_cast<FvPinned>(&fv_loc_10_02405068_p)},
    {10, 0, 37769340u, 4, &fv_loc_10_0240507C, reinterpret_cast<FvPinned>(&fv_loc_10_0240507C_p)},
    {10, 1, 37769216u, 6, &fv_live_10_02405000, reinterpret_cast<FvPinned>(&fv_live_10_02405000_p)},
    {10, 1, 37769240u, 6, &fv_live_10_02405018, reinterpret_cast<FvPinned>(&fv_live_10_02405018_p)},
    {10, 1, 37769264u, 7, &fv_live_10_02405030, reinterpret_cast<FvPinned>(&fv_live_10_02405030_p)},
    {10, 1, 37769292u, 7, &fv_live_10_0240504C, reinterpret_cast<FvPinned>(&fv_live_10_0240504C_p)},
    {10, 1, 37769320u, 5, &fv_live_10_02405068, reinterpret_cast<FvPinned>(&fv_live_10_02405068_p)},
    {10, 1, 37769340u, 4, &fv_live_10_0240507C, reinterpret_cast<FvPinned>(&fv_live_10_0240507C_p)},
    {11, 0, 37771264u, 7, &fv_loc_11_02405800, reinterpret_cast<FvPinned>(&fv_loc_11_02405800_p)},
    {11, 0, 37771292u, 8, &fv_loc_11_0240581C, reinterpret_cast<FvPinned>(&fv_loc_11_0240581C_p)},
    {11, 0, 37771324u, 5, &fv_loc_11_0240583C, reinterpret_cast<FvPinned>(&fv_loc_11_0240583C_p)},
    {11, 0, 37771344u, 8, &fv_loc_11_02405850, reinterpret_cast<FvPinned>(&fv_loc_11_02405850_p)},
    {11, 0, 37771376u, 3, &fv_loc_11_02405870, reinterpret_cast<FvPinned>(&fv_loc_11_02405870_p)},
    {11, 0, 37771388u, 6, &fv_loc_11_0240587C, reinterpret_cast<FvPinned>(&fv_loc_11_0240587C_p)},
    {11, 0, 37771412u, 6, &fv_loc_11_02405894, reinterpret_cast<FvPinned>(&fv_loc_11_02405894_p)},
    {11, 1, 37771264u, 7, &fv_live_11_02405800, reinterpret_cast<FvPinned>(&fv_live_11_02405800_p)},
    {11, 1, 37771292u, 8, &fv_live_11_0240581C, reinterpret_cast<FvPinned>(&fv_live_11_0240581C_p)},
    {11, 1, 37771324u, 5, &fv_live_11_0240583C, reinterpret_cast<FvPinned>(&fv_live_11_0240583C_p)},
    {11, 1, 37771344u, 8, &fv_live_11_02405850, reinterpret_cast<FvPinned>(&fv_live_11_02405850_p)},
    {11, 1, 37771376u, 3, &fv_live_11_02405870, reinterpret_cast<FvPinned>(&fv_live_11_02405870_p)},
    {11, 1, 37771388u, 6, &fv_live_11_0240587C, reinterpret_cast<FvPinned>(&fv_live_11_0240587C_p)},
    {11, 1, 37771412u, 6, &fv_live_11_02405894, reinterpret_cast<FvPinned>(&fv_live_11_02405894_p)},
    {11, 2, 37771264u, 7, &fv_mut_11_02405800, reinterpret_cast<FvPinned>(&fv_mut_11_02405800_p)},
    {11, 2, 37771292u, 8, &fv_mut_11_0240581C, reinterpret_cast<FvPinned>(&fv_mut_11_0240581C_p)},
    {11, 2, 37771324u, 5, &fv_mut_11_0240583C, reinterpret_cast<FvPinned>(&fv_mut_11_0240583C_p)},
    {11, 2, 37771344u, 8, &fv_mut_11_02405850, reinterpret_cast<FvPinned>(&fv_mut_11_02405850_p)},
    {11, 2, 37771376u, 3, &fv_mut_11_02405870, reinterpret_cast<FvPinned>(&fv_mut_11_02405870_p)},
    {11, 2, 37771388u, 6, &fv_mut_11_0240587C, reinterpret_cast<FvPinned>(&fv_mut_11_0240587C_p)},
    {11, 2, 37771412u, 6, &fv_mut_11_02405894, reinterpret_cast<FvPinned>(&fv_mut_11_02405894_p)},
    {12, 0, 37773312u, 5, &fv_loc_12_02406000, reinterpret_cast<FvPinned>(&fv_loc_12_02406000_p)},
    {12, 0, 37773332u, 8, &fv_loc_12_02406014, reinterpret_cast<FvPinned>(&fv_loc_12_02406014_p)},
    {12, 0, 37773364u, 6, &fv_loc_12_02406034, reinterpret_cast<FvPinned>(&fv_loc_12_02406034_p)},
    {12, 0, 37773388u, 3, &fv_loc_12_0240604C, reinterpret_cast<FvPinned>(&fv_loc_12_0240604C_p)},
    {12, 1, 37773312u, 5, &fv_live_12_02406000, reinterpret_cast<FvPinned>(&fv_live_12_02406000_p)},
    {12, 1, 37773332u, 8, &fv_live_12_02406014, reinterpret_cast<FvPinned>(&fv_live_12_02406014_p)},
    {12, 1, 37773364u, 6, &fv_live_12_02406034, reinterpret_cast<FvPinned>(&fv_live_12_02406034_p)},
    {12, 1, 37773388u, 3, &fv_live_12_0240604C, reinterpret_cast<FvPinned>(&fv_live_12_0240604C_p)},
    {13, 0, 37775360u, 7, &fv_loc_13_02406800, reinterpret_cast<FvPinned>(&fv_loc_13_02406800_p)},
    {13, 0, 37775388u, 6, &fv_loc_13_0240681C, reinterpret_cast<FvPinned>(&fv_loc_13_0240681C_p)},
    {13, 0, 37775412u, 8, &fv_loc_13_02406834, reinterpret_cast<FvPinned>(&fv_loc_13_02406834_p)},
    {13, 0, 37775444u, 8, &fv_loc_13_02406854, reinterpret_cast<FvPinned>(&fv_loc_13_02406854_p)},
    {13, 0, 37775476u, 5, &fv_loc_13_02406874, reinterpret_cast<FvPinned>(&fv_loc_13_02406874_p)},
    {13, 0, 37775496u, 2, &fv_loc_13_02406888, reinterpret_cast<FvPinned>(&fv_loc_13_02406888_p)},
    {13, 0, 37775504u, 3, &fv_loc_13_02406890, reinterpret_cast<FvPinned>(&fv_loc_13_02406890_p)},
    {13, 1, 37775360u, 7, &fv_live_13_02406800, reinterpret_cast<FvPinned>(&fv_live_13_02406800_p)},
    {13, 1, 37775388u, 6, &fv_live_13_0240681C, reinterpret_cast<FvPinned>(&fv_live_13_0240681C_p)},
    {13, 1, 37775412u, 8, &fv_live_13_02406834, reinterpret_cast<FvPinned>(&fv_live_13_02406834_p)},
    {13, 1, 37775444u, 8, &fv_live_13_02406854, reinterpret_cast<FvPinned>(&fv_live_13_02406854_p)},
    {13, 1, 37775476u, 5, &fv_live_13_02406874, reinterpret_cast<FvPinned>(&fv_live_13_02406874_p)},
    {13, 1, 37775496u, 2, &fv_live_13_02406888, reinterpret_cast<FvPinned>(&fv_live_13_02406888_p)},
    {13, 1, 37775504u, 3, &fv_live_13_02406890, reinterpret_cast<FvPinned>(&fv_live_13_02406890_p)},
    {14, 0, 37777408u, 3, &fv_loc_14_02407000, reinterpret_cast<FvPinned>(&fv_loc_14_02407000_p)},
    {14, 0, 37777420u, 9, &fv_loc_14_0240700C, reinterpret_cast<FvPinned>(&fv_loc_14_0240700C_p)},
    {14, 0, 37777456u, 3, &fv_loc_14_02407030, reinterpret_cast<FvPinned>(&fv_loc_14_02407030_p)},
    {14, 0, 37777468u, 6, &fv_loc_14_0240703C, reinterpret_cast<FvPinned>(&fv_loc_14_0240703C_p)},
    {14, 0, 37777492u, 7, &fv_loc_14_02407054, reinterpret_cast<FvPinned>(&fv_loc_14_02407054_p)},
    {14, 0, 37777520u, 3, &fv_loc_14_02407070, reinterpret_cast<FvPinned>(&fv_loc_14_02407070_p)},
    {14, 0, 37777532u, 6, &fv_loc_14_0240707C, reinterpret_cast<FvPinned>(&fv_loc_14_0240707C_p)},
    {14, 1, 37777408u, 3, &fv_live_14_02407000, reinterpret_cast<FvPinned>(&fv_live_14_02407000_p)},
    {14, 1, 37777420u, 9, &fv_live_14_0240700C, reinterpret_cast<FvPinned>(&fv_live_14_0240700C_p)},
    {14, 1, 37777456u, 3, &fv_live_14_02407030, reinterpret_cast<FvPinned>(&fv_live_14_02407030_p)},
    {14, 1, 37777468u, 6, &fv_live_14_0240703C, reinterpret_cast<FvPinned>(&fv_live_14_0240703C_p)},
    {14, 1, 37777492u, 7, &fv_live_14_02407054, reinterpret_cast<FvPinned>(&fv_live_14_02407054_p)},
    {14, 1, 37777520u, 3, &fv_live_14_02407070, reinterpret_cast<FvPinned>(&fv_live_14_02407070_p)},
    {14, 1, 37777532u, 6, &fv_live_14_0240707C, reinterpret_cast<FvPinned>(&fv_live_14_0240707C_p)},
    {15, 0, 37779456u, 4, &fv_loc_15_02407800, reinterpret_cast<FvPinned>(&fv_loc_15_02407800_p)},
    {15, 0, 37779472u, 5, &fv_loc_15_02407810, reinterpret_cast<FvPinned>(&fv_loc_15_02407810_p)},
    {15, 0, 37779492u, 7, &fv_loc_15_02407824, reinterpret_cast<FvPinned>(&fv_loc_15_02407824_p)},
    {15, 0, 37779520u, 3, &fv_loc_15_02407840, reinterpret_cast<FvPinned>(&fv_loc_15_02407840_p)},
    {15, 0, 37779532u, 8, &fv_loc_15_0240784C, reinterpret_cast<FvPinned>(&fv_loc_15_0240784C_p)},
    {15, 0, 37779564u, 4, &fv_loc_15_0240786C, reinterpret_cast<FvPinned>(&fv_loc_15_0240786C_p)},
    {15, 1, 37779456u, 4, &fv_live_15_02407800, reinterpret_cast<FvPinned>(&fv_live_15_02407800_p)},
    {15, 1, 37779472u, 5, &fv_live_15_02407810, reinterpret_cast<FvPinned>(&fv_live_15_02407810_p)},
    {15, 1, 37779492u, 7, &fv_live_15_02407824, reinterpret_cast<FvPinned>(&fv_live_15_02407824_p)},
    {15, 1, 37779520u, 3, &fv_live_15_02407840, reinterpret_cast<FvPinned>(&fv_live_15_02407840_p)},
    {15, 1, 37779532u, 8, &fv_live_15_0240784C, reinterpret_cast<FvPinned>(&fv_live_15_0240784C_p)},
    {15, 1, 37779564u, 4, &fv_live_15_0240786C, reinterpret_cast<FvPinned>(&fv_live_15_0240786C_p)},
    {15, 2, 37779456u, 4, &fv_mut_15_02407800, reinterpret_cast<FvPinned>(&fv_mut_15_02407800_p)},
    {15, 2, 37779472u, 5, &fv_mut_15_02407810, reinterpret_cast<FvPinned>(&fv_mut_15_02407810_p)},
    {15, 2, 37779492u, 7, &fv_mut_15_02407824, reinterpret_cast<FvPinned>(&fv_mut_15_02407824_p)},
    {15, 2, 37779520u, 3, &fv_mut_15_02407840, reinterpret_cast<FvPinned>(&fv_mut_15_02407840_p)},
    {15, 2, 37779532u, 8, &fv_mut_15_0240784C, reinterpret_cast<FvPinned>(&fv_mut_15_0240784C_p)},
    {15, 2, 37779564u, 4, &fv_mut_15_0240786C, reinterpret_cast<FvPinned>(&fv_mut_15_0240786C_p)},
};
extern const unsigned fv_blocks_size = 223;
