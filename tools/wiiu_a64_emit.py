#!/usr/bin/env python3
"""fablefn rev 2 experiment P2b: emit AArch64 assembly text (.S) for whole guest functions with a fixed register map.

Guest code in, GNU as text out (no encoder, no compiler). One symbol per guest function, `fn_XXXXXXXX`.

Fixed map (the same for every function, so tier-to-tier calls spill nothing):
  x29 = context, x28 = guest arena base, x27 = budget, x26 = guest LR, x25 = guest CTR,
  x0-x2 / x16 = scratch, x17 = CR field cache (one field, block local), x30 = host link,
  x3-x15 + x19-x24 = guest GPRs (the most used ones of the function set; the rest live in the context),
  q8-q15 + q18-q31 = guest FPRs as whole V registers (lane 0 = ps0, lane 1 = ps1; most used), v0-v7 / v16 / v17
  = FP scratch. x18 is never touched (macOS platform reg). Nonvolatile guest GPRs prefer x19-x24.
CR fields: one 64-bit value per field in the context, compared form (V = (s64)a - (s64)b): EQ <=> (u32)V == 0,
LT <=> bit 63, GT <=> (s64)V > 0; SO per field in a byte (0 = XER.SO, 1 = clear, 2 = set). Natively written
fields are stored only when live (intra-function backward liveness; calls, helpers and exits use every field).
A compare followed by its branch branches on the host flags. Fields a helper cannot express in this form
(unordered, LT+GT) raise ctx.raw and the native code leaves the tier after that helper.
Only the forms in NATIVE are emitted as A64. Every other form = store the instruction's inputs to the context,
call the interpreter step through a saving thunk, reload its outputs ("helper").
Budget = checkpoints at function entries and back-edge targets (subs + b.mi); an exhausted budget, a branch out of
the set, an indirect jump and a return to an unexpected guest pc flush the map and unwind to the bridge.

Counting: A64 instructions on each block's straight-line path (out-of-line exits not counted), per category; a call
to a guest function outside the 12 is counted as a tier call (the design closes the hot list under callees) while
the harness build bridges it to the C model; imports go through an ABI bridge (store / reload the volatile guest
state plus every guest register held in a caller-saved host register; a full flush for context-switching imports).
Unit = guest instruction, lmw / stmw counted once per register.

usage: wiiu_a64_emit.py --text text.bin --funcs funcs.txt --functions ENTRY_HEX,... --out fn.S [--weights ...]
"""
import argparse
import bisect
import collections
import copy
import json
import os
import struct
import sys

T0 = 0x02000020

# ------------------------------------------------------------------------------------------------ context layout
CTX = dict(gpr=0, fpr=128, crv=640, crso=704, xer=712, lr=716, ctr=720, pc=724, budget=728, base=736, saved_sp=744,
           raw=752, fpscr=756, gqr=760, helper=792, extcall=800, reason=808, size=816)
SCR_RAW = "#define"  # (marker only)

# nxa64s1: flavour "nx" = the integrated NX tier (runtime/fn_tier.h): the real CPUContext layout
# (runtime/fn_tier_layout.h), exact per-block instruction budget, fault-table entries for every guest access,
# raw-CR aware reads, C helper / import thunks with status returns, one shared exit. "harness" = the P2b probe.
FLAVOUR = {"name": "harness", "macho": False}
CTX_HARNESS = dict(CTX)
LAYOUT_H = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "nWiiURuntime", "include", "runtime",
                        "fn_tier_layout.h")
REASON_NX = {"returned": 0, "budget": 1, "discard": 2, "leave": 3, "fault": 4, "raw": 5, "stack": 6, "helper": 7,
             "ext": 8}


def read_layout(path=LAYOUT_H):
    out = {}
    for line in open(path):
        p = line.split()
        if len(p) == 3 and p[0] == "#define" and p[1].startswith("NUFN_OFF_"):
            out[p[1][len("NUFN_OFF_"):]] = int(p[2])
    return out


def set_flavour(name, macho=False, layout_path=None):
    FLAVOUR["name"], FLAVOUR["macho"] = name, macho
    CTX.clear()
    CTX.update(CTX_HARNESS)
    if name == "nx":
        CTX.update(read_layout(layout_path or LAYOUT_H))


def NX():
    return FLAVOUR["name"] == "nx"


def L(name):
    """assembler-local label (ELF: .Lx, Mach-O: Lx)."""
    return ("L" if FLAVOUR["macho"] else ".L") + name


def csym(name):
    """symbol shared with C."""
    return ("_" if FLAVOUR["macho"] else "") + name


def fsym(entry):
    return ("nufn_%08X" if NX() else "fn_%08X") % entry

GPR_HOSTS = [19, 20, 21, 22, 23, 24, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15]
FPR_HOSTS = [8, 9, 10, 11, 12, 13, 14, 15] + list(range(18, 32))
CALLER_SAVED_GPR_HOSTS = [h for h in GPR_HOSTS if h < 16]
HELPER_BODY_EST = 20     # A64 of the interpreter step itself (estimate; the thunk is counted exactly)
ICALL_A64 = 14           # indirect call to a tier function: 2-level page lookup (6) + blr + return check (4) + LR (2) + slack
ABI_VOLATILE_GPR = {0, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}
FULL_BRIDGE_IMPORTS = __import__("re").compile(r"jmp|Context|SwitchStack|Exit|Fiber", __import__("re").I)
# controls for the harness (must-differ): deliberate emitter bugs, NXA_MUTATE=<name>
MUTATE = os.environ.get("NXA_MUTATE", "")
TIER_CALL_A64 = 7        # mov LR (2) + bl (1) + return check (4): a call to a tier function in the closed set


# ------------------------------------------------------------------------------------------------ decoder
def sx16(v):
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def sx(v, bits):
    v &= (1 << bits) - 1
    return v - (1 << bits) if v & (1 << (bits - 1)) else v


class Ins:
    __slots__ = ("pc", "w", "op", "f", "gr", "gw", "fr", "fw", "lr_r", "lr_w", "ctr_r", "ctr_w", "crr", "crw",
                 "ca_r", "ca_w", "units", "native", "kind", "target", "mem")

    def __init__(self, pc, w):
        self.pc, self.w = pc, w
        self.op, self.f = "?", {}
        self.gr, self.gw, self.fr, self.fw = [], [], [], []
        self.lr_r = self.lr_w = self.ctr_r = self.ctr_w = self.ca_r = self.ca_w = False
        self.crr, self.crw = set(), set()
        self.units, self.native, self.kind, self.target, self.mem = 1, False, "op", None, None

    def __repr__(self):
        return "%08X %s %s" % (self.pc, self.op, self.f)


D_LOADS = {32: ("lwz", 4, 0), 33: ("lwzu", 4, 1), 34: ("lbz", 1, 0), 35: ("lbzu", 1, 1), 40: ("lhz", 2, 0),
           41: ("lhzu", 2, 1), 42: ("lha", -2, 0), 43: ("lhau", -2, 1)}
D_STORES = {36: ("stw", 4, 0), 37: ("stwu", 4, 1), 38: ("stb", 1, 0), 39: ("stbu", 1, 1), 44: ("sth", 2, 0),
            45: ("sthu", 2, 1)}
D_FLOADS = {48: ("lfs", 4, 0), 49: ("lfsu", 4, 1), 50: ("lfd", 8, 0), 51: ("lfdu", 8, 1)}
D_FSTORES = {52: ("stfs", 4, 0), 53: ("stfsu", 4, 1), 54: ("stfd", 8, 0), 55: ("stfdu", 8, 1)}
X_LOADS = {23: ("lwzx", 4, 0), 55: ("lwzux", 4, 1), 87: ("lbzx", 1, 0), 119: ("lbzux", 1, 1), 279: ("lhzx", 2, 0),
           311: ("lhzux", 2, 1), 343: ("lhax", -2, 0), 375: ("lhaux", -2, 1), 534: ("lwbrx", 4, 0)}
X_STORES = {151: ("stwx", 4, 0), 183: ("stwux", 4, 1), 215: ("stbx", 1, 0), 247: ("stbux", 1, 1), 407: ("sthx", 2, 0),
            439: ("sthux", 2, 1), 662: ("stwbrx", 4, 0)}
X_FLOADS = {535: ("lfsx", 4, 0), 567: ("lfsux", 4, 1), 599: ("lfdx", 8, 0), 631: ("lfdux", 8, 1)}
X_FSTORES = {663: ("stfsx", 4, 0), 695: ("stfsux", 4, 1), 727: ("stfdx", 8, 0), 759: ("stfdux", 8, 1)}
XO_ARITH = {266: "add", 40: "subf", 104: "neg", 235: "mullw", 75: "mulhw", 11: "mulhwu", 491: "divw", 459: "divwu",
            10: "addc", 8: "subfc", 138: "adde", 136: "subfe", 202: "addze", 200: "subfze", 234: "addme", 232: "subfme"}
X_LOGIC = {28: "and", 60: "andc", 444: "or", 412: "orc", 316: "xor", 124: "nor", 476: "nand", 284: "eqv", 24: "slw",
           536: "srw", 792: "sraw"}
FP59 = {18: "fdivs", 20: "fsubs", 21: "fadds", 24: "fres", 25: "fmuls", 28: "fmsubs", 29: "fmadds", 30: "fnmsubs",
        31: "fnmadds"}
FP63A = {18: "fdiv", 20: "fsub", 21: "fadd", 23: "fsel", 25: "fmul", 26: "frsqrte", 28: "fmsub", 29: "fmadd",
         30: "fnmsub", 31: "fnmadd"}
FP63X = {0: "fcmpu", 32: "fcmpo", 12: "frsp", 14: "fctiw", 15: "fctiwz", 40: "fneg", 72: "fmr", 136: "fnabs",
         264: "fabs", 583: "mffs", 711: "mtfsf", 38: "mtfsb1", 70: "mtfsb0", 134: "mtfsfi", 64: "mcrfs"}

NATIVE = {
    "addi", "addis", "add", "subf", "neg", "mullw", "mulhw", "mulhwu", "divw", "divwu", "mulli",
    "addic", "subfic", "adde", "subfe", "addze", "addc", "subfc", "srawi",
    "and", "andc", "or", "orc", "xor", "nor", "nand", "eqv", "slw", "srw", "andi.", "andis.", "ori", "oris", "xori",
    "xoris", "rlwinm", "rlwimi", "rlwnm", "extsb", "extsh", "cntlzw",
    "cmp", "cmpl", "cmpi", "cmpli",
    "b", "bc", "bclr", "bcctr",
    "mflr", "mtlr", "mfctr", "mtctr",
    "lwz", "lwzu", "lbz", "lbzu", "lhz", "lhzu", "lha", "lhau", "stw", "stwu", "stb", "stbu", "sth", "sthu",
    "lwzx", "lwzux", "lbzx", "lbzux", "lhzx", "lhzux", "lhax", "lhaux", "lwbrx",
    "stwx", "stwux", "stbx", "stbux", "sthx", "sthux", "stwbrx",
    "lmw", "stmw",
    "lfs", "lfsu", "lfd", "lfdu", "stfs", "stfsu", "stfd", "stfdu", "lfsx", "lfsux", "lfdx", "lfdux",
    "stfsx", "stfsux", "stfdx", "stfdux",
    "fadd", "fsub", "fmul", "fdiv", "fadds", "fsubs", "fmuls", "fdivs", "fmadd", "fmsub", "fnmadd", "fnmsub",
    "fmadds", "fmsubs", "fnmadds", "fnmsubs", "fmr", "fneg", "fabs", "fnabs", "frsp", "fcmpu",
    "fsel", "fctiw", "fctiwz", "frsqrte", "stfiwx",
    "sync", "isync", "eieio", "dcbt", "dcbst", "dcbf", "icbi", "nop",
}



PS10 = {0: "ps_cmpu0", 32: "ps_cmpo0", 64: "ps_cmpu1", 96: "ps_cmpo1", 40: "ps_neg", 72: "ps_mr", 136: "ps_nabs",
        264: "ps_abs", 528: "ps_merge00", 560: "ps_merge01", 592: "ps_merge10", 624: "ps_merge11"}
PS5 = {10: "ps_sum0", 11: "ps_sum1", 12: "ps_muls0", 13: "ps_muls1", 14: "ps_madds0", 15: "ps_madds1", 18: "ps_div",
       20: "ps_sub", 21: "ps_add", 23: "ps_sel", 24: "ps_res", 25: "ps_mul", 26: "ps_rsqrte", 28: "ps_msub",
       29: "ps_madd", 30: "ps_nmsub", 31: "ps_nmadd"}
PS_NATIVE = {"ps_neg", "ps_mr", "ps_nabs", "ps_abs", "ps_merge00", "ps_merge01", "ps_merge10", "ps_merge11",
             "ps_sum0", "ps_sum1", "ps_muls0", "ps_muls1", "ps_madds0", "ps_madds1", "ps_div", "ps_sub", "ps_add",
             "ps_sel", "ps_mul", "ps_msub", "ps_madd", "ps_nmsub", "ps_nmadd", "psq_l", "psq_lu", "psq_st", "psq_stu"}


FP_OPS = PS_NATIVE | {"fadd", "fsub", "fmul", "fdiv", "fadds", "fsubs", "fmuls", "fdivs", "fmadd", "fmsub", "fnmadd", "fnmsub",
          "fmadds", "fmsubs", "fnmadds", "fnmsubs", "fmr", "fneg", "fabs", "fnabs", "frsp", "fcmpu",
          "fsel", "fctiw", "fctiwz", "frsqrte"}
# native forms with an out-of-line helper slow path that returns (x30 must be saved)
COLD_HELPER_OPS = ("frsqrte",)


# nxa64imp: the runtime does not patch R_PPC_REL24 / REL14 branches into guest memory; it keeps
# image.branch_overrides[source] = target (execution_image.cpp) and branches there. Calls to imports are the
# common case: the word encodes a link-time stub address that is not mapped at run time, the real target is the
# import's symbol value (0xC0xxxxxx). tools/wiiu_rpx_branch_overrides.py writes the rows (--branch-overrides).
BRANCH_OVERRIDES = {}


def set_branch_overrides(rows):
    BRANCH_OVERRIDES.clear()
    BRANCH_OVERRIDES.update(rows)


def load_branch_overrides(path):
    rows = {}
    if path:
        for l in open(path):
            p = l.split()
            if len(p) >= 2:
                rows[int(p[0], 16)] = int(p[1], 16)
    return rows


