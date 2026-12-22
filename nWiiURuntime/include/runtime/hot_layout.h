#pragma once

// hotcold (2026-12-22): hot/cold layout of recompiled code. docs/hot-layout.md.
//
// NWII_HOT_LAYOUT (build macro, default 0; set for the shard objects by the
// program.cmake of an export generated with `nwiiu-recompile --hot-layout`):
//   - guest memory accessors are one inline arena test; every other case is
//     a call into a cold out-of-line function (memory.h);
//   - the chain guard's patch test is a predicted-not-taken cold call
//     (block_chain.h).
// The compiler then lays the hot path of a block out as one straight run and
// moves the miss code behind it (GCC: into .text.unlikely as <block>.cold).
// Behaviour is identical with the macro on or off.
//
// NWII_HOT_BLOCK marks the blocks named by `nwiiu-recompile --hot-order`
// (blocks a profile saw running). GCC/ELF: attribute hot = section .text.hot,
// which the default linker scripts keep together. Mach-O: no attribute; the
// export carries hot_order.txt for `ld -order_file` (a relink, no recompile).
#ifndef NWII_HOT_LAYOUT
#define NWII_HOT_LAYOUT 0
#endif
#if NWII_HOT_LAYOUT
#define NWII_HL_LIKELY(x) __builtin_expect(!!(x), 1)
#define NWII_HL_UNLIKELY(x) __builtin_expect(!!(x), 0)
#define NWII_HL_INLINE __attribute__((always_inline))
#else
#define NWII_HL_LIKELY(x) (x)
#define NWII_HL_UNLIKELY(x) (x)
#define NWII_HL_INLINE
#endif
#define NWII_HL_COLD __attribute__((cold, noinline))
#if defined(__GNUC__) && !defined(__clang__) && defined(__ELF__)
#define NWII_HOT_BLOCK __attribute__((hot))
#else
#define NWII_HOT_BLOCK
#endif
