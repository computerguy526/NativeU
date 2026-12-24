#pragma once
// nxa64s1: CPUContext offsets the direct-A64 function tier's emitted assembly
// uses (tools/wiiu_a64_emit.py --flavour nx reads the NUFN_OFF_* lines of this
// file; src/fn_tier.cpp static_asserts every value against offsetof).
// One "#define NUFN_OFF_<name> <decimal>" per line, nothing else on it.
#define NUFN_OFF_gpr 0
#define NUFN_OFF_fpr 128
#define NUFN_OFF_cr 640
#define NUFN_OFF_xer 648
#define NUFN_OFF_lr 652
#define NUFN_OFF_ctr 656
#define NUFN_OFF_pc 660
#define NUFN_OFF_fpscr 664
#define NUFN_OFF_gqr 860
#define NUFN_OFF_crv 936
#define NUFN_OFF_crso 1000
#define NUFN_OFF_budget 1008
#define NUFN_OFF_base 1016
#define NUFN_OFF_saved_sp 1024
#define NUFN_OFF_stack_limit 1032
#define NUFN_OFF_raw 1040
#define NUFN_OFF_reason 1044