def decode(pc, w):
    i = Ins(pc, w)
    op = w >> 26
    rD, rA, rB = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    rc = w & 1
    f = i.f
    if op in (14, 15):
        i.op = "addi" if op == 14 else "addis"
        f.update(d=rD, a=rA, imm=sx16(w))
        i.gr = [rA] if rA else []
        i.gw = [rD]
    elif op in (12, 13):
        i.op = "addic"
        f.update(d=rD, a=rA, imm=sx16(w), rc=op == 13)
        i.gr, i.gw, i.ca_w = [rA], [rD], True
        if op == 13:
            i.crw = {0}
    elif op == 8:
        i.op = "subfic"
        f.update(d=rD, a=rA, imm=sx16(w))
        i.gr, i.gw, i.ca_w = [rA], [rD], True
    elif op == 7:
        i.op = "mulli"
        f.update(d=rD, a=rA, imm=sx16(w))
        i.gr, i.gw = [rA], [rD]
    elif op in (10, 11):
        i.op = "cmpli" if op == 10 else "cmpi"
        bf = rD >> 2
        f.update(bf=bf, a=rA, imm=(w & 0xFFFF) if op == 10 else sx16(w), l=(rD >> 0) & 1)
        i.gr, i.crw = [rA], {bf}
    elif op in (24, 25, 26, 27, 28, 29):
        i.op = {24: "ori", 25: "oris", 26: "xori", 27: "xoris", 28: "andi.", 29: "andis."}[op]
        f.update(a=rA, s=rD, imm=w & 0xFFFF)
        i.gr, i.gw = [rD], [rA]
        if op >= 28:
            i.crw = {0}
        if op == 24 and w == 0x60000000:
            i.op = "nop"
            i.gr, i.gw = [], []
    elif op in (20, 21, 23):
        i.op = {20: "rlwimi", 21: "rlwinm", 23: "rlwnm"}[op]
        f.update(a=rA, s=rD, sh=rB, mb=(w >> 6) & 31, me=(w >> 1) & 31, rc=rc, b=rB)
        i.gr = [rD] + ([rA] if op == 20 else []) + ([rB] if op == 23 else [])
        i.gw = [rA]
        if rc:
            i.crw = {0}
    elif op in D_LOADS or op in D_STORES or op in D_FLOADS or op in D_FSTORES:
        tab = D_LOADS if op in D_LOADS else D_STORES if op in D_STORES else D_FLOADS if op in D_FLOADS else D_FSTORES
        name, size, upd = tab[op]
        i.op = name
        f.update(t=rD, a=rA, d=sx16(w), size=size, upd=upd, idx=False)
        i.mem = "load" if tab in (D_LOADS, D_FLOADS) else "store"
        i.gr = [rA] if (rA or upd) else []
        if upd:
            i.gw = [rA]
        if tab is D_LOADS:
            i.gw = i.gw + [rD]
        elif tab is D_STORES:
            i.gr = i.gr + [rD]
        elif tab is D_FLOADS:
            i.fw = [rD]
        else:
            i.fr = [rD]
    elif op in (46, 47):
        i.op = "lmw" if op == 46 else "stmw"
        f.update(t=rD, a=rA, d=sx16(w))
        regs = list(range(rD, 32))
        i.units = len(regs)
        i.gr = ([rA] if rA else []) + (regs if op == 47 else [])
        i.gw = regs if op == 46 else []
        i.mem = "load" if op == 46 else "store"
    elif op == 18:
        aa, lk = (w >> 1) & 1, w & 1
        t = BRANCH_OVERRIDES.get(pc, (sx(w & 0x03FFFFFC, 26) + (0 if aa else pc)) & 0xFFFFFFFF)
        i.op, i.target = "b", t
        f.update(lk=lk)
        i.kind = "call" if lk else "jump"
        if lk:
            i.lr_w = True
    elif op == 16:
        bo, bi = rD, rA
        aa, lk = (w >> 1) & 1, w & 1
        t = BRANCH_OVERRIDES.get(pc, (sx16(w & 0xFFFC) + (0 if aa else pc)) & 0xFFFFFFFF)
        i.op, i.target = "bc", t
        f.update(bo=bo, bi=bi, lk=lk)
        i.kind = "call" if lk else "cond"
        if not (bo & 4):
            i.ctr_r = i.ctr_w = True
        if not (bo & 16):
            i.crr = {bi >> 2}
        if lk:
            i.lr_w = True
        if bo & 0x14 == 0x14 and not lk:
            i.kind = "jump"
    elif op == 19:
        xo = (w >> 1) & 0x3FF
        if xo in (16, 528):
            bo, bi, lk = rD, rA, w & 1
            i.op = "bclr" if xo == 16 else "bcctr"
            f.update(bo=bo, bi=bi, lk=lk)
            if xo == 16:
                i.lr_r = True
            else:
                i.ctr_r = True
            if not (bo & 4):
                i.ctr_r = i.ctr_w = True
            if not (bo & 16):
                i.crr = {bi >> 2}
            if lk:
                i.lr_w = True
                i.kind = "icall"
            else:
                i.kind = "ret" if xo == 16 else "ijump"
        elif xo == 150:
            i.op = "isync"
        else:
            i.op = {0: "mcrf", 33: "crnor", 129: "crandc", 193: "crxor", 225: "crnand", 257: "crand", 289: "creqv",
                    417: "crorc", 449: "cror", 50: "rfi"}.get(xo, "op19_%d" % xo)
            i.crr = {rA >> 2, rB >> 2} if xo else {rA >> 2}
            i.crw = {rD >> 2}
    elif op == 31:
        xo9, xo10 = (w >> 1) & 0x1FF, (w >> 1) & 0x3FF
        oe = (w >> 10) & 1
        if xo10 in (0, 32):
            i.op = "cmp" if xo10 == 0 else "cmpl"
            bf = rD >> 2
            f.update(bf=bf, a=rA, b=rB)
            i.gr, i.crw = [rA, rB], {bf}
        elif xo9 in XO_ARITH and xo10 not in X_LOGIC and xo10 not in X_LOADS and xo10 not in X_STORES:
            name = XO_ARITH[xo9]
            i.op = name + ("o" if oe else "")
            f.update(d=rD, a=rA, b=rB, rc=rc, oe=oe)
            unary = name in ("neg", "addze", "subfze", "addme", "subfme")
            i.gr = [rA] if unary else [rA, rB]
            i.gw = [rD]
            if name in ("addc", "subfc", "adde", "subfe", "addze", "subfze", "addme", "subfme"):
                i.ca_w = True
                i.ca_r = name not in ("addc", "subfc")
            if rc:
                i.crw = {0}
        elif xo10 in X_LOGIC:
            i.op = X_LOGIC[xo10]
            f.update(a=rA, s=rD, b=rB, rc=rc)
            i.gr, i.gw = [rD, rB], [rA]
            if xo10 == 792:
                i.ca_w = True
            if rc:
                i.crw = {0}
        elif xo10 == 824:
            i.op = "srawi"
            f.update(a=rA, s=rD, sh=rB, rc=rc)
            i.gr, i.gw, i.ca_w = [rD], [rA], True
            if rc:
                i.crw = {0}
        elif xo10 in (922, 954, 26):
            i.op = {922: "extsh", 954: "extsb", 26: "cntlzw"}[xo10]
            f.update(a=rA, s=rD, rc=rc)
            i.gr, i.gw = [rD], [rA]
            if rc:
                i.crw = {0}
        elif xo10 in X_LOADS or xo10 in X_STORES or xo10 in X_FLOADS or xo10 in X_FSTORES:
            tab = (X_LOADS if xo10 in X_LOADS else X_STORES if xo10 in X_STORES else
                   X_FLOADS if xo10 in X_FLOADS else X_FSTORES)
            name, size, upd = tab[xo10]
            i.op = name
            f.update(t=rD, a=rA, b=rB, size=size, upd=upd, idx=True)
            i.mem = "load" if tab in (X_LOADS, X_FLOADS) else "store"
            i.gr = ([rA] if (rA or upd) else []) + [rB]
            if upd:
                i.gw = [rA]
            if tab is X_LOADS:
                i.gw = i.gw + [rD]
            elif tab is X_STORES:
                i.gr = i.gr + [rD]
            elif tab is X_FLOADS:
                i.fw = [rD]
            else:
                i.fr = [rD]
        elif xo10 == 339 or xo10 == 467:
            spr = ((w >> 16) & 31) | (((w >> 11) & 31) << 5)
            mf = xo10 == 339
            if spr == 8:
                i.op = "mflr" if mf else "mtlr"
                i.lr_r, i.lr_w = mf, not mf
            elif spr == 9:
                i.op = "mfctr" if mf else "mtctr"
                i.ctr_r, i.ctr_w = mf, not mf
            else:
                i.op = ("mfspr" if mf else "mtspr")
            f.update(r=rD, spr=spr)
            if mf:
                i.gw = [rD]
            else:
                i.gr = [rD]
            if spr == 1:
                i.ca_r = i.ca_w = True
        elif xo10 in (598, 854):
            i.op = "sync" if xo10 == 598 else "eieio"
        elif xo10 in (278, 54, 86, 982, 246):
            i.op = {278: "dcbt", 54: "dcbst", 86: "dcbf", 982: "icbi", 246: "dcbtst"}[xo10]
        else:
            i.op = {19: "mfcr", 144: "mtcrf", 20: "lwarx", 150: "stwcx.", 1014: "dcbz", 371: "mftb", 4: "tw",
                    983: "stfiwx", 790: "lhbrx", 918: "sthbrx"}.get(xo10, "op31_%d" % xo10)
            if i.op in ("mfcr",):
                i.crr = set(range(8))
            if i.op in ("mtcrf", "stwcx."):
                i.crw = set(range(8)) if i.op == "mtcrf" else {0}
            # register lists, so the helper stores what the step reads and reloads what it writes
            ab = ([rA] if rA else []) + [rB]
            if i.op in ("mfcr", "mftb"):
                i.gw = [rD]
            elif i.op == "mtcrf":
                i.gr = [rD]
            elif i.op in ("lwarx", "lhbrx"):
                i.gr, i.gw = ab, [rD]
            elif i.op in ("stwcx.", "sthbrx"):
                i.gr = [rD] + ab
            elif i.op == "stfiwx":
                i.gr, i.fr = ab, [rD]
                f.update(t=rD, a=rA, b=rB, size=4, upd=0, idx=True)
                i.mem = "store"
            elif i.op in ("dcbz", "tw"):
                i.gr = ab if i.op == "dcbz" else [rA, rB]
    elif op == 59:
        xo = (w >> 1) & 31
        i.op = FP59.get(xo, "op59_%d" % xo)
        f.update(d=rD, a=rA, b=rB, c=(w >> 6) & 31, rc=rc)
        if xo in (21, 20, 18):
            i.fr = [rA, rB]
        elif xo == 25:
            i.fr = [rA, f["c"]]
        elif xo in (28, 29, 30, 31):
            i.fr = [rA, rB, f["c"]]
        else:
            i.fr = [rB]
        i.fw = [rD]
    elif op == 63:
        xo5, xo10 = (w >> 1) & 31, (w >> 1) & 0x3FF
        c = (w >> 6) & 31
        if xo5 in FP63A and xo5 >= 18:
            i.op = FP63A[xo5]
            f.update(d=rD, a=rA, b=rB, c=c, rc=rc)
            if xo5 in (21, 20, 18):
                i.fr = [rA, rB]
            elif xo5 == 25:
                i.fr = [rA, c]
            elif xo5 in (28, 29, 30, 31, 23):
                i.fr = [rA, rB, c]
            else:
                i.fr = [rB]
            i.fw = [rD]
        else:
            i.op = FP63X.get(xo10, "op63_%d" % xo10)
            f.update(d=rD, a=rA, b=rB, rc=rc, bf=rD >> 2)
            if i.op in ("fcmpu", "fcmpo"):
                i.fr, i.crw = [rA, rB], {rD >> 2}
            elif i.op in ("frsp", "fctiw", "fctiwz", "fneg", "fmr", "fnabs", "fabs"):
                i.fr, i.fw = [rB], [rD]
            elif i.op == "mffs":
                i.fw = [rD]
            elif i.op == "mtfsf":
                i.fr = [rB]
    elif op in (56, 57, 60, 61):
        i.op = {56: "psq_l", 57: "psq_lu", 60: "psq_st", 61: "psq_stu"}[op]
        f.update(t=rD, a=rA, d=sx(w, 12), wbit=(w >> 15) & 1, q=(w >> 12) & 7)
        i.gr = [rA] if rA else []
        if op in (57, 61):
            i.gw = [rA]
        if op in (56, 57):
            i.fw = [rD]
        else:
            i.fr = [rD]
        i.mem = "load" if op < 60 else "store"
    elif op == 4:
        xo10, xo5 = (w >> 1) & 0x3FF, (w >> 1) & 31
        c = (w >> 6) & 31
        f.update(d=rD, a=rA, b=rB, c=c, rc=rc, bf=rD >> 2)
        if xo10 in PS10:
            i.op = PS10[xo10]
        elif xo5 in PS5:
            i.op = PS5[xo5]
        else:
            i.op = "op4_%d" % xo10
        o = i.op
        if o.startswith("ps_cmp"):
            i.fr, i.crw = [rA, rB], {rD >> 2}
        elif o in ("ps_neg", "ps_mr", "ps_nabs", "ps_abs", "ps_res", "ps_rsqrte"):
            i.fr, i.fw = [rB], [rD]
        elif o.startswith("ps_merge"):
            i.fr, i.fw = [rA, rB], [rD]
        elif o in ("ps_mul", "ps_muls0", "ps_muls1"):
            i.fr, i.fw = [rA, c], [rD]
        elif o in ("ps_add", "ps_sub", "ps_div"):
            i.fr, i.fw = [rA, rB], [rD]
        elif o.startswith("op4_"):
            i.fr, i.fw = [rA, rB, c], [rD]
            if xo10 in (6, 7, 38, 39):
                i.gr = [rA, rB]
                if xo10 in (38, 39):
                    i.gw = [rA]
        else:
            i.fr, i.fw = [rA, rB, c], [rD]
        if rc:
            i.crw = i.crw | {1}
    elif op == 17:
        i.op = "sc"
    else:
        i.op = "op%d" % op
    i.native = i.op in NATIVE or i.op in PS_NATIVE
    if i.op.startswith("ps_") and f.get("rc"):
        i.native = False
    # forms of a NATIVE op that stay on the helper
    if i.op in ("cmpi", "cmpli") and f.get("l"):
        i.native = False
    if i.op.endswith("o") and i.op[:-1] in XO_ARITH.values():
        i.native = False
    if i.op == "fcmpu":
        i.native = True
    if i.op in ("addze", "adde", "subfe", "addc", "subfc") and f.get("oe"):
        i.native = False
    if i.op in ("rlwimi",) and f["mb"] > f["me"]:
        i.native = False
    if i.op in ("fadds", "fsubs", "fmuls", "fdivs", "fmadds", "fmsubs", "fnmadds", "fnmsubs", "fadd", "fsub", "fmul",
                "fdiv", "fmadd", "fmsub", "fnmadd", "fnmsub", "fmr", "fneg", "fabs", "fnabs", "frsp", "fsel", "fctiw",
                "fctiwz", "frsqrte") and f.get("rc"):
        i.native = False   # Rc=1 FP copies FPSCR bits into CR1 (the runtime executor stops on it): helper
    if i.kind in ("cond",) and i.f.get("bo", 0) & 0x14 == 0x14:
        i.kind = "jump"
    if i.native and reserved_form(i):
        i.native = False   # nxa64s1: the interpreter rejects it; the helper reports exactly that
    return i


def reserved_form(i):
    """nxa64s1: encodings with reserved bits / invalid forms that Executor::step refuses (a subset of its checks
    that covers the natively emitted forms). Game code never holds them; the tier must not give them a meaning."""
    w, op, f = i.w, i.w >> 26, i.f
    rD, rA, rB, frc = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31
    if i.mem and i.op not in ("lmw", "stmw"):
        if f.get("upd") and (rA == 0 or (i.mem == "load" and not i.op.startswith("lf") and
                                         not i.op.startswith("psq") and rA == f.get("t"))):
            return True
        if op == 31 and w & 1:
            return True
    if i.op == "lmw" and (rA >= rD or rA == 0):
        return True
    if i.op in ("cmp", "cmpl", "cmpi", "cmpli") and (w >> 22) & 1:
        return True
    if i.op in ("cmp", "cmpl") and w & 1:
        return True
    if frc and (i.op in ("fadds", "fsubs", "fdivs") or (op == 63 and i.op in ("fadd", "fdiv"))):   # fsub: any
        return True
    if op in (59, 63) and i.op in ("fmul", "fmuls") and rB:
        return True
    if op == 63 and i.op in ("fmr", "fneg", "fabs", "fnabs", "frsp") and rA:
        return True
    if op == 63 and i.op in ("fcmpu", "fcmpo") and ((w >> 21) & 3 or w & 1):
        return True
    if op == 4:
        if i.op in ("ps_muls0", "ps_muls1", "ps_mul") and rB:
            return True
        if i.op in ("ps_div", "ps_sub", "ps_add") and frc:
            return True
        if i.op in ("ps_neg", "ps_mr", "ps_abs", "ps_nabs") and rA:
            return True
        if i.op.startswith("ps_cmp") and (w >> 21) & 3:
            return True
    if op == 31 and i.op in ("extsb", "extsh", "cntlzw", "neg", "addze") and rB:
        return True
    if op == 19 and i.op in ("bclr", "bcctr") and rB:
        return True
    if op == 19 and i.op == "bcctr" and not (f.get("bo", 0) & 4):
        return True
    return False


# ------------------------------------------------------------------------------------------------ CFG
class Fn:
    def __init__(self, entry, end, text):
        self.entry, self.end = entry, end
        self.ins = {}
        self.blocks = []        # [(start, [Ins])]
        self.headers = set()    # back-edge targets (checkpoints)
        work, seen = [entry], set()
        starts = {entry}
        while work:
            pc = work.pop()
            while entry <= pc < end and pc not in seen:
                seen.add(pc)
                w = struct.unpack(">I", text[pc - T0:pc - T0 + 4])[0]
                i = decode(pc, w)
                self.ins[pc] = i
                if i.kind == "call" or (i.op == "bc" and i.f.get("lk")):
                    starts.add(pc + 4)
                    if i.op == "bc" and i.f["bo"] & 0x14 != 0x14:
                        pass
                    pc += 4
                    continue
                if i.kind in ("jump", "cond"):
                    t = i.target
                    if entry <= t < end:
                        starts.add(t)
                        work.append(t)
                    if i.kind == "cond":
                        starts.add(pc + 4)
                        pc += 4
                        continue
                    break
                if i.kind in ("ret", "ijump"):
                    if i.f["bo"] & 0x14 != 0x14:   # conditional return / jump: fall through
                        starts.add(pc + 4)
                        pc += 4
                        continue
                    break
                if i.kind == "icall":
                    starts.add(pc + 4)
                pc += 4
        for pc in sorted(self.ins):
            if pc in starts or not self.blocks or self.blocks[-1][1][-1].pc != pc - 4 or \
                    self.blocks[-1][1][-1].kind in ("jump", "cond", "ret", "ijump", "call", "icall"):
                self.blocks.append((pc, []))
            self.blocks[-1][1].append(self.ins[pc])
        self.bstart = {s for s, _ in self.blocks}
        for s, lst in self.blocks:
            for i in lst:
                if i.kind in ("jump", "cond") and i.target is not None and i.target in self.bstart and i.target <= i.pc:
                    self.headers.add(i.target)
        self.headers.add(entry)

    def succs(self, idx):
        s, lst = self.blocks[idx]
        last = lst[-1]
        out = []
        nxt = last.pc + 4
        if last.kind in ("jump", "cond") and last.target in self.bstart:
            out.append(last.target)
        falls = (last.kind not in ("jump", "ret", "ijump")) or (last.kind in ("ret", "ijump") and last.f["bo"] & 0x14 != 0x14)
        if last.kind == "cond" or falls:
            if nxt in self.bstart:
                out.append(nxt)
        return out


ALL_CR = 0xFF
CUR = object()   # exit_stub / cold_cr: the pending CR field at this point


NO_REG_OPS = ("sync", "eieio", "isync", "dcbt", "dcbst", "dcbf", "icbi", "dcbtst")
COLD_BL_OPS = ("fcmpu", "fcmpo", "ps_cmpu0", "ps_cmpo0", "ps_cmpu1", "ps_cmpo1")


def cr_liveness(fn, set_entries):
    """per instruction pc: mask of CR fields live AFTER it (backward, may-use)."""
    idx = {s: k for k, (s, _) in enumerate(fn.blocks)}
    live_in = {s: 0 for s, _ in fn.blocks}
    after = {}

    def transfer(i, live):
        use, df = 0, 0
        n = i.native
        # anything with a way out of the tier (call return check, helper raw check, unordered compare) uses all
        if i.kind in ("call", "icall", "ret", "ijump") or not n or i.op in COLD_BL_OPS:
            use = ALL_CR
        if NX() and (i.mem or i.op.startswith("psq")):
            use = ALL_CR   # a fault exit leaves before it
        for c in i.crr:
            use |= 1 << c
        if n and i.kind not in ("call", "icall", "ret", "ijump"):
            for c in i.crw:
                df |= 1 << c
        if i.kind in ("jump", "cond") and i.target is not None and i.target not in fn.bstart:
            use = ALL_CR  # leaves the function
        return (live & ~df) | use

    changed = True
    while changed:
        changed = False
        for k in range(len(fn.blocks) - 1, -1, -1):
            s, lst = fn.blocks[k]
            live = 0
            succ = fn.succs(k)
            last = lst[-1]
            if not succ or last.kind in ("ret", "ijump") or (last.kind not in ("jump", "cond") and last.pc + 4 not in fn.bstart and last.kind != "ret"):
                live = ALL_CR
            for t in succ:
                live |= live_in[t]
            for i in reversed(lst):
                after[i.pc] = live
                live = transfer(i, live)
            if s in fn.headers or NX():       # budget checkpoint: may leave the tier here
                live = ALL_CR
            if live != live_in[s]:
                live_in[s] = live
                changed = True
    fn.cr_live_in = live_in
    return after


# ------------------------------------------------------------------------------------------------ helpers
def is_bitmask32(v):
    v &= 0xFFFFFFFF
    if v in (0, 0xFFFFFFFF):
        return False
    for size in (2, 4, 8, 16, 32):
        mask = (1 << size) - 1
        e = v & mask
        if all(((v >> (k * size)) & mask) == e for k in range(32 // size)):
            # e must be a rotated run of ones within size bits
            for r in range(size):
                rot = ((e >> r) | (e << (size - r))) & mask
                if rot and (rot & (rot + 1)) == 0:
                    return True
            return False
    return False


def ppc_mask(mb, me):
    left = 0xFFFFFFFF >> mb
    right = (0xFFFFFFFF << (31 - me)) & 0xFFFFFFFF
    return (left & right) if mb <= me else (left | right)


class Emit:
    """Emits one function. Main stream lines are counted per block and category."""

    def __init__(self, fn, gmap, fmap, set_entries, imports, mode, uses_fp):
        self.fn, self.gmap, self.fmap = fn, gmap, fmap
        self.set_entries, self.imports, self.mode = set_entries, imports, mode
        self.out, self.cold = [], []
        self.count = collections.defaultdict(collections.Counter)  # block -> cat -> n
        self.block = None
        self.cat = "code"
        self.cache = None
        self.uses_fp = uses_fp
        # anything that can reach a host `bl` (calls, helpers, cold helper paths of fcmp / ps_cmp / psq) saves x30
        self.nonleaf = any(i.kind in ("call", "icall") or not i.native or i.op in COLD_BL_OPS or i.op.startswith("psq")
                           or i.op in COLD_HELPER_OPS
                           for i in fn.ins.values())
        self.uid = 0
        self.exits = collections.Counter()
        self.extab = []
        self.pending_upd = None
        self.cur_block = (fn.entry, 0)
        self.clean = None        # nxa64cr: (field, so) whose x17 copy equals the context (cache == field)
        self.pend = None         # nxa64cr: pending CR field in x17 (field, so byte) or None
        self.native_units = collections.Counter()
        self.units = collections.Counter()

    # ---- output
    def a(self, s, cat=None):
        self.out.append("    " + s)
        self.count[self.block][cat or self.cat] += 1

    def lab(self, s):
        self.out.append(s + ":")

    def c(self, s):
        self.cold.append("    " + s if not s.endswith(":") else s)

    def tb(self, nz, reg, bit, lab, cat=None):
        """tbnz / tbz reach +-32 KiB. In a big function (nx) the target (a cold stub at the end, a far guest
        label) may be further: test with the inverted form over a plain `b`."""
        if NX() and len(self.fn.ins) > 1000:
            hop = self.new("H")
            self.a("%s %s, #%d, %s" % ("tbz" if nz else "tbnz", reg, bit, hop), cat)
            self.a("b %s" % lab, cat)
            self.a(hop + ":", cat)
        else:
            self.a("%s %s, #%d, %s" % ("tbnz" if nz else "tbz", reg, bit, lab), cat)

    def far(self, name):
        """nxa64s1: a conditional branch reaches +-1 MiB (tbz +-32 KiB); a 400-function tier is bigger. Shared
        runtime targets go through one local veneer per function (`b` reaches +-128 MiB)."""
        cache = self.__dict__.setdefault("_veneers", {})
        if name not in cache:
            lab = self.new("V")
            self.c(lab + ":")
            self.c("b %s" % name)
            cache[name] = lab
        return cache[name]

    def new(self, p="L"):
        self.uid += 1
        if NX():
            return L("%s%08X_%d" % (p, self.fn.entry, self.uid))
        return ".%s%08X_%d" % (p, self.fn.entry, self.uid)

    # ---- registers
    def gx(self, r):
        return self.gmap.get(r)

    def rd(self, r, scratch):
        """w-register holding guest GPR r (loads unmapped into scratch)."""
        h = self.gmap.get(r)
        if h is not None:
            return "w%d" % h
        self.a("ldr w%d, [x29, #%d]" % (scratch, CTX["gpr"] + 4 * r), "ctx")
        return "w%d" % scratch

    def wr(self, r, scratch):
        h = self.gmap.get(r)
        reg = "w%d" % (h if h is not None else scratch)
        return reg, (reg, None if h is not None else r)

    def fin(self, pend):
        reg, r = pend
        if r is not None:
            self.a("str %s, [x29, #%d]" % (reg, CTX["gpr"] + 4 * r), "ctx")

    # FPRs: a mapped guest FPR is a whole V register, lane 0 = ps0, lane 1 = ps1 (both doubles, as the context).
    def frd(self, r, scratch):
        """d-register (lane 0 = ps0) of guest FPR r; unmapped: loaded into d<scratch>."""
        h = self.fmap.get(r)
        if h is not None:
            return "d%d" % h
        self.a("ldr d%d, [x29, #%d]" % (scratch, CTX["fpr"] + 16 * r), "ctx")
        return "d%d" % scratch

    def vrd(self, r, scratch):
        """v-register number holding both lanes of guest FPR r."""
        h = self.fmap.get(r)
        if h is not None:
            return h
        self.a("ldr q%d, [x29, #%d]" % (scratch, CTX["fpr"] + 16 * r), "ctx")
        return scratch

    def fset_double(self, r, d):
        """set_double: ps0 = d<d>, ps1 unchanged."""
        h = self.fmap.get(r)
        if h is not None:
            if h != d:
                self.a("mov v%d.d[0], v%d.d[0]" % (h, d))
        else:
            self.a("str d%d, [x29, #%d]" % (d, CTX["fpr"] + 16 * r), "ctx")

    def fset_single(self, r, d):
        """set_single: ps0 = ps1 = d<d>."""
        h = self.fmap.get(r)
        if h is not None:
            self.a("dup v%d.2d, v%d.d[0]" % (h, d))
        else:
            off = CTX["fpr"] + 16 * r
            if off <= 504:
                self.a("stp d%d, d%d, [x29, #%d]" % (d, d, off), "ctx")
            else:
                self.a("str d%d, [x29, #%d]" % (d, off), "ctx")
                self.a("str d%d, [x29, #%d]" % (d, off + 8), "ctx")

    def vdst(self, r):
        """v-register to compute a full-register result for guest FPR r into (+ store after if unmapped)."""
        h = self.fmap.get(r)
        return h if h is not None else 7

    def vfin(self, r, v):
        if self.fmap.get(r) is None:
            self.a("str q%d, [x29, #%d]" % (v, CTX["fpr"] + 16 * r), "ctx")

    def movimm(self, reg, v):
        v &= 0xFFFFFFFF
        if v < 0x10000:
            self.a("movz %s, #%d" % (reg, v))
        elif (~v & 0xFFFFFFFF) < 0x10000:
            self.a("movn %s, #%d" % (reg, ~v & 0xFFFF))
        elif v & 0xFFFF == 0:
            self.a("movz %s, #%d, lsl #16" % (reg, v >> 16))
        elif is_bitmask32(v):
            self.a("orr %s, wzr, #0x%x" % (reg, v))
        else:
            self.a("movz %s, #%d" % (reg, v & 0xFFFF))
            self.a("movk %s, #%d, lsl #16" % (reg, v >> 16))

    def addimm(self, dst, src, imm):
        """dst = src + imm (32-bit)."""
        imm = sx(imm, 32)
        if imm == 0:
            if dst != src:
                self.a("mov %s, %s" % (dst, src))
            return
        a = abs(imm)
        opn = "add" if imm > 0 else "sub"
        if a < 4096:
            self.a("%s %s, %s, #%d" % (opn, dst, src, a))
        elif a & 0xFFF == 0 and a < (1 << 24):
            self.a("%s %s, %s, #%d, lsl #12" % (opn, dst, src, a >> 12))
        elif a < (1 << 24):
            self.a("%s %s, %s, #%d, lsl #12" % (opn, dst, src, a >> 12))
            self.a("%s %s, %s, #%d" % (opn, dst, dst, a & 0xFFF))
        else:
            tmp = "w16" if dst != "w16" and src != "w16" else "w2"
            self.movimm(tmp, imm)
            self.a("add %s, %s, %s" % (dst, src, tmp))

    # ---- CR
    # nxa64cr: lazy CR. The field a native compare / record form last wrote may live only in x17 ("pending",
    # self.pend = (field, so byte)); its context copy is then stale. It is stored in line only where x17 is about to
    # be lost or the context is read (helpers, calls, bridges, returns, a different live field written, an edge
    # into a block that does not take the same pending field), and out of line in every exit stub.
    def cr_mat_lines(self, pend, tmp):
        if pend is None:
            return []
        f, so = pend
        out = ["str x17, [x29, #%d]" % (CTX["crv"] + 8 * f)]
        if so:
            out += ["mov %s, #%d" % (tmp, so), "strb %s, [x29, #%d]" % (tmp, CTX["crso"] + f)]
        else:
            out.append("strb wzr, [x29, #%d]" % (CTX["crso"] + f))
        return out

    def cr_mat(self):
        """store the pending field in line; x17 keeps the value, so the cache stays valid."""
        if self.pend is None:
            return
        if MUTATE != "crdead":
            for l in self.cr_mat_lines(self.pend, "w16"):
                self.a(l, "cr")
        self.pend = None

    def cr_switch(self, i, g):
        """x17 is about to take field g (written by i): store a different pending field if it is still live."""
        p = self.pend
        if p is not None and p[0] != g:
            if self.live_after.get(i.pc, ALL_CR) & (1 << p[0]):
                self.cr_mat()
            self.pend = self.clean = None

    def cr_set(self, i, g, so):
        """x17 now holds field g as written by i: pending if live (exits included), else only cached."""
        self.cache = g
        self.pend = self.clean = (g, so) if self.live_after.get(i.pc, ALL_CR) & (1 << g) else None

    def cr_flags_only(self, g):
        """i wrote field g to the host flags only (dead after i): x17 no longer holds g."""
        if self.cache == g:
            self.cache = self.clean = None
            self.pend = None

    def cr_rc(self, i, wres):
        """Rc=1: CR0 = sign of the 32-bit result."""
        nxt = self.next_ins(i)
        need_store = self.live_after.get(i.pc, ALL_CR) & 1
        fused = nxt is not None and nxt.op == "bc" and nxt.crr == {0} and self.fusable(nxt)
        if fused and not need_store:
            self.cr_flags_only(0)
            self.fused = ("rc", wres)
            return
        self.cr_switch(i, 0)
        self.a("sxtw x17, %s" % wres, "cr")
        self.cr_set(i, 0, 0)
        if fused:
            self.fused = ("rc", wres)

    def next_ins(self, i):
        lst = self.cur_list
        k = self.cur_pos
        return lst[k + 1] if k + 1 < len(lst) else None

    def fusable(self, bc):
        bo = bc.f["bo"]
        return bo & 4 and not bo & 16 and (bc.f["bi"] & 3) != 3

    # ---- helpers / bridges
    def helper(self, i):
        """store inputs, call the interpreter step for this one instruction, reload outputs."""
        self.cr_mat()
        self.cat = "helper"
        for r in sorted(set(i.gr)):
            h = self.gmap.get(r)
            if h is not None:
                self.a("str w%d, [x29, #%d]" % (h, CTX["gpr"] + 4 * r))
        # fw too: a helper may write only lane 0 of fD, and the reload below takes both lanes from ctx
        for r in sorted(set(i.fr) | set(i.fw)):
            h = self.fmap.get(r)
            if h is not None:
                self.a("str q%d, [x29, #%d]" % (h, CTX["fpr"] + 16 * r))
        if i.lr_r:
            self.a("str w26, [x29, #%d]" % CTX["lr"])
        if i.ctr_r:
            self.a("str w25, [x29, #%d]" % CTX["ctr"])
        full = (i.op.startswith("op") or i.op in ("mtspr", "mfspr", "sc", "tw", "dcbz", "rfi")
                or not (i.gr or i.gw or i.fr or i.fw or i.op in NO_REG_OPS))   # unknown operands: everything
        if full:
            self.flush_all()
        self.movimm("w1", i.w)
        self.movimm("w2", i.pc)
        thunk = "nxa_helper_f" if self.uses_fp else "nxa_helper"
        if NX():
            thunk = "nufn_helper_f" if self.uses_fp else "nufn_helper"
        self.a("bl %s" % thunk)
        self.count[self.block]["thunk"] += 18 + (26 if self.uses_fp else 0)
        self.count[self.block]["helper_body"] += HELPER_BODY_EST
        if NX():
            # status != 0: the step did not run (guest fault, host exception, branch form) and the context is
            # back to its state before it: leave before it. Test before the reloads: the host registers still
            # hold the values the exit flushes (an output register is not flushed before the call).
            self.a("cbnz w0, %s" % self.exit_stub(i.pc, "helper"))
        for r in sorted(set(i.gw)):
            h = self.gmap.get(r)
            if h is not None:
                self.a("ldr w%d, [x29, #%d]" % (h, CTX["gpr"] + 4 * r))
        for r in sorted(set(i.fw)):
            h = self.fmap.get(r)
            if h is not None:
                self.a("ldr q%d, [x29, #%d]" % (h, CTX["fpr"] + 16 * r))
        if i.lr_w:
            self.a("ldr w26, [x29, #%d]" % CTX["lr"])
        if i.ctr_w:
            self.a("ldr w25, [x29, #%d]" % CTX["ctr"])
        if full:
            self.reload_all()
        if NX():
            self.cache = None
            self.cat = "code"
            return
        if i.crw:
            ex = self.exit_stub(i.pc + 4, "discard")
            self.a("ldr w0, [x29, #%d]" % CTX["raw"])
            self.a("cbnz w0, %s" % ex)
        self.cache = self.clean = None
        self.cat = "code"

    def flush_all(self, cat=None):
        for r, h in sorted(self.gmap.items()):
            self.a("str w%d, [x29, #%d]" % (h, CTX["gpr"] + 4 * r), cat)
        for r, h in sorted(self.fmap.items()):
            self.a("str q%d, [x29, #%d]" % (h, CTX["fpr"] + 16 * r), cat)
        self.a("str w26, [x29, #%d]" % CTX["lr"], cat)
        self.a("str w25, [x29, #%d]" % CTX["ctr"], cat)

    def reload_all(self, cat=None):
        for r, h in sorted(self.gmap.items()):
            self.a("ldr w%d, [x29, #%d]" % (h, CTX["gpr"] + 4 * r), cat)
        for r, h in sorted(self.fmap.items()):
            self.a("ldr q%d, [x29, #%d]" % (h, CTX["fpr"] + 16 * r), cat)
        self.a("ldr w26, [x29, #%d]" % CTX["lr"], cat)
        self.a("ldr w25, [x29, #%d]" % CTX["ctr"], cat)

    def cold_flush(self):
        for r, h in sorted(self.gmap.items()):
            self.c("str w%d, [x29, #%d]" % (h, CTX["gpr"] + 4 * r))
        for r, h in sorted(self.fmap.items()):
            self.c("str q%d, [x29, #%d]" % (h, CTX["fpr"] + 16 * r))
        self.c("str w26, [x29, #%d]" % CTX["lr"])
        self.c("str w25, [x29, #%d]" % CTX["ctr"])

    REASONS = {"returned": 0, "budget": 1, "discard": 2, "leave": 3}

    def cold_cr(self, pend=CUR, reason=None):
        """out of line: store the pending CR field (x17 is dead after: w17 is the SO temp)."""
        p = self.pend if pend is CUR else pend
        if MUTATE == "crbudget" and reason == "budget":
            return
        for l in self.cr_mat_lines(p, "w17"):
            self.c(l)

    def refund_for(self, pc):
        """nx: instructions of the current block not executed when leaving before guest pc `pc`."""
        s, n = self.cur_block
        end = s + 4 * n
        return (end - pc) // 4 if s <= pc < end else 0

    def exit_stub(self, pc, reason, pcreg=None, refund=None, pend=CUR):
        """out-of-line: flush the map, ctx.pc = pc (or pcreg), unwind to the bridge. A pending CR field (the one at
        this point, or `pend`) is stored first."""
        if NX():
            lab = self.new("X")
            self.c(lab + ":")
            self.cold_cr(pend, reason)
            r = self.refund_for(pc) if refund is None and not pcreg else (refund or 0)
            if r:
                self.c("add x27, x27, #%d" % r)
            if pcreg:
                self.c("mov w0, %s" % pcreg)
            else:
                v = pc & 0xFFFFFFFF
                self.c("movz w0, #%d" % (v & 0xFFFF))
                self.c("movk w0, #%d, lsl #16" % (v >> 16))
            self.c("movz w1, #%d" % REASON_NX[reason])
            self.c("b nufn_exit")
            self.exits[reason] += 1
            return lab
        lab = self.new("X")
        self.c(lab + ":")
        self.cold_cr(pend, reason)
        if pcreg:
            self.c("str %s, [x29, #%d]" % (pcreg, CTX["pc"]))
        self.cold_flush()
        if not pcreg:
            v = pc & 0xFFFFFFFF
            self.c("movz w0, #%d" % (v & 0xFFFF))
            self.c("movk w0, #%d, lsl #16" % (v >> 16))
            self.c("str w0, [x29, #%d]" % CTX["pc"])
        self.c("str x27, [x29, #%d]" % CTX["budget"])
        self.c("movz w0, #%d" % self.REASONS[reason])
        self.c("b nxa_unwind")
        return lab

    def ext_bridge(self, target_reg_or_pc, nxt, counted, abi=False):
        """call into the outside world (C model / import / indirect): flush, call, reload, check ctx.pc.
        abi=True (import thunk to our HLE, which is C code that touches only argument / volatile guest state):
        flush the volatile registers + r1 / r2 / r13, reload the volatile ones. Else everything."""
        self.cr_mat()
        cat = ("import" if abi else "bridge") if counted else "bridge_model"
        self.cat = cat
        if abi:
            for r, h in sorted(self.gmap.items()):
                # revD (nx): every mapped GPR, nonvolatile ones in callee-saved host registers too. HLE handlers
                # read the whole context (Machine::call_module_entry / call_guest_callbacks snapshot it and put
                # it back after the callback: __ghs_mtx_init heap hooks, MP tasks, OSDynLoad, h264), so the
                # context must be exact at the call; only the reload stays limited to the volatile set.
                if NX() or r in ABI_VOLATILE_GPR or r in (1, 2, 13) or h < 16:
                    self.a("str w%d, [x29, #%d]" % (h, CTX["gpr"] + 4 * r))
            for r, h in sorted(self.fmap.items()):   # C keeps only the low half of v8-v15: every lane pair goes
                self.a("str q%d, [x29, #%d]" % (h, CTX["fpr"] + 16 * r))
            self.a("str w26, [x29, #%d]" % CTX["lr"])
            self.a("str w25, [x29, #%d]" % CTX["ctr"])
        else:
            self.flush_all()
        if isinstance(target_reg_or_pc, str):
            self.a("and w1, %s, #0xfffffffc" % target_reg_or_pc)   # bcctr / bclr ignore the low two bits
        else:
            self.movimm("w1", target_reg_or_pc)
        if NX():
            self.movimm("w2", nxt)
            self.a("bl nufn_ext_f" if self.uses_fp else "bl nufn_ext")
            self.count[self.block][cat] += 4
            # status != 0: the call left the guest somewhere else (or an import ends the slice): ctx is current
            # except for what the flush above kept in registers
            self.a("cbnz w0, %s" % self.far("nufn_exit_ext_abi" if abi else "nufn_exit_ext_full"))
            if abi:
                for r, h in sorted(self.gmap.items()):
                    if (r in ABI_VOLATILE_GPR or h < 16) and not (MUTATE == "abireload" and r == 3):
                        self.a("ldr w%d, [x29, #%d]" % (h, CTX["gpr"] + 4 * r))
                for r, h in sorted(self.fmap.items()):
                    self.a("ldr q%d, [x29, #%d]" % (h, CTX["fpr"] + 16 * r))
                self.a("ldr w26, [x29, #%d]" % CTX["lr"])
                self.a("ldr w25, [x29, #%d]" % CTX["ctr"])
            else:
                self.reload_all()
            self.cache = None
            self.cat = "code"
            return
        self.a("bl nxa_ext")
        self.count[self.block][cat] += 4
        if abi:
            for r, h in sorted(self.gmap.items()):
                if (r in ABI_VOLATILE_GPR or h < 16) and not (MUTATE == "abireload" and r == 3):
                    self.a("ldr w%d, [x29, #%d]" % (h, CTX["gpr"] + 4 * r))
            for r, h in sorted(self.fmap.items()):
                self.a("ldr q%d, [x29, #%d]" % (h, CTX["fpr"] + 16 * r))
            self.a("ldr w26, [x29, #%d]" % CTX["lr"])
            self.a("ldr w25, [x29, #%d]" % CTX["ctr"])
        else:
            self.reload_all()
        # check the guest pc the callee returned to
        self.a("ldr w0, [x29, #%d]" % CTX["pc"])
        self.movimm("w1", nxt)
        self.a("cmp w0, w1")
        lab = self.new("R")
        self.a("b.eq %s" % lab)
        self.a("b nxa_discard_pc")
        self.lab(lab)
        self.cache = self.clean = None
        self.cat = "code"

    # ---- memory
    def access(self, ins, i):
        """one guest memory access instruction; nx: + fault-table entry whose fixup leaves before i."""
        if not NX():
            self.a(ins)
            return
        lab = self.new("M")
        self.out.append(lab + ":")
        self.a(ins)
        fix = self.exit_stub(i.pc, "fault")
        self.extab.append((lab, fix))

    def upd_finish(self):
        """nx: write rA of an update form after its access (a faulting access must not have moved rA)."""
        a = getattr(self, "pending_upd", None)
        if a is None:
            return
        self.pending_upd = None
        dst, pend = self.wr(a, 1)
        self.a("mov %s, w0" % dst)
        self.fin(pend)

    def ea(self, i):
        """-> (w-reg with the effective address or None, offset reg string for ldr) and updates rA for u-forms."""
        f = i.f
        a = f["a"]
        if NX() and f["upd"]:
            ra = self.rd(a, 0)
            if f.get("idx"):
                rb = self.rd(f["b"], 1)
                self.a("add w0, %s, %s" % (ra, rb))
            else:
                self.addimm("w0", ra, f["d"])
            self.pending_upd = a
            return "w0"
        if f.get("idx"):
            rb = self.rd(f["b"], 1)
            if a == 0 and not f["upd"]:
                return rb
            ra = self.rd(a, 0)
            if f["upd"]:
                dst, pend = self.wr(a, 0)
                self.a("add %s, %s, %s" % (dst, ra, rb))
                self.fin(pend)
                return dst
            self.a("add w0, %s, %s" % (ra, rb))
            return "w0"
        d = f["d"]
        if a == 0 and not f["upd"]:
            self.movimm("w0", d)
            return "w0"
        ra = self.rd(a, 0)
        if f["upd"]:
            dst, pend = self.wr(a, 0)
            self.addimm(dst, ra, d)
            self.fin(pend)
            return dst
        if d == 0:
            return ra
        self.addimm("w0", ra, d)
        return "w0"

    # ---- per instruction
    def emit_ins(self, i):
        op, f = i.op, i.f
        m = getattr(self, "e_" + op.replace(".", "_"), None)
        if m is None:
            return self.generic(i)
        m(i)

    def generic(self, i):
        op, f = i.op, i.f
        if op in ("sync", "isync", "eieio", "dcbt", "dcbst", "dcbf", "icbi", "nop"):
            return
        if op in ("addi", "addis"):
            imm = f["imm"] << (16 if op == "addis" else 0)
            dst, pend = self.wr(f["d"], 0)
            if f["a"] == 0:
                self.movimm(dst, imm)
            else:
                self.addimm(dst, self.rd(f["a"], 1), imm)
            return self.fin(pend)
        if op in ("add", "subf", "mullw", "divw", "divwu", "mulhw", "mulhwu", "neg"):
            ra = self.rd(f["a"], 0)
            rb = self.rd(f["b"], 1) if op != "neg" else None
            dst, pend = self.wr(f["d"], 0)
            if op == "add":
                self.a("add %s, %s, %s" % (dst, ra, rb))
            elif op == "subf":
                self.a("sub %s, %s, %s" % (dst, rb, ra))
            elif op == "neg":
                self.a("neg %s, %s" % (dst, ra))
            elif op == "mullw":
                self.a("mul %s, %s, %s" % (dst, ra, rb))
            elif op == "divw":
                self.a("sdiv %s, %s, %s" % (dst, ra, rb))
            elif op == "divwu":
                self.a("udiv %s, %s, %s" % (dst, ra, rb))
            elif op in ("mulhw", "mulhwu"):
                self.a("%s x16, %s, %s" % ("smull" if op == "mulhw" else "umull", ra, rb))
                self.a("lsr x16, x16, #32")
                self.a("mov %s, w16" % dst)
            self.fin(pend)
            if f.get("rc"):
                self.cr_rc(i, dst)
            return
        if op == "mulli":
            ra = self.rd(f["a"], 0)
            self.movimm("w1", f["imm"])
            dst, pend = self.wr(f["d"], 0)
            self.a("mul %s, %s, w1" % (dst, ra))
            return self.fin(pend)
        if op in ("and", "andc", "or", "orc", "xor", "nor", "nand", "eqv"):
            rs, rb = self.rd(f["s"], 0), self.rd(f["b"], 1)
            dst, pend = self.wr(f["a"], 0)
            if op == "or" and f["s"] == f["b"]:
                self.a("mov %s, %s" % (dst, rs))
            else:
                base = {"and": "and", "andc": "bic", "or": "orr", "orc": "orn", "xor": "eor", "nor": "orr",
                        "nand": "and", "eqv": "eon"}[op]
                self.a("%s %s, %s, %s" % (base, dst, rs, rb))
                if op in ("nor", "nand"):
                    self.a("mvn %s, %s" % (dst, dst))
            self.fin(pend)
            if f.get("rc"):
                self.cr_rc(i, dst)
            return
        if op in ("slw", "srw"):
            rs, rb = self.rd(f["s"], 0), self.rd(f["b"], 1)
            dst, pend = self.wr(f["a"], 0)
            self.a("and x16, x%s, #0x3f" % rb[1:])
            xs = "x" + rs[1:]
            if op == "slw":
                self.a("lsl x16, %s, x16" % xs)
                self.a("mov %s, w16" % dst)
            else:
                self.a("lsr x16, %s, x16" % xs)
                self.a("mov %s, w16" % dst)
            self.fin(pend)
            if f.get("rc"):
                self.cr_rc(i, dst)
            return
        if op in ("ori", "oris", "xori", "xoris", "andi.", "andis."):
            imm = f["imm"] << (16 if op in ("oris", "xoris", "andis.") else 0)
            rs = self.rd(f["s"], 0)
            dst, pend = self.wr(f["a"], 0)
            base = {"o": "orr", "x": "eor", "a": "and"}[op[0]]
            if imm == 0 and base != "and":
                if dst != rs:
                    self.a("mov %s, %s" % (dst, rs))
            elif is_bitmask32(imm):
                self.a("%s %s, %s, #0x%x" % (base, dst, rs, imm))
            else:
                self.movimm("w1", imm)
                self.a("%s %s, %s, w1" % (base, dst, rs))
            self.fin(pend)
            if op in ("andi.", "andis."):
                self.cr_rc(i, dst)
            return
        if op in ("extsb", "extsh", "cntlzw"):
            rs = self.rd(f["s"], 0)
            dst, pend = self.wr(f["a"], 0)
            self.a("%s %s, %s" % ({"extsb": "sxtb", "extsh": "sxth", "cntlzw": "clz"}[op], dst, rs))
            self.fin(pend)
            if f.get("rc"):
                self.cr_rc(i, dst)
            return
        raise NotImplementedError(op)

    def e_rlwinm(self, i):
        f = i.f
        sh, mb, me = f["sh"], f["mb"], f["me"]
        if MUTATE == "rlwmask" and mb < me:
            me -= 1
        rs = self.rd(f["s"], 0)
        dst, pend = self.wr(f["a"], 0)
        mask = ppc_mask(mb, me)
        if mb <= me:
            w = me - mb + 1
            dlsb = 31 - me
            slsb = (dlsb - sh) % 32
            if sh == 0:
                if mask == 0xFFFFFFFF:
                    self.a("mov %s, %s" % (dst, rs))
                else:
                    self.a("and %s, %s, #0x%x" % (dst, rs, mask))
            elif slsb + w <= 32:
                if dlsb == 0:
                    if slsb + w == 32:
                        self.a("lsr %s, %s, #%d" % (dst, rs, slsb))
                    else:
                        self.a("ubfx %s, %s, #%d, #%d" % (dst, rs, slsb, w))
                elif slsb == 0:
                    if dlsb + w == 32:
                        self.a("lsl %s, %s, #%d" % (dst, rs, dlsb))
                    else:
                        self.a("ubfiz %s, %s, #%d, #%d" % (dst, rs, dlsb, w))
                else:
                    self.a("ubfx w16, %s, #%d, #%d" % (rs, slsb, w))
                    self.a("lsl %s, w16, #%d" % (dst, dlsb))
            elif mask == 0xFFFFFFFF:
                self.a("ror %s, %s, #%d" % (dst, rs, (32 - sh) % 32))
            else:
                self.a("ror w16, %s, #%d" % (rs, (32 - sh) % 32))
                self.a("and %s, w16, #0x%x" % (dst, mask))
        elif mask == 0xFFFFFFFF:
            if sh:
                self.a("ror %s, %s, #%d" % (dst, rs, (32 - sh) % 32))
            elif dst != rs:
                self.a("mov %s, %s" % (dst, rs))
        else:
            if sh:
                self.a("ror w16, %s, #%d" % (rs, (32 - sh) % 32))
                self.a("and %s, w16, #0x%x" % (dst, mask))
            else:
                self.a("and %s, %s, #0x%x" % (dst, rs, mask))
        self.fin(pend)
        if f["rc"]:
            self.cr_rc(i, dst)

    def e_rlwimi(self, i):
        f = i.f
        sh, mb, me = f["sh"], f["mb"], f["me"]
        rs = self.rd(f["s"], 1)
        ra = self.rd(f["a"], 0)
        dst, pend = self.wr(f["a"], 0)
        if dst != ra:
            self.a("mov %s, %s" % (dst, ra))
        w = me - mb + 1
        lsb = 31 - me
        rot = (32 - sh + lsb) % 32
        if rot:
            self.a("ror w16, %s, #%d" % (rs, rot))
            src = "w16"
        else:
            src = rs
        self.a("bfi %s, %s, #%d, #%d" % (dst, src, lsb, w))
        self.fin(pend)
        if f["rc"]:
            self.cr_rc(i, dst)

    def e_rlwnm(self, i):
        f = i.f
        rs, rb = self.rd(f["s"], 0), self.rd(f["b"], 1)
        dst, pend = self.wr(f["a"], 0)
        mask = ppc_mask(f["mb"], f["me"])
        self.a("neg w16, %s" % rb)
        self.a("ror w16, %s, w16" % rs)
        if mask == 0xFFFFFFFF:
            self.a("mov %s, w16" % dst)
        else:
            self.a("and %s, w16, #0x%x" % (dst, mask))
        self.fin(pend)
        if f["rc"]:
            self.cr_rc(i, dst)

    def set_ca(self, flagreg):
        """XER.CA = flagreg (0/1) - XER lives in the context."""
        self.a("ldr w2, [x29, #%d]" % CTX["xer"], "ca")
        self.a("bfi w2, %s, #29, #1" % flagreg, "ca")
        self.a("str w2, [x29, #%d]" % CTX["xer"], "ca")

    def get_ca(self, reg):
        self.a("ldr %s, [x29, #%d]" % (reg, CTX["xer"]), "ca")
        self.a("ubfx %s, %s, #29, #1" % (reg, reg), "ca")

    def e_addic(self, i):
        f = i.f
        ra = self.rd(f["a"], 0)
        dst, pend = self.wr(f["d"], 0)
        imm = f["imm"] & 0xFFFFFFFF
        if imm < 4096:
            self.a("adds %s, %s, #%d" % (dst, ra, imm))
        else:
            self.movimm("w1", imm)
            self.a("adds %s, %s, w1" % (dst, ra))
        self.a("cset w1, cs")
        self.fin(pend)
        self.set_ca("w1")
        if f["rc"]:
            self.cr_rc(i, dst)

    def e_subfic(self, i):
        f = i.f
        ra = self.rd(f["a"], 0)
        dst, pend = self.wr(f["d"], 0)
        self.movimm("w1", f["imm"])
        self.a("subs %s, w1, %s" % (dst, ra))   # imm - a; carry = no borrow (= ~a + imm + 1 overflow)
        self.a("cset w1, cs")
        self.fin(pend)
        self.set_ca("w1")

    def e_addc(self, i):
        f = i.f
        ra, rb = self.rd(f["a"], 0), self.rd(f["b"], 1)
        dst, pend = self.wr(f["d"], 0)
        self.a("adds %s, %s, %s" % (dst, ra, rb))
        self.a("cset w1, cs")
        self.fin(pend)
        self.set_ca("w1")
        if f["rc"]:
            self.cr_rc(i, dst)

    def e_subfc(self, i):
        f = i.f
        ra, rb = self.rd(f["a"], 0), self.rd(f["b"], 1)
        dst, pend = self.wr(f["d"], 0)
        self.a("subs %s, %s, %s" % (dst, rb, ra))
        self.a("cset w1, cs")
        self.fin(pend)
        self.set_ca("w1")
        if f["rc"]:
            self.cr_rc(i, dst)

    def e_adde(self, i, sub=False):
        f = i.f
        self.get_ca("w2")
        self.a("cmp w2, #1", "ca")      # host C = CA
        ra, rb = self.rd(f["a"], 0), self.rd(f["b"], 1)
        dst, pend = self.wr(f["d"], 0)
        if sub:
            self.a("sbcs %s, %s, %s" % (dst, rb, ra))   # rb + ~ra + C
        else:
            self.a("adcs %s, %s, %s" % (dst, ra, rb))
        self.a("cset w1, cs")
        self.fin(pend)
        self.set_ca("w1")
        if f["rc"]:
            self.cr_rc(i, dst)

    def e_subfe(self, i):
        self.e_adde(i, sub=True)

    def e_addze(self, i):
        f = i.f
        self.get_ca("w2")
        self.a("cmp w2, #1", "ca")
        ra = self.rd(f["a"], 0)
        dst, pend = self.wr(f["d"], 0)
        self.a("adcs %s, %s, wzr" % (dst, ra))
        self.a("cset w1, cs")
        self.fin(pend)
        self.set_ca("w1")
        if f["rc"]:
            self.cr_rc(i, dst)

    def e_srawi(self, i):
        f = i.f
        sh = f["sh"]
        rs = self.rd(f["s"], 1)
        if sh == 0:
            self.a("mov w0, #0")
        else:
            self.a("tst %s, #0x%x" % (rs, (1 << sh) - 1))
            self.a("ccmp %s, #0, #0, ne" % rs)   # ne -> flags of rs vs 0, else nzcv=0 (not lt)
            self.a("cset w0, lt")
        dst, pend = self.wr(f["a"], 16)
        self.a("asr %s, %s, #%d" % (dst, rs, sh))
        self.fin(pend)
        if f["rc"]:
            self.cr_rc(i, dst)
        self.set_ca("w0")

    # ---- compares
    def e_cmpi(self, i, unsigned=False):
        f = i.f
        bf = f["bf"]
        nxt = self.next_ins(i)
        fused = nxt is not None and nxt.op == "bc" and nxt.crr == {bf} and self.fusable(nxt)
        live = self.live_after.get(i.pc, ALL_CR) & (1 << bf)
        ra = self.rd(f["a"], 0)
        imm = f.get("imm", 0)
        b = f.get("b")
        if b is not None:
            rb = self.rd(b, 1)
        if fused and not live:
            # host flags only: 32-bit compare gives the same signed / unsigned order
            if b is not None:
                self.a("cmp %s, %s" % (ra, rb), "cr")
            else:
                self.cmp32imm(ra, imm, unsigned)
            self.cr_flags_only(bf)
            self.fused = ("flags", unsigned)
            return
        self.cr_switch(i, bf)
        if b is not None:
            if unsigned:
                self.a("subs x17, x%s, x%s" % (ra[1:], rb[1:]), "cr")
            else:
                self.a("sxtw x17, %s" % ra, "cr")
                self.a("subs x17, x17, %s, sxtw" % rb, "cr")
        else:
            if unsigned:
                self.subimm64("x17", "x" + ra[1:], imm & 0xFFFF)
            else:
                self.a("sxtw x17, %s" % ra, "cr")
                if imm:
                    self.subimm64("x17", "x17", imm)
                else:
                    self.a("cmp x17, #0", "cr") if fused else None
        self.cr_set(i, bf, 0)
        if fused:
            self.fused = ("flags64", None)

    def cmp32imm(self, ra, imm, unsigned):
        if 0 <= imm < 4096:
            self.a("cmp %s, #%d" % (ra, imm), "cr")
        elif -4096 < imm < 0:
            self.a("cmn %s, #%d" % (ra, -imm), "cr")
        else:
            self.movimm("w1", imm & 0xFFFFFFFF if unsigned else imm)
            self.a("cmp %s, w1" % ra, "cr")

    def subimm64(self, dst, src, imm):
        if 0 <= imm < 4096:
            self.a("subs %s, %s, #%d" % (dst, src, imm), "cr")
        elif -4096 < imm < 0:
            self.a("adds %s, %s, #%d" % (dst, src, -imm), "cr")
        else:
            self.movimm("w1", imm)
            if imm < 0:
                self.a("subs %s, %s, w1, sxtw" % (dst, src), "cr")
            else:
                self.a("subs %s, %s, w1, uxtw" % (dst, src), "cr")

    def e_cmpli(self, i):
        self.e_cmpi(i, unsigned=True)

    def e_cmp(self, i):
        self.e_cmpi(i, unsigned=False)

    def e_cmpl(self, i):
        self.e_cmpi(i, unsigned=True)

    # ---- SPR moves
    def e_mflr(self, i):
        dst, pend = self.wr(i.f["r"], 0)
        self.a("mov %s, w26" % dst)
        self.fin(pend)

    def e_mtlr(self, i):
        self.a("mov w26, %s" % self.rd(i.f["r"], 0))

    def e_mfctr(self, i):
        dst, pend = self.wr(i.f["r"], 0)
        self.a("mov %s, w25" % dst)
        self.fin(pend)

    def e_mtctr(self, i):
        self.a("mov w25, %s" % self.rd(i.f["r"], 0))

    # ---- memory
    def e_mem(self, i):
        f = i.f
        size = f["size"]
        op = i.op
        fp = (op.startswith("lf") or op.startswith("stf")) and op != "stfiwx"
        brx = op.endswith("brx")
        if op == "stfiwx":   # low word of ps0, raw bits
            src = self.frd(f["t"], 16)
            self.a("fmov w2, s%s" % src[1:])
            self.a("rev w2, w2")
            val = "w2"
        # the store value must be read before ea() may overwrite scratch 0 / 1
        if i.mem == "store" and not fp and op != "stfiwx":
            if size == 1:
                val = self.rd(f["t"], 2)
                if f["upd"] and f["t"] == f["a"] and val != "w2":   # stbu rS == rA stores the old rA
                    self.a("mov w2, %s" % val)
                    val = "w2"
            else:
                v = self.rd(f["t"], 2)
                if brx:
                    val = v
                else:
                    self.a("%s w2, %s" % ("rev" if size == 4 else "rev16", v))
                    val = "w2"
        if i.mem == "store" and fp:
            src = self.frd(f["t"], 16)
            if size == 4:
                self.a("fcvt s16, %s" % src)
                self.a("rev32 v16.8b, v16.8b")
                val = "s16"
            else:
                self.a("rev64 v16.8b, v%s.8b" % src[1:])
                val = "d16"
        ea = self.ea(i)
        addr = "[x28, %s, uxtw]" % ea
        if i.mem == "store":
            ins = {1: "strb", 2: "strh", 4: "str", 8: "str"}[size]
            self.access("%s %s, %s" % (ins, val, addr), i)
            self.upd_finish()
            return
        if fp:
            if size == 4:
                self.access("ldr s16, %s" % addr, i)
                self.upd_finish()
                self.a("rev32 v16.8b, v16.8b")
                self.a("fcvt d16, s16")
                self.fset_single(f["t"], 16)
            else:
                self.access("ldr d16, %s" % addr, i)
                self.upd_finish()
                self.a("rev64 v16.8b, v16.8b")
                self.fset_double(f["t"], 16)
            return
        dst, pend = self.wr(f["t"], 2)
        if size == 4:
            self.access("ldr %s, %s" % (dst, addr), i)
            if not brx and not (MUTATE == "norev" and i.op == "lwz"):
                self.a("rev %s, %s" % (dst, dst))
        elif size == 1:
            self.access("ldrb %s, %s" % (dst, addr), i)
        else:
            self.access("ldrh %s, %s" % (dst, addr), i)
            self.a("rev16 %s, %s" % (dst, dst))
            if size == -2:
                self.a("sxth %s, %s" % (dst, dst))
        self.fin(pend)
        self.upd_finish()

    def e_lmw(self, i, store=False):
        f = i.f
        a, d, t = f["a"], f["d"], f["t"]
        if a:
            ra = self.rd(a, 0)
            self.addimm("w0", ra, d)
            self.a("add x16, x28, w0, uxtw")
            off = 0
        else:
            self.movimm("w0", d)
            self.a("add x16, x28, w0, uxtw")
            off = 0
        regs = list(range(t, 32))
        k = 0
        while k < len(regs):
            pair = regs[k:k + 2]
            o = off + 4 * k
            if store:
                srcs = []
                if len(pair) == 2 and all(self.gmap.get(r) is None for r in pair):
                    self.a("ldp w0, w1, [x29, #%d]" % (CTX["gpr"] + 4 * pair[0]), "ctx")
                    srcs = ["w0", "w1"]
                else:
                    for n, r in enumerate(pair):
                        srcs.append(self.rd(r, n))
                outs = []
                for n, s in enumerate(srcs):
                    self.a("rev w%d, %s" % (n, s))
                    outs.append("w%d" % n)
                if len(pair) == 2 and o <= 252:
                    self.access("stp w0, w1, [x16, #%d]" % o, i)
                else:
                    for n in range(len(pair)):
                        self.access("str w%d, [x16, #%d]" % (n, o + 4 * n), i)
            else:
                if len(pair) == 2 and o <= 252:
                    self.access("ldp w0, w1, [x16, #%d]" % o, i)
                else:
                    for n in range(len(pair)):
                        self.access("ldr w%d, [x16, #%d]" % (n, o + 4 * n), i)
                unm = [r for r in pair if self.gmap.get(r) is None]
                for n, r in enumerate(pair):
                    h = self.gmap.get(r)
                    if h is not None:
                        self.a("rev w%d, w%d" % (h, n))
                    else:
                        self.a("rev w%d, w%d" % (n, n))
                if len(pair) == 2 and len(unm) == 2:
                    self.a("stp w0, w1, [x29, #%d]" % (CTX["gpr"] + 4 * pair[0]), "ctx")
                else:
                    for n, r in enumerate(pair):
                        if self.gmap.get(r) is None:
                            self.a("str w%d, [x29, #%d]" % (n, CTX["gpr"] + 4 * r), "ctx")
            k += 2

    def e_stmw(self, i):
        self.e_lmw(i, store=True)

    # ---- FP
    def fop(self, i, single):
        f = i.f
        op = i.op[:-1] if single else i.op
        a = self.frd(f["a"], 0)
        if op in ("fadd", "fsub", "fdiv"):
            b = self.frd(f["b"], 1)
            self.a("%s d16, %s, %s" % (op, a, b))
        elif op == "fmul":
            c = self.frd(f["c"], 1)
            self.a("fmul d16, %s, %s" % (a, c))
        elif op in ("fmadd", "fmsub", "fnmadd", "fnmsub"):
            c = self.frd(f["c"], 1)
            b = self.frd(f["b"], 2)
            # the doubles take the forms clang and GCC give the interpreter's -fma(a, c, [-]b) (the NaN signs
            # follow: a generated NaN stays positive, a NaN in a flips); the singles negate after rounding
            if op == "fmadd" or (op == "fnmadd" and single):
                self.a("fmadd d16, %s, %s, %s" % (a, c, b))
            elif op == "fnmadd":
                self.a("fnmadd d16, %s, %s, %s" % (a, c, b))   # -(a*c) - b
            elif op == "fnmsub" and not single:
                self.a("fmsub d16, %s, %s, %s" % (a, c, b))    # b - a*c
            else:
                self.a("fnmsub d16, %s, %s, %s" % (a, c, b))   # a*c - b, fused (= fma(a, c, -b))
            if op in ("fnmadd", "fnmsub") and single:
                self.a("fneg d16, d16")
        else:
            raise NotImplementedError(i.op)
        if single:
            self.a("fcvt s16, d16")
            self.a("fcvt d16, s16")
            self.fset_single(f["d"], 16)
        else:
            self.fset_double(f["d"], 16)

    def emit_fp(self, i):
        op = i.op
        if op in ("fadd", "fsub", "fmul", "fdiv", "fmadd", "fmsub", "fnmadd", "fnmsub"):
            return self.fop(i, False)
        if op in ("fadds", "fsubs", "fmuls", "fdivs", "fmadds", "fmsubs", "fnmadds", "fnmsubs"):
            return self.fop(i, True)
        if op.startswith("ps_"):
            return self.ps(i)
        if op.startswith("psq_"):
            return self.psq(i)
        f = i.f
        if op in ("fmr", "fneg", "fabs", "fnabs"):
            b = self.frd(f["b"], 16)
            if op == "fmr":
                h = self.fmap.get(f["d"])
                if h is not None:
                    if self.fmap.get(f["b"]) != h:
                        self.a("mov v%d.d[0], v%s.d[0]" % (h, b[1:]))
                else:
                    self.a("str %s, [x29, #%d]" % (b, CTX["fpr"] + 16 * f["d"]), "ctx")
                return
            if op == "fnabs":
                self.a("fabs d16, %s" % b)
                self.a("fneg d16, d16")
            else:
                self.a("%s d16, %s" % (op, b))
            return self.fset_double(f["d"], 16)
        if op == "frsp":
            b = self.frd(f["b"], 16)
            self.a("fcvt s16, %s" % b)
            self.a("fcvt d16, s16")
            return self.fset_single(f["d"], 16)
        if op in ("fcmpu", "ps_cmpu0", "ps_cmpo0"):
            return self.fcmp(i)
        if op == "fsel":
            return self.e_fsel(i)
        if op in ("fctiw", "fctiwz"):
            return self.e_fctiw(i)
        if op == "frsqrte":
            return self.e_frsqrte(i)
        raise NotImplementedError(op)

    def fset_lane0_x(self, r, x):
        """ps0 of guest FPR r = the 64 bits of x<x>, ps1 unchanged (raw-bit set_double)."""
        h = self.fmap.get(r)
        if h is not None:
            self.a("mov v%d.d[0], x%d" % (h, x))
        else:
            self.a("str x%d, [x29, #%d]" % (x, CTX["fpr"] + 16 * r), "ctx")

    def e_fsel(self, i):
        """fsel: ps0 = (fA >= 0.0) ? fC : fB, raw bits (NaN -> fB, -0.0 -> fC); ps1 unchanged. Rc=1 stays on the
        helper (the runtime executor stops on the FP record bit)."""
        f = i.f
        a, c, b = self.frd(f["a"], 0), self.frd(f["c"], 1), self.frd(f["b"], 2)
        self.a("fcmp %s, #0.0" % a)
        # ge = N==V: false when unordered (NZCV 0011); hs would pick fC for NaN (the must-differ control)
        self.a("fcsel d16, %s, %s, %s" % (c, b, "hs" if MUTATE == "fselnan" else "ge"))
        self.fset_double(f["d"], 16)

    def e_fctiw(self, i):
        """fctiwz / fctiw as the interpreter: lane 0 = zero-extended int32, 0x80000000 for NaN and anything whose
        rounded value is outside [-2^31, 2^31) (both signs: the interpreter does not saturate to 0x7FFFFFFF);
        fctiw rounds by FPSCR[RN] (0 nearest-even, 1 zero, 2 +inf, 3 -inf). ps1 unchanged, no FPSCR effects (none
        modelled); Rc=1 stays on the helper."""
        f = i.f
        b = self.frd(f["b"], 16)
        if i.op == "fctiw":
            self.a("ldr w16, [x29, #%d]" % CTX["fpscr"])
            self.a("frintn d0, %s" % b)
            self.a("frintz d1, %s" % b)
            self.a("frintp d2, %s" % b)
            self.a("frintm d3, %s" % b)
            self.a("tst w16, #1")
            self.a("fcsel d4, d1, d0, ne")      # RN 1 / 3 -> zero / -inf
            self.a("fcsel d5, d3, d2, ne")
            self.a("tst w16, #2")
            self.a("fcsel d17, d5, d4, ne")
            b = "d17"
        self.a("fcvtzs x0, %s" % b)             # 64-bit, saturating: anything outside int32 fails the check below
        self.a("movz w1, #0x8000, lsl #16")
        self.a("cmp x0, w0, sxtw")
        self.a("csel w0, w0, w1, eq")
        if MUTATE != "fctinan":
            self.a("fcmp %s, %s" % (b, b))
            self.a("csel w0, w0, w1, vc")       # NaN: fcvtzs gave 0
        self.fset_lane0_x(f["d"], 0)

    def e_frsqrte(self, i):
        """frsqrte = the Broadway estimate exactly as the interpreter (approximate_rsqrt, Dolphin table): positive
        normal inputs inline (table lookup), zero / inf / NaN / negative / denormal -> the helper out of line."""
        f = i.f
        slow, back = self.new("R"), self.new("S")
        b = self.frd(f["b"], 16)
        self.a("fmov x0, %s" % b)
        self.a("lsr x1, x0, #52")               # sign | exponent
        self.a("sub w2, w1, #1")
        self.a("cmp w2, #0x7fd")                # exponent 1..0x7FE and sign clear, else slow
        self.a("b.hs %s" % slow)
        self.a("ubfx x2, x0, #48, #4")          # table entry = (E & 1) << 4 | mantissa[51:48]
        self.a("bfi w2, w1, #4, #1")
        tab = frsqrte_tab_label()
        if FLAVOUR["macho"]:
            self.a("adrp x16, %s@PAGE" % tab)
            self.a("add x16, x16, %s@PAGEOFF" % tab)
        else:
            self.a("adrp x16, %s" % tab)
            self.a("add x16, x16, :lo12:%s" % tab)
        self.a("add x16, x16, x2, lsl #3")
        self.a("ldpsw x2, x16, [x16]")          # base, dec
        self.a("ubfx x0, x0, #37, #11")         # index % 2048 = mantissa[47:37]
        self.a("madd x2, x16, x0, x2")          # base + dec * k
        self.a("mov w16, #0xbfc")
        self.a("sub w1, w16, w1")
        self.a("lsr w1, w1, #%d" % (2 if MUTATE == "rsqexp" else 1))   # new exponent = (0xBFC - E) >> 1
        self.a("lsl x1, x1, #52")
        self.a("orr x0, x1, x2, lsl #26")
        self.fset_lane0_x(f["d"], 0)
        self.lab(back)
        ex_fail = self.exit_stub(i.pc, "helper") if NX() else None
        self.c(slow + ":")
        self.cold_helper_call(i, reload=True, fail=ex_fail)
        self.c("b %s" % back)

    def fcmp(self, i):
        f = i.f
        bf = f["bf"]
        a, b = self.frd(f["a"], 16), self.frd(f["b"], 17)
        self.cr_switch(i, bf)   # after it nothing but bf may be pending; the slow path's helper writes bf itself
        p0 = self.pend          # slow path: x17 still holds the field as before i (kept across the helper)
        self.a("fcmp %s, %s" % (a, b), "cr")
        slow = self.new("F")
        self.a("b.vs %s" % slow, "cr")
        self.a("cset x17, gt", "cr")
        self.a("csinv x17, x17, xzr, pl", "cr")
        self.cr_set(i, bf, 1)
        # unordered: not expressible in the compared form -> the helper writes it, raw is set, leave the tier
        if NX():
            ex_fail = self.exit_stub(i.pc, "helper", pend=p0)    # the step did not run: the old bf
            ex_done = self.exit_stub(i.pc + 4, "raw", pend=None)  # the helper wrote bf
            self.c(slow + ":")
            self.cold_helper_call(i, fail=ex_fail)
            self.c("b %s" % ex_done)
            return
        self.c(slow + ":")
        self.cold_helper_call(i)
        self.c("b %s" % self.exit_stub(i.pc + 4, "discard", pend=None))

    def cold_helper_call(self, i, reload=False, fail=None):
        """out-of-line helper call for instruction i (stores its inputs, reloads its outputs if reload)."""
        for r in sorted(set(i.gr)):
            h = self.gmap.get(r)
            if h is not None:
                self.c("str w%d, [x29, #%d]" % (h, CTX["gpr"] + 4 * r))
        # fw too: the step may write only lane 0 of fD, the reload below takes both lanes from ctx
        for r in sorted(set(i.fr) | (set(i.fw) if reload else set())):
            h = self.fmap.get(r)
            if h is not None:
                self.c("str q%d, [x29, #%d]" % (h, CTX["fpr"] + 16 * r))
        # x17 (CR cache / pending field) must survive the C call: the path comes back, or an exit stores it
        self.c("str x17, [sp, #-16]!")
        self.c("movz w1, #%d" % (i.w & 0xFFFF))
        self.c("movk w1, #%d, lsl #16" % (i.w >> 16))
        self.c("movz w2, #%d" % (i.pc & 0xFFFF))
        self.c("movk w2, #%d, lsl #16" % (i.pc >> 16))
        if NX():
            self.c("bl %s" % ("nufn_helper_f" if self.uses_fp else "nufn_helper"))
            self.c("ldr x17, [sp], #16")   # pop before the failure test: the fail exit leaves balanced
            self.c("cbnz w0, %s" % fail)
        else:
            self.c("bl %s" % ("nxa_helper_f" if self.uses_fp else "nxa_helper"))
            self.c("ldr x17, [sp], #16")
        if reload:
            for r in sorted(set(i.gw)):
                h = self.gmap.get(r)
                if h is not None:
                    self.c("ldr w%d, [x29, #%d]" % (h, CTX["gpr"] + 4 * r))
            for r in sorted(set(i.fw)):
                h = self.fmap.get(r)
                if h is not None:
                    self.c("ldr q%d, [x29, #%d]" % (h, CTX["fpr"] + 16 * r))

    # paired singles: whole V registers, lanes = (ps0, ps1) as doubles; the float-precision steps use .2s
    def ps(self, i):
        f, op = i.f, i.op
        D = f["d"]
        if op in ("ps_cmpu0", "ps_cmpo0"):
            return self.fcmp(i)
        if op in ("ps_neg", "ps_abs", "ps_nabs", "ps_mr"):
            b = self.vrd(f["b"], 1)
            d = self.vdst(D)
            if op == "ps_mr":
                if d != b:
                    self.a("mov v%d.16b, v%d.16b" % (d, b))
            elif op == "ps_nabs":
                self.a("fabs v%d.2d, v%d.2d" % (d, b))
                self.a("fneg v%d.2d, v%d.2d" % (d, d))
            else:
                self.a("f%s v%d.2d, v%d.2d" % (op[3:], d, b))
            return self.vfin(D, d)
        if op.startswith("ps_merge"):
            a, b = self.vrd(f["a"], 0), self.vrd(f["b"], 1)
            d = self.vdst(D)
            if op == "ps_merge00":
                self.a("zip1 v%d.2d, v%d.2d, v%d.2d" % (d, a, b))
            elif op == "ps_merge11":
                self.a("zip2 v%d.2d, v%d.2d, v%d.2d" % (d, a, b))
            elif op == "ps_merge10":
                self.a("ext v%d.16b, v%d.16b, v%d.16b, #8" % (d, a, b))
            else:  # merge01: lane0 = a0, lane1 = b1
                if d == a:
                    self.a("mov v%d.d[1], v%d.d[1]" % (d, b))
                elif d == b:
                    self.a("mov v%d.d[0], v%d.d[0]" % (d, a))
                else:
                    self.a("mov v2.16b, v%d.16b" % a)
                    self.a("mov v2.d[1], v%d.d[1]" % b)
                    self.a("mov v%d.16b, v2.16b" % d)
            return self.vfin(D, d)
        if op in ("ps_add", "ps_sub", "ps_div", "ps_mul"):
            a = self.vrd(f["a"], 0)
            b = self.vrd(f["c"] if op == "ps_mul" else f["b"], 1)
            d = self.vdst(D)
            self.a("fcvtn v2.2s, v%d.2d" % a)
            self.a("fcvtn v3.2s, v%d.2d" % b)
            self.a("f%s v2.2s, v2.2s, v3.2s" % op[3:])
            self.a("fcvtl v%d.2d, v2.2s" % d)
            return self.vfin(D, d)
        if op == "ps_muls0":
            a, c = self.vrd(f["a"], 0), self.vrd(f["c"], 1)
            d = self.vdst(D)
            self.a("fcvtn v2.2s, v%d.2d" % a)
            self.a("fcvt s3, d%d" % c)
            self.a("fmul v2.2s, v2.2s, v3.s[0]")
            self.a("fcvtl v%d.2d, v2.2s" % d)
            return self.vfin(D, d)
        if op == "ps_muls1":
            a, c = self.vrd(f["a"], 0), self.vrd(f["c"], 1)
            d = self.vdst(D)
            self.a("fmul v2.2d, v%d.2d, v%d.d[1]" % (a, c))
            self.a("fcvtn v2.2s, v2.2d")
            self.a("fcvtl v%d.2d, v2.2s" % d)
            return self.vfin(D, d)
        if op in ("ps_madd", "ps_msub", "ps_nmadd", "ps_nmsub", "ps_madds0", "ps_madds1"):
            a, b, c = self.vrd(f["a"], 0), self.vrd(f["b"], 1), self.vrd(f["c"], 3)
            d = self.vdst(D)
            if op in ("ps_msub", "ps_nmsub"):
                self.a("fneg v2.2d, v%d.2d" % b)
            else:
                self.a("mov v2.16b, v%d.16b" % b)
            if op == "ps_madds0":
                self.a("fmla v2.2d, v%d.2d, v%d.d[0]" % (a, c))
            elif op == "ps_madds1":
                self.a("fmla v2.2d, v%d.2d, v%d.d[1]" % (a, c))
            else:
                self.a("fmla v2.2d, v%d.2d, v%d.2d" % (a, c))
            if op in ("ps_nmadd", "ps_nmsub"):
                self.a("fneg v2.2d, v2.2d")
            if MUTATE == "psround":
                self.a("mov v%d.16b, v2.16b" % d)
                return self.vfin(D, d)
            self.a("fcvtn v2.2s, v2.2d")
            self.a("fcvtl v%d.2d, v2.2s" % d)
            return self.vfin(D, d)
        if op == "ps_sum0":   # lane0 = (float)a0 + (float)b1 ; lane1 = c1
            a, b, c = self.vrd(f["a"], 0), self.vrd(f["b"], 1), self.vrd(f["c"], 3)
            d = self.vdst(D)
            self.a("fcvt s2, d%d" % a)
            self.a("mov d4, v%d.d[1]" % b)
            self.a("fcvt s4, d4")
            self.a("fadd s2, s2, s4")
            self.a("fcvt d2, s2")
            if d != c:
                self.a("mov v%d.d[1], v%d.d[1]" % (d, c))
            self.a("mov v%d.d[0], v2.d[0]" % d)
            return self.vfin(D, d)
        if op == "ps_sum1":   # lane0 = (float)c0 ; lane1 = (float)(a0 + b1)
            a, b, c = self.vrd(f["a"], 0), self.vrd(f["b"], 1), self.vrd(f["c"], 3)
            d = self.vdst(D)
            self.a("mov d4, v%d.d[1]" % b)
            self.a("fadd d4, d%d, d4" % a)
            self.a("fcvt s4, d4")
            self.a("fcvt d4, s4")
            self.a("fcvt s2, d%d" % c)
            self.a("fcvt d2, s2")
            self.a("zip1 v%d.2d, v2.2d, v4.2d" % d)
            return self.vfin(D, d)
        if op == "ps_sel":   # lane = a >= 0 ? c : b
            a, b, c = self.vrd(f["a"], 0), self.vrd(f["b"], 1), self.vrd(f["c"], 3)
            d = self.vdst(D)
            self.a("fcmge v2.2d, v%d.2d, #0.0" % a)
            self.a("bsl v2.16b, v%d.16b, v%d.16b" % (c, b))
            self.a("mov v%d.16b, v2.16b" % d)
            return self.vfin(D, d)
        raise NotImplementedError(op)

    def psq(self, i):
        """GQR float types (0-3) inline; any other type -> the helper (out of line), as nxpsq0 does for GQR0."""
        f, op = i.f, i.op
        load = op.startswith("psq_l")
        slow, back = self.new("Q"), self.new("P")
        self.a("ldr w1, [x29, #%d]" % (CTX["gqr"] + 4 * f["q"]), "gqr")
        self.tb(True, "w1", 18 if load else 2, slow, "gqr")
        # the u-form writes rA in ea(); the slow path runs before it
        ff = dict(f)
        ff.update(upd=op.endswith("u"), idx=False, size=4)
        tmp = Ins(i.pc, i.w)
        tmp.f = ff
        if not load:
            s_ = self.vrd(f["t"], 4)
            if f["wbit"]:
                self.a("fcvt s16, d%d" % s_)
                self.a("rev32 v16.8b, v16.8b")
            else:
                self.a("fcvtn v16.2s, v%d.2d" % s_)
                self.a("rev32 v16.8b, v16.8b")
        ea = self.ea(tmp)
        addr = "[x28, %s, uxtw]" % ea
        if load:
            d = self.vdst(f["t"])
            if f["wbit"]:
                self.access("ldr s16, %s" % addr, i)
                self.upd_finish()
                self.a("rev32 v16.8b, v16.8b")
                self.a("fcvt d16, s16")
                self.a("fmov d17, #1.0")
                self.a("zip1 v%d.2d, v16.2d, v17.2d" % d)
            else:
                self.access("ldr d16, %s" % addr, i)
                self.upd_finish()
                self.a("rev32 v16.8b, v16.8b")
                self.a("fcvtl v%d.2d, v16.2s" % d)
            self.vfin(f["t"], d)
        else:
            self.access("str %s, %s" % ("s16" if f["wbit"] else "d16", addr), i)
            self.upd_finish()
        self.lab(back)
        ex_fail = self.exit_stub(i.pc, "helper") if NX() else None
        self.c(slow + ":")
        self.cold_helper_call(i, reload=True, fail=ex_fail)
        self.c("b %s" % back)

    # ---- branches
    def target_label(self, t):
        if NX():
            return L("B%08X_%08X" % (self.fn.entry, t))
        return ".B%08X_%08X" % (self.fn.entry, t)

    def cond_branch(self, i, lab_taken, invert=False):
        """emit the CR / CTR test of a bc-type instruction: jump to lab_taken when the branch is taken
        (or when it is NOT taken if invert)."""
        bo, bi = i.f["bo"], i.f["bi"]
        dec = not (bo & 4)
        test = not (bo & 16)
        if NX() and test and getattr(self, "fused", None) is None and self.cache != (bi >> 2):
            # a field the tier did not write may be raw (0x10|nibble in crso): the interpreter takes the branch
            self.a("ldrb w0, [x29, #%d]" % (CTX["crso"] + (bi >> 2)), "cr")
            self.tb(True, "w0", 4, self.exit_stub(i.pc, "raw"), "cr")
        if dec:
            self.a("sub w25, w25, #1")
        conds = []
        if dec:
            conds.append(("ctr0" if bo & 2 else "ctrnz", None))
        if test:
            conds.append(("cr", bool(bo & 8)))
        if not conds:
            if not invert:
                self.a("b %s" % lab_taken)
            return
        # taken = AND of conds.  invert: jump when any cond fails.
        if not invert and len(conds) == 2:
            skip = self.new("S")
            self.one_cond(conds[0], bi, skip, negate=True)
            self.one_cond(conds[1], bi, lab_taken, negate=False)
            self.lab(skip)
            return
        if invert:
            for cd in conds:
                self.one_cond(cd, bi, lab_taken, negate=True)
            return
        self.one_cond(conds[0], bi, lab_taken, negate=False)

    def one_cond(self, cd, bi, lab, negate):
        kind, val = cd
        if kind == "ctrnz":
            self.a("%s w25, %s" % ("cbz" if negate else "cbnz", lab))
            return
        if kind == "ctr0":
            self.a("%s w25, %s" % ("cbnz" if negate else "cbz", lab))
            return
        field, bit = bi >> 2, bi & 3
        want = val if not negate else not val     # branch when CR bit == want
        fz = getattr(self, "fused", None)
        if fz is not None:
            self.fused = None
            kind2 = fz[0]
            if kind2 in ("flags", "flags64"):
                unsigned = fz[1] if kind2 == "flags" else False
                if bit == 2:
                    cc = "eq" if want else "ne"
                elif bit == 0:
                    cc = ("lo" if want else "hs") if unsigned and kind2 == "flags" else ("lt" if want else "ge")
                else:
                    cc = ("hi" if want else "ls") if unsigned and kind2 == "flags" else ("gt" if want else "le")
                self.a("b.%s %s" % (cc, lab))
                return
            if kind2 == "rc":
                w = fz[1]
                if bit == 2:
                    self.a("%s %s, %s" % ("cbz" if want else "cbnz", w, lab))
                elif bit == 0:
                    self.tb(want, w, 31, lab)
                else:
                    self.a("cmp %s, #0" % w)
                    self.a("b.%s %s" % ("gt" if want else "le", lab))
                return
        if self.cache == field:
            v = "x17"
        elif self.pend is not None:   # x17 holds a pending field: read this one into x16
            self.a("ldr x16, [x29, #%d]" % (CTX["crv"] + 8 * field), "cr")
            v = "x16"
        else:
            self.a("ldr x17, [x29, #%d]" % (CTX["crv"] + 8 * field), "cr")
            self.cache, self.clean = field, None
            v = "x17"
        if bit == 2:
            self.a("%s w%s, %s" % ("cbz" if want else "cbnz", v[1:], lab))
        elif bit == 0:
            self.tb(want, v, 63, lab)
        elif bit == 1:
            self.a("cmp %s, #0" % v)
            self.a("b.%s %s" % ("gt" if want else "le", lab))
        else:
            # SO: crso byte (0 -> XER.SO)
            if self.pend is not None and self.pend[0] == field:
                self.cr_mat()
            self.a("ldrb w0, [x29, #%d]" % (CTX["crso"] + field), "cr")
            self.a("ldr w1, [x29, #%d]" % CTX["xer"], "cr")
            self.a("lsr w1, w1, #31", "cr")
            self.a("sub w2, w0, #1", "cr")
            self.a("cmp w0, #0", "cr")
            self.a("csel w0, w1, w2, eq", "cr")
            self.a("%s w0, %s" % ("cbnz" if want else "cbz", lab))

    def goto(self, t, cond_i=None):
        """direct transfer to guest pc t (unconditional)."""
        if t in self.fn.bstart:
            self.a("b %s" % self.target_label(t))
        elif t in self.set_entries:
            self.cr_mat()
            self.epilogue_x30()
            self.a("b %s" % fsym(t))
        else:
            self.a("b %s" % self.exit_stub(t, "leave"))

    def epilogue_x30(self):
        if self.nonleaf:
            self.a("ldr x30, [sp], #16")

    def e_b(self, i):
        if i.f["lk"]:
            return self.call(i, i.target)
        self.goto(i.target)

    def e_bc(self, i):
        if i.f["lk"]:
            # conditional call: skip when not taken
            self.cr_mat()
            skip = self.new("S")
            self.cond_branch(i, skip, invert=True)
            self.call(i, i.target, conditional=True)
            self.lab(skip)
            return
        t = i.target
        if t in self.fn.bstart:
            self.cond_branch(i, self.target_label(t))
        else:
            lab = self.new("T")
            self.cond_branch(i, lab)
            # taken path out of the function: cold
            self.c(lab + ":")
            if t in self.set_entries:
                self.cold_cr()
                if self.nonleaf:
                    self.c("ldr x30, [sp], #16")
                self.c("b %s" % fsym(t))
            else:
                self.c("b %s" % self.exit_stub(t, "leave"))

    def e_bclr(self, i):
        bo = i.f["bo"]
        if i.f["lk"]:
            self.cr_mat()
            skip = None
            if bo & 0x14 != 0x14:
                skip = self.new("S")
                self.cond_branch(i, skip, invert=True)
            self.a("mov w16, w26")
            self.movimm("w26", i.pc + 4)
            self.ext_bridge("w16", i.pc + 4, counted=False)
            self.count[self.block]["icall"] += ICALL_A64 - 3
            if skip:
                self.lab(skip)
            return
        if bo & 0x14 == 0x14:
            self.ret()
            return
        skip = self.new("S")
        self.cond_branch(i, skip, invert=True)
        p = self.pend
        self.ret()
        self.pend = p        # not taken: x17 still holds it
        self.lab(skip)

    def ret(self):
        self.cr_mat()
        self.epilogue_x30()
        self.a("ret")

    def e_bcctr(self, i):
        f = i.f
        if f["lk"]:
            self.cr_mat()
            skip = None
            if f["bo"] & 0x14 != 0x14:
                skip = self.new("S")
                self.cond_branch(i, skip, invert=True)
            self.a("movz w26, #%d" % ((i.pc + 4) & 0xFFFF))
            self.a("movk w26, #%d, lsl #16" % ((i.pc + 4) >> 16))
            # counted as a tier indirect call (page-table lookup + blr + return check); bridged in the harness
            self.ext_bridge("w25", i.pc + 4, counted=False)
            self.count[self.block]["icall"] += ICALL_A64 - 2
            if skip:
                self.lab(skip)
            return
        skip = None
        if f["bo"] & 0x14 != 0x14:
            skip = self.new("S")
            self.cond_branch(i, skip, invert=True)
        self.a("and w16, w25, #0xfffffffc")
        self.a("b %s" % self.exit_stub(0, "leave", pcreg="w16"))
        if skip:
            self.lab(skip)

    def call(self, i, t, conditional=False):
        nxt = i.pc + 4
        if t in self.set_entries:
            self.cr_mat()      # the callee may leave the tier itself (other paths: ext_bridge / the exit stub)
            self.movimm("w26", nxt)
            self.a("bl %s" % fsym(t))
            lab = self.new("R")
            self.movimm("w0", nxt)
            self.a("cmp w26, w0")
            self.a("b.ne %s" % self.far("nufn_discard_lr") if NX() else "b.ne nxa_discard_lr")
            self.cache = self.clean = None
            return
        imp = t in self.imports
        self.movimm("w26", nxt)
        if NX() and not imp:
            # stage 1: a direct call out of the hot set leaves the tier (the executor runs the callee)
            self.a("b %s" % self.exit_stub(t, "leave", refund=0))
            return
        if imp:
            full = FULL_BRIDGE_IMPORTS.search(self.imports.get(t, "") or "") is not None
            self.ext_bridge(t, nxt, counted=True, abi=not full)
        else:
            # outside the 12: counted as a tier call (closed hot list), bridged to the C model in the harness
            n0 = sum(self.count[self.block].values())
            self.ext_bridge(t, nxt, counted=False)
            self.count[self.block]["tiercall"] += TIER_CALL_A64 - 2   # the 2 movs of w26 were counted as code

    # ---- function
    def emit(self):
        """nxa64cr: the pending CR field at each block entry is a forward fixpoint over the emission itself
        (pend_in[b] = the pending field every in-function predecessor hands over, else None; an edge whose source
        holds another pending field stores it before the branch). Emission is re-run until pend_in is stable."""
        fn = self.fn
        self.live_after = cr_liveness(fn, self.set_entries)
        preds = collections.defaultdict(set)
        for k, (s, _) in enumerate(fn.blocks):
            for t in fn.succs(k):
                preds[t].add(s)
        top = object()
        SHARED = ("fn", "gmap", "fmap", "set_entries", "imports", "live_after")
        pin = {s: (None if s == fn.entry else top) for s, _ in fn.blocks}
        state0 = dict(self.__dict__)
        for it in range(40):
            self.__dict__.clear()
            self.__dict__.update({k: (copy.copy(v) if isinstance(v, (list, dict, set)) and k not in SHARED else v)
                                  for k, v in state0.items()})
            self.out, self.cold = [], []
            self.count = collections.defaultdict(collections.Counter)
            self.native_units, self.units = collections.Counter(), collections.Counter()
            self.pend_in = {s: (None if v is top else v) for s, v in pin.items()}
            self.pend_accept = {s: v is top for s, v in pin.items()}
            self.edges = {}
            body = self.emit_body()
            new = {}
            for s, _ in fn.blocks:
                # a predecessor whose x17 holds the same field equal to the context (clean) is compatible:
                # storing it again at an exit is harmless
                vals = [self.edges.get((q, s)) for q in preds[s]]
                pends = {v for v in vals if v is not None and v[0] != "c"}
                v0 = next(iter(pends)) if len(pends) == 1 else None
                if s == fn.entry or v0 is None or any(v != v0 and v != ("c",) + v0 for v in vals):
                    new[s] = None
                else:
                    new[s] = v0
            if new == pin:
                return body
            pin = new if it < 30 else {s: None for s in pin}
        raise SystemExit("fn %08X: CR pending fixpoint did not converge" % fn.entry)

    def edge_fix(self, s, targets, branch):
        """hand the pending field to each in-function target; store it first unless every target takes it (or it is
        dead there). The value recorded per edge is the state at the transfer itself: None after a store, and a
        branch may reload x17 (cache miss, no pending field), so a clean x17 counts only on a plain fall-through."""
        need = False
        for t in targets:
            if self.pend is not None and not self.pend_accept[t] and self.pend_in[t] != self.pend and \
                    self.fn.cr_live_in.get(t, ALL_CR) & (1 << self.pend[0]):
                need = True
        if need:
            self.cr_mat()
        if self.pend is not None:
            val = self.pend
        elif not branch and self.clean is not None and self.cache == self.clean[0]:
            val = ("c",) + self.clean
        else:
            val = None
        for t in targets:
            self.edges.setdefault((s, t), val)

    def emit_body(self):
        fn = self.fn
        self.out.append("    .p2align 4")
        self.out.append("    .global %s" % fsym(fn.entry))
        self.out.append("%s:" % fsym(fn.entry))
        self.block = fn.entry
        self.cur_block = (fn.entry, 0)
        if NX() and self.nonleaf:
            # host stack bound (recursion through tier calls): leave at the entry, nothing charged yet
            self.a("ldr x16, [x29, #%d]" % CTX["stack_limit"], "budget")
            self.a("cmp sp, x16", "budget")
            self.a("b.lo %s" % self.exit_stub(fn.entry, "stack", refund=0), "budget")
        if self.nonleaf:
            self.a("str x30, [sp, #-16]!")
        # the entry checkpoint must not re-push x30 on a loop back to the entry
        self.out.append("%s:" % self.target_label(fn.entry))
        self.fused = None
        self.fused_unsigned = False
        self.cache_field0 = False
        self.cur_fd = 0
        for k, (s, lst) in enumerate(fn.blocks):
            self.block = s
            self.pend = self.pend_in[s]
            self.cache = self.pend[0] if self.pend is not None else None
            self.clean = self.pend
            if s != fn.entry:
                self.out.append("%s:" % self.target_label(s))
            self.cur_block = (s, len(lst))
            if NX():
                # exact: a block runs only when the slice holds all of it (the block tier's rule)
                n = len(lst)
                ex = self.exit_stub(s, "budget", refund=n)
                if n < 4096:
                    self.a("subs x27, x27, #%d" % n, "budget")
                else:
                    self.a("sub x27, x27, #%d, lsl #12" % (n >> 12), "budget")
                    self.a("subs x27, x27, #%d" % (n & 0xFFF), "budget")
                self.a("b.mi %s" % ex, "budget")
            elif s in fn.headers:
                ex = self.exit_stub(s, "budget")
                self.a("subs x27, x27, #1", "budget")
                self.a("b.mi %s" % ex, "budget")
            self.cur_list = lst
            for pos, i in enumerate(lst):
                self.cur_pos = pos
                if i.op != "bc":
                    self.fused = None
                self.units[s] += i.units
                if not i.native:
                    self.helper(i)
                    continue
                self.native_units[s] += i.units
                if pos == len(lst) - 1 and i.kind in ("jump", "cond") and not i.f.get("lk"):
                    tg = [i.target] if i.target in fn.bstart else []
                    if i.kind == "cond" and i.pc + 4 in fn.bstart:
                        tg.append(i.pc + 4)
                    self.edge_fix(s, tg, True)
                if i.op in FP_OPS:
                    self.emit_fp(i)
                elif i.mem and i.op not in ("lmw", "stmw"):
                    self.e_mem(i)
                else:
                    self.emit_ins(i)
            # fall-through out of the block
            last = lst[-1]
            nxt = last.pc + 4
            ends = last.kind in ("jump", "ret", "ijump") and last.f.get("bo", 20) & 0x14 == 0x14
            if last.kind == "jump" and last.op == "b":
                ends = True
            if last.op == "bclr" and last.f["bo"] & 0x14 == 0x14:
                ends = True
            if last.op == "bcctr" and not last.f["lk"] and last.f["bo"] & 0x14 == 0x14:
                ends = True
            if not ends:
                if nxt in fn.bstart:
                    self.edge_fix(s, [nxt], False)
                k1 = k + 1
                if k1 < len(fn.blocks) and fn.blocks[k1][0] == nxt:
                    pass
                else:
                    self.goto(nxt)
        return self.out + self.cold


RUNTIME_S = r"""
    .text
    .p2align 4
    .global nxa_enter
// x0 = ctx, x1 = function. Loads the fixed map, calls, stores it back. Returns ctx.reason.
nxa_enter:
    stp x29, x30, [sp, #-176]!
    stp x19, x20, [sp, #16]
    stp x21, x22, [sp, #32]
    stp x23, x24, [sp, #48]
    stp x25, x26, [sp, #64]
    stp x27, x28, [sp, #80]
    stp d8, d9, [sp, #96]
    stp d10, d11, [sp, #112]
    stp d12, d13, [sp, #128]
    stp d14, d15, [sp, #144]
    mov x29, x0
    mov x2, sp
    str x2, [x29, #SAVED_SP]
    ldr x28, [x29, #BASE]
    ldr x27, [x29, #BUDGET]
    mov x16, x1
LOADMAP
    blr x16
    // guest blr out of the root: pc = LR & ~3
    and w0, w26, #0xfffffffc
    str w0, [x29, #PC]
STOREMAP
    str x27, [x29, #BUDGET]
    movz w0, #0
    b nxa_leave
    .global nxa_unwind
nxa_unwind:
    ldr x2, [x29, #SAVED_SP]
    mov sp, x2
nxa_leave:
    str w0, [x29, #REASON]
    ldp x19, x20, [sp, #16]
    ldp x21, x22, [sp, #32]
    ldp x23, x24, [sp, #48]
    ldp x25, x26, [sp, #64]
    ldp x27, x28, [sp, #80]
    ldp d8, d9, [sp, #96]
    ldp d10, d11, [sp, #112]
    ldp d12, d13, [sp, #128]
    ldp d14, d15, [sp, #144]
    ldp x29, x30, [sp], #176
    ret
// return check failed: guest LR is not the pc after the call -> leave the tier at LR
nxa_discard_lr:
    and w0, w26, #0xfffffffc
    str w0, [x29, #PC]
STOREMAP
    str x27, [x29, #BUDGET]
    movz w0, #2
    b nxa_unwind
// a bridge returned to an unexpected guest pc (ctx.pc already holds it; the map was reloaded)
nxa_discard_pc:
STOREMAP
    str x27, [x29, #BUDGET]
    movz w0, #2
    b nxa_unwind
// one interpreter step on the context (w1 = word, w2 = pc). Saves the caller-saved mapped registers.
nxa_helper:
    stp x30, x3, [sp, #-112]!
    stp x4, x5, [sp, #16]
    stp x6, x7, [sp, #32]
    stp x8, x9, [sp, #48]
    stp x10, x11, [sp, #64]
    stp x12, x13, [sp, #80]
    stp x14, x15, [sp, #96]
    ldr x16, [x29, #HELPER]
    mov x0, x29
    blr x16
    ldp x4, x5, [sp, #16]
    ldp x6, x7, [sp, #32]
    ldp x8, x9, [sp, #48]
    ldp x10, x11, [sp, #64]
    ldp x12, x13, [sp, #80]
    ldp x14, x15, [sp, #96]
    ldp x30, x3, [sp], #112
    ret
nxa_helper_f:
    stp q8, q9, [sp, #-368]!
    stp q10, q11, [sp, #32]
    stp q12, q13, [sp, #64]
    stp q14, q15, [sp, #96]
    stp q18, q19, [sp, #128]
    stp q20, q21, [sp, #160]
    stp q22, q23, [sp, #192]
    stp q24, q25, [sp, #224]
    stp q26, q27, [sp, #256]
    stp q28, q29, [sp, #288]
    stp q30, q31, [sp, #320]
    str x30, [sp, #352]
    bl nxa_helper
    ldr x30, [sp, #352]
    ldp q10, q11, [sp, #32]
    ldp q12, q13, [sp, #64]
    ldp q14, q15, [sp, #96]
    ldp q18, q19, [sp, #128]
    ldp q20, q21, [sp, #160]
    ldp q22, q23, [sp, #192]
    ldp q24, q25, [sp, #224]
    ldp q26, q27, [sp, #256]
    ldp q28, q29, [sp, #288]
    ldp q30, q31, [sp, #320]
    ldp q8, q9, [sp], #368
    ret
// outside call: the map was flushed; w1 = guest target. ctx.lr was stored by the flush.
nxa_ext:
    str x30, [sp, #-16]!
    ldr x16, [x29, #EXTCALL]
    mov x0, x29
    str x27, [x29, #BUDGET]
    blr x16
    ldr x27, [x29, #BUDGET]
    ldr x30, [sp], #16
    ret
// frsqrte estimate table (base, dec) x 32, = kFrsqrteTable in nWiiURuntime ppc_semantics_inl.h (Dolphin FloatUtils)
    .p2align 3
    .global nxa_frsqrte_tab
nxa_frsqrte_tab:
"""


FRSQRTE_TAB = [(27781120, -1384), (24950784, -1267), (22358016, -1165), (19972096, -1077), (17768448, -999), (15724544, -930), (13819904, -869), (12042240, -814), (10375168, -764), (8810496, -720), (7335936, -680), (5945344, -643), (4628480, -609), (3381248, -579), (2197504, -550), (1071104, -523), (67084288, -1956), (63082496, -1792), (59416576, -1648), (56041472, -1522), (52924416, -1412), (50032640, -1316), (47341568, -1228), (44826624, -1150), (42471424, -1082), (40259584, -1018), (38174720, -962), (36204544, -910), (34344960, -862), (32579584, -818), (30904320, -778), (29310976, -742)]


def runtime_s(gmap, fmap):
    load = ["    ldr w%d, [x29, #%d]" % (h, CTX["gpr"] + 4 * r) for r, h in sorted(gmap.items())]
    load += ["    ldr q%d, [x29, #%d]" % (h, CTX["fpr"] + 16 * r) for r, h in sorted(fmap.items())]
    load += ["    ldr w26, [x29, #%d]" % CTX["lr"], "    ldr w25, [x29, #%d]" % CTX["ctr"]]
    store = [l.replace("ldr", "str") for l in load]
    s = RUNTIME_S
    for k, v in (("SAVED_SP", "saved_sp"), ("BASE", "base"), ("BUDGET", "budget"), ("PC", "pc"), ("REASON", "reason"),
                 ("HELPER", "helper"), ("EXTCALL", "extcall")):
        s = s.replace("#" + k + "]", "#%d]" % CTX[v])
    s = s.replace("LOADMAP\n", "\n".join(load) + "\n").replace("STOREMAP\n", "\n".join(store) + "\n")
    return s + "".join("    .word %d, %d\n" % e for e in FRSQRTE_TAB)


RUNTIME_NX = r"""
    .text
    .p2align 4
    .global ENTER
// nxa64s1 bridge: x0 = CPUContext*, x1 = tier function. Loads the fixed map, calls, stores it back.
// Returns the exit reason (ctx.fn.reason). Nested entries (an indirect call from C back into the tier) chain
// ctx.fn.saved_sp through the frame.
ENTER:
    stp x29, x30, [sp, #-192]!
    stp x19, x20, [sp, #16]
    stp x21, x22, [sp, #32]
    stp x23, x24, [sp, #48]
    stp x25, x26, [sp, #64]
    stp x27, x28, [sp, #80]
    stp d8, d9, [sp, #96]
    stp d10, d11, [sp, #112]
    stp d12, d13, [sp, #128]
    stp d14, d15, [sp, #144]
    mov x29, x0
    ldr x2, [x29, #SAVED_SP]
    str x2, [sp, #160]
    mov x2, sp
    str x2, [x29, #SAVED_SP]
    ldr x28, [x29, #BASE]
    ldr x27, [x29, #BUDGET]
    mov x16, x1
LOADMAP
    blr x16
    // guest blr out of the root: pc = LR & ~3
    and w0, w26, #0xfffffffc
    movz w1, #0
    .global nufn_exit
// w0 = guest pc, w1 = reason, the map in registers
nufn_exit:
STOREMAP
    str w0, [x29, #PC]
    str x27, [x29, #BUDGET]
    str w1, [x29, #REASON]
nufn_unwind:
    ldr x2, [x29, #SAVED_SP]
    mov sp, x2
    ldr x2, [sp, #160]
    str x2, [x29, #SAVED_SP]
    ldr w0, [x29, #REASON]
    ldp x19, x20, [sp, #16]
    ldp x21, x22, [sp, #32]
    ldp x23, x24, [sp, #48]
    ldp x25, x26, [sp, #64]
    ldp x27, x28, [sp, #80]
    ldp d8, d9, [sp, #96]
    ldp d10, d11, [sp, #112]
    ldp d12, d13, [sp, #128]
    ldp d14, d15, [sp, #144]
    ldp x29, x30, [sp], #192
    ret
// return check failed: guest LR is not the pc after the call -> leave the tier at LR
nufn_discard_lr:
    and w0, w26, #0xfffffffc
    movz w1, #2
    b nufn_exit
// a C call (import / indirect) ended somewhere else: ctx holds pc, budget, reason and everything the flush
// stored; store what an ABI flush kept in callee-saved registers, then unwind
nufn_exit_ext_abi:
KEPTMAP
nufn_exit_ext_full:
    b nufn_unwind
// one interpreter step (w1 = word, w2 = pc); w0 = status. Saves the caller-saved mapped registers.
nufn_helper:
    stp x30, x3, [sp, #-112]!
    stp x4, x5, [sp, #16]
    stp x6, x7, [sp, #32]
    stp x8, x9, [sp, #48]
    stp x10, x11, [sp, #64]
    stp x12, x13, [sp, #80]
    stp x14, x15, [sp, #96]
    str x27, [x29, #BUDGET]
    mov x0, x29
    bl HELPERC
    ldp x4, x5, [sp, #16]
    ldp x6, x7, [sp, #32]
    ldp x8, x9, [sp, #48]
    ldp x10, x11, [sp, #64]
    ldp x12, x13, [sp, #80]
    ldp x14, x15, [sp, #96]
    ldp x30, x3, [sp], #112
    ret
nufn_helper_f:
    stp q8, q9, [sp, #-368]!
    stp q10, q11, [sp, #32]
    stp q12, q13, [sp, #64]
    stp q14, q15, [sp, #96]
    stp q18, q19, [sp, #128]
    stp q20, q21, [sp, #160]
    stp q22, q23, [sp, #192]
    stp q24, q25, [sp, #224]
    stp q26, q27, [sp, #256]
    stp q28, q29, [sp, #288]
    stp q30, q31, [sp, #320]
    str x30, [sp, #352]
    bl nufn_helper
    ldr x30, [sp, #352]
    ldp q10, q11, [sp, #32]
    ldp q12, q13, [sp, #64]
    ldp q14, q15, [sp, #96]
    ldp q18, q19, [sp, #128]
    ldp q20, q21, [sp, #160]
    ldp q22, q23, [sp, #192]
    ldp q24, q25, [sp, #224]
    ldp q26, q27, [sp, #256]
    ldp q28, q29, [sp, #288]
    ldp q30, q31, [sp, #320]
    ldp q8, q9, [sp], #368
    ret
// import / indirect call (w1 = guest target, w2 = return pc); the map was flushed (all, or the ABI set) and is
// reloaded by the caller. w0 = 0: back at w2, continue; else leave through nufn_exit_ext_*.
nufn_ext:
nufn_ext_f:
    str x30, [sp, #-16]!
    str x27, [x29, #BUDGET]
    mov x0, x29
    bl EXTC
    ldr x27, [x29, #BUDGET]
    ldr x30, [sp], #16
    ret
"""


def text_section():
    """nxa64s1: the NX (ELF) tier goes in its own input section .text.nufn, which the Switch link places right
    after the runtime (platform/switch/CMakeLists.txt: near nufn_helper_c / nufn_ext_c, no long-branch stubs)."""
    if NX() and not FLAVOUR["macho"]:
        return "    .section .text.nufn,\"ax\",%progbits"
    return "    .text"


def frsqrte_tab_label():
    """the frsqrte table: assembler-local in the NX tier object, global in the harness blob."""
    return L("nufn_frsqrte_tab") if NX() else "nxa_frsqrte_tab"


def frsqrte_tab_asm():
    return ("    .p2align 3\n%s:\n" % frsqrte_tab_label()) + "".join("    .word %d, %d\n" % e for e in FRSQRTE_TAB)


def runtime_nx(gmap, fmap):
    load = ["    ldr w%d, [x29, #%d]" % (h, CTX["gpr"] + 4 * r) for r, h in sorted(gmap.items())]
    load += ["    ldr q%d, [x29, #%d]" % (h, CTX["fpr"] + 16 * r) for r, h in sorted(fmap.items())]
    load += ["    ldr w26, [x29, #%d]" % CTX["lr"], "    ldr w25, [x29, #%d]" % CTX["ctr"]]
    store = [l.replace("ldr", "str") for l in load]
    # revD: the ABI bridge stores every mapped GPR before the C call, so the context is authoritative on an
    # ext exit; storing the callee-saved copies again would undo a handler's write to a nonvolatile register
    kept = []
    s = RUNTIME_NX.replace("\n    .text\n", "\n" + text_section() + "\n", 1)
    for k, v in (("SAVED_SP", "saved_sp"), ("BASE", "base"), ("BUDGET", "budget"), ("PC", "pc"),
                 ("REASON", "reason")):
        s = s.replace("#" + k + "]", "#%d]" % CTX[v])
    s = s.replace("ENTER", csym("nufn_enter")).replace("HELPERC", csym("nufn_helper_c")).replace("EXTC",
                                                                                              csym("nufn_ext_c"))
    s = s.replace("LOADMAP\n", "\n".join(load) + "\n").replace("STOREMAP\n", "\n".join(store) + "\n")
    s = s.replace("KEPTMAP\n", ("\n".join(kept) + "\n") if kept else "")
    return s + frsqrte_tab_asm()


def fn_crc(text, entry, end):
    """crc32 of the guest words [entry, end), then of every branch override in the range (sorted, source + target
    big-endian): the runtime folds in its image.branch_overrides the same way (fn_tier.cpp activate), so a tier
    built without (or with other) override rows is rejected instead of calling raw link-time targets."""
    import zlib
    crc = zlib.crc32(text[entry - T0:end - T0])
    for src in sorted(a for a in BRANCH_OVERRIDES if entry <= a < end):
        crc = zlib.crc32(struct.pack(">II", src, BRANCH_OVERRIDES[src]), crc)
    return crc & 0xFFFFFFFF


def nx_tables(fns, text, emitters):
    """nufn_table (entry pc, end, crc32 of the guest words [pc, end), flags, symbol) + the fault-site entries."""
    import zlib
    out = ["    .data", "    .p2align 3", "    .global %s" % csym("nufn_table"), csym("nufn_table") + ":"]
    for fn in fns:
        crc = fn_crc(text, fn.entry, fn.end)
        out.append("    .long 0x%08X, 0x%08X, 0x%08X, %d" % (fn.entry, fn.end, crc, len(fn.ins)))
        out.append("    .quad %s" % fsym(fn.entry))
    out += ["    .global %s" % csym("nufn_table_count"), csym("nufn_table_count") + ":", "    .quad %d" % len(fns)]
    sites = [e for em in emitters for e in em.extab]
    if FLAVOUR["macho"]:
        out += ["    .section __DATA,__nwii_extab", "    .p2align 3"]
        for m, f in sites:
            out.append("    .quad %s, %s" % (m, f))
    else:
        out += ["    .pushsection nwii_extab,\"aw\"", "    .balign 4"]
        for m, f in sites:
            out += ["    .long %s - ." % m, "    .long %s - ." % f]
        out.append("    .popsection")
    out.append(text_section())
    return out


# ------------------------------------------------------------------------------------------------ driver
def load_text(path):
    return open(path, "rb").read()


def fn_bounds(funcs_path, entries):
    with open(funcs_path) as fh:
        starts = sorted(int(l.split()[0], 16) for l in fh if l.strip())
    out = {}
    for e in entries:
        k = bisect.bisect_right(starts, e)
        out[e] = starts[k] if k < len(starts) else e + 0x4000
    return out


def allocate(fns, bweight):
    """fixed map from weighted register use over all functions."""
    gw, fw = collections.Counter(), collections.Counter()
    for fn in fns:
        for s, lst in fn.blocks:
            wgt = bweight.get(s, 0) + 1e-6
            for i in lst:
                for r in i.gr + i.gw:
                    gw[r] += wgt
                for r in i.fr + i.fw:
                    fw[r] += wgt
    gw[1] += 1e12
    gw.pop(0, None) if False else None
    gregs = [r for r, _ in gw.most_common()][:len(GPR_HOSTS)]
    fregs = [r for r, _ in fw.most_common()][:len(FPR_HOSTS)]
    # nonvolatile guest registers prefer callee-saved hosts (they survive an import call without a reload)
    cs = [h for h in GPR_HOSTS if h >= 19]
    cl = [h for h in GPR_HOSTS if h < 16]
    gmap = {}
    for r in gregs:
        if r not in ABI_VOLATILE_GPR and cs:
            gmap[r] = cs.pop(0)
    for r in gregs:
        if r in gmap:
            continue
        gmap[r] = cl.pop(0) if cl else cs.pop(0)
    fmap = {r: FPR_HOSTS[k] for k, r in enumerate(fregs)}
    return gmap, fmap


def build(text, funcs_path, entries, imports, bweight, harness=True):
    bounds = fn_bounds(funcs_path, entries)
    fns = [Fn(e, bounds[e], text) for e in entries]
    if NX() and MUTATE != "noovr":
        # nxa64imp: a direct branch out of the text image that is no (run-time) import is a link-time target the
        # runtime overrides (an import stub): emitting it would leave the tier at an unmapped pc
        stray = sorted({(i.pc, i.target) for fn in fns for i in fn.ins.values()
                        if i.kind in ("call", "jump", "cond") and i.target is not None and i.target not in imports
                        and not T0 <= i.target < T0 + len(text)})
        if stray:
            raise SystemExit("nx flavour: %d direct branch(es) leave the text image to a non-import, e.g. %s: pass "
                             "--branch-overrides (tools/wiiu_rpx_branch_overrides.py) and run-time --imports"
                             % (len(stray), ", ".join("%08X->%08X" % r for r in stray[:4])))
    gmap, fmap = allocate(fns, bweight)
    set_entries = set(entries)
    uses_fp = bool(fmap)
    lines = ["// generated by wiiu_a64_emit.py (%s). Holds translated game code: keep local." %
             ("nxa64s1 NX tier" if NX() else "fablefn rev 2 P2b"), text_section()]
    emitters = []
    for fn in fns:
        em = Emit(fn, gmap, fmap, set_entries, imports, "harness", uses_fp)
        body = em.emit()
        if not em.nonleaf and any(l.lstrip().startswith("bl ") for l in body):
            raise SystemExit("fn %08X: host bl in a function treated as leaf (x30 not saved)" % fn.entry)
        lines += body
        emitters.append(em)
    if NX():
        lines.append(runtime_nx(gmap, fmap))
        lines += nx_tables(fns, text, emitters)
    else:
        lines.append(runtime_s(gmap, fmap))
    return fns, emitters, gmap, fmap, "\n".join(lines) + "\n"


def per_block_cost(em):
    """block -> (A64 on the counted path, units, native units, category counter)."""
    out = {}
    for s, _ in em.fn.blocks:
        c = em.count.get(s, collections.Counter())
        counted = sum(n for k, n in c.items() if k != "bridge_model")
        out[s] = (counted, em.units.get(s, 0), em.native_units.get(s, 0), c)
    return out


def report(fns, emitters, fweight, bweight, out=sys.stdout):
    """weighted A64/unit + native share. fweight: function -> HW samples; bweight: block -> entries (Mac)."""
    rows = []
    tot_w = sum(fweight.get(fn.entry, 0) for fn in fns)
    agg_a64 = agg_units = agg_nat = 0.0
    cats = collections.Counter()
    for fn, em in zip(fns, emitters):
        pb = per_block_cost(em)
        a64 = units = nat = 0.0
        fc = collections.Counter()
        for s, (n, u, nu, c) in pb.items():
            e = bweight.get(s, 0)
            a64 += e * n
            units += e * u
            nat += e * nu
            for k, v in c.items():
                if k != "bridge_model":
                    fc[k] += e * v
        if units == 0:
            rows.append((fn.entry, fweight.get(fn.entry, 0), None, None, 0))
            continue
        share = fweight.get(fn.entry, 0) / tot_w
        agg_a64 += share * a64 / units
        agg_nat += share * nat / units
        for k, v in fc.items():
            cats[k] += share * v / units
        rows.append((fn.entry, fweight.get(fn.entry, 0), a64 / units, nat / units, len(fn.ins)))
    return rows, agg_a64, agg_nat, cats


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--text", required=True)
    ap.add_argument("--funcs", required=True)
    ap.add_argument("--functions", required=True)
    ap.add_argument("--imports", default="", help='"pc name": the RUN-TIME import addresses (image.imports)')
    ap.add_argument("--branch-overrides", default="",
                    help='"source target" rows (tools/wiiu_rpx_branch_overrides.py); nx flavour: required for a '
                         'real game (a call out of the text image that is neither an import nor overridden fails)')
    ap.add_argument("--fweights", default="", help="tsv: function hex, HW samples")
    ap.add_argument("--bweights", default="", help="hot_pcs file: block hex, entries")
    ap.add_argument("--out", required=True)
    ap.add_argument("--json", default="")
    ap.add_argument("--flavour", default="harness", choices=("harness", "nx"))
    ap.add_argument("--macho", action="store_true", help="nx flavour: Mach-O assembler syntax (host tests)")
    ap.add_argument("--layout", default="", help="nx flavour: fn_tier_layout.h (default: the runtime's)")
    a = ap.parse_args(argv)
    set_flavour(a.flavour, a.macho, a.layout or None)
    text = load_text(a.text)
    flist = open(a.functions[1:]).read() if a.functions.startswith("@") else a.functions
    entries = [int(x, 16) for x in flist.replace("\n", ",").split(",") if x.strip()]
    # NXA_MUTATE=noovr (control): translate the raw words, as the 16c55fc4 emitter did
    set_branch_overrides({} if MUTATE == "noovr" else load_branch_overrides(a.branch_overrides))
    imports = {}
    if a.imports:
        for l in open(a.imports):
            p = l.split()
            if p:
                imports[int(p[0], 16)] = p[1] if len(p) > 1 else ""
    fweight = {}
    if a.fweights:
        for l in open(a.fweights):
            p = l.split()
            fweight[int(p[0], 16)] = float(p[1])
    bweight = {}
    if a.bweights:
        for l in open(a.bweights):
            p = l.split()
            bweight[int(p[0], 16)] = float(p[1])
    fns, ems, gmap, fmap, src = build(text, a.funcs, entries, imports, bweight)
    open(a.out, "w").write(src)
    rows, agg, nat, cats = report(fns, ems, fweight, bweight)
    for r in rows:
        print("fn %08X hw=%-5d a64/unit=%s native=%s ins=%d" % (r[0], r[1], "%.2f" % r[2] if r[2] else "-",
                                                                 "%.3f" % r[3] if r[3] is not None else "-", r[4]))
    print("weighted a64/unit %.2f native %.3f" % (agg, nat))
    print("by category: " + " ".join("%s=%.2f" % kv for kv in sorted(cats.items(), key=lambda kv: -kv[1])))
    print("gmap %s" % {("r%d" % r): ("x%d" % h) for r, h in sorted(gmap.items())})
    print("fmap %s" % {("f%d" % r): ("d%d" % h) for r, h in sorted(fmap.items())})
    if a.json:
        json.dump(dict(rows=rows, agg=agg, native=nat, cats=cats, gmap=gmap, fmap=fmap,
                       headers={("%08X" % fn.entry): sorted(fn.headers) for fn in fns},
                       ranges=[(fn.entry, fn.end) for fn in fns],
                       pcs=sorted(pc for fn in fns for pc in fn.ins)), open(a.json, "w"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
