#!/usr/bin/env python3
"""nxa64s1: synthetic guest text for fn_tier_test (no game content).

Writes into --out: text.bin (guest image from T0 = 0x02000020), funcs.txt (function starts), list.txt (the tier
set, comma separated), imports.txt ("pc name"), fixture.h (entries for the C++ test).

The set = the P2b zoo (random native forms incl. helper forms, diamonds and counted loops) + call shapes: a leaf,
a non-leaf calling the leaf twice and an import, an indirect call (bctrl) into the set, an indirect call to a
function outside the set, a recursion, a direct call out of the set (leave), a callee that returns to another
address (return check -> discard), an import that reschedules, a tail branch into another set function.

nxa64imp: imports live at run-time addresses (0xC0xxxxxx, like a real title's import symbols). A call to one is
encoded, as in a real RPX, with a link-time stub address that is not mapped; the run-time target comes from a branch
override row (overrides.txt, "source target"; the test puts them into image.branch_overrides, the emitter reads
them with --branch-overrides). More shapes: a lock import that reschedules with pc left on the import and returns
on the retry (OSLockMutex under contention), an indirect call (bctrl) to an import, a direct call to an outside
function carrying an installed patch (HLE hook), and a tier function calling the lock import between two set calls.
"""
import argparse
import os
import random
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wiiu_a64_harness as H  # noqa: E402

T0 = 0x02000020
BASE = 0x02000100


def d(op, t, a, imm):
    return H._d(op, t, a, imm)


def x(xo, s, a, b, rc=0, op=31):
    return H._x(xo, s, a, b, rc, op)


def b_(frm, to, lk=0):
    return (18 << 26) | ((to - frm) & 0x3FFFFFC) | lk


def bc(frm, to, bo, bi, lk=0):
    return (16 << 26) | (bo << 21) | (bi << 16) | ((to - frm) & 0xFFFC) | lk


BLR, BCTRL, MFLR0, MTLR0, MTCTR12 = 0x4E800020, 0x4E800421, 0x7C0802A6, 0x7C0803A6, 0x7D8903A6
BEQLR = (19 << 26) | (12 << 21) | (2 << 16) | (16 << 1)
PROLOGUE = [MFLR0, d(36, 0, 1, 4), d(37, 1, 1, -16)]
EPILOGUE = [d(14, 1, 1, 16), d(32, 0, 1, 4), MTLR0, BLR]


def build(seed, zoo_n):
    rng = random.Random(seed)
    words = []
    entries, outside, imports, overrides = [], [], {}, {}
    pc = BASE

    def place(ws, tier=True):
        nonlocal pc
        at = pc
        words.extend(ws + [0, 0, 0, 0])
        pc += 4 * (len(ws) + 4)
        (entries if tier else outside).append(at)
        return at

    def at_next():
        return pc

    for k in range(zoo_n):
        kind = k % H.ZOO_CLASSES if k < H.ZOO_CLASSES * 2 else None
        ws = H.zoo_function(rng, kind=kind)
        # Executor::step refuses fnmadd(s) (op 59/63 xo 31; the generator emits them): keep them out of the
        # reference runs (fnmsub(s) instead)
        ws = [(w & ~(31 << 1)) | (30 << 1) if w >> 26 in (59, 63) and (w >> 1) & 31 == 31 else w for w in ws]
        place(ws)
    # run-time import addresses (outside the text image, never mapped) and their link-time stubs (mapped nowhere
    # either: the raw word is wrong at run time, exactly as for a real RPX import call)
    imp_add, imp_yield, imp_lock, imp_heap = 0xC0000100, 0xC0000110, 0xC0000120, 0xC0000130
    stub = {imp_add: 0x02F00000, imp_yield: 0x02F00010, imp_lock: 0x02F00020, imp_heap: 0x02F00030}
    imports[imp_add] = "fnt_add100"
    imports[imp_yield] = "fnt_yield"
    imports[imp_lock] = "fnt_lock"
    imports[imp_heap] = "fnt_heaphook"

    def call_import(frm, imp):
        overrides[frm] = imp
        return b_(frm, stub[imp], 1)

    leaf = place([d(14, 3, 3, 1), BLR])
    out_fn = place([d(14, 4, 4, 7), BLR], tier=False)
    # non-leaf: two leaf calls + an import
    p = at_next()
    ws = PROLOGUE[:]
    ws.append(b_(p + 4 * len(ws), leaf, 1))
    ws.append(b_(p + 4 * len(ws), leaf, 1))
    ws.append(call_import(p + 4 * len(ws), imp_add))
    ws += EPILOGUE
    nonleaf = place(ws)
    # indirect call into the set (bctrl -> leaf), and to the outside function
    for target in (leaf, out_fn):
        p = at_next()
        ws = PROLOGUE + [d(15, 12, 0, target >> 16), d(24, 12, 12, target & 0xFFFF), MTCTR12, BCTRL,
                         d(14, 5, 5, 3)] + EPILOGUE
        place(ws)
    # recursion: r3 = depth
    p = at_next()
    recursion = p
    ws = [d(11, 0, 3, 0), BEQLR] + PROLOGUE + [d(14, 3, 3, -1)]
    ws.append(b_(p + 4 * len(ws), p, 1))
    ws += [d(14, 6, 6, 1)] + EPILOGUE
    place(ws)
    # direct call out of the set (leave), then more work
    p = at_next()
    ws = PROLOGUE[:]
    ws.append(b_(p + 4 * len(ws), out_fn, 1))
    ws += [d(14, 4, 4, 1)] + EPILOGUE
    place(ws)
    # callee returning elsewhere: callee sets LR = caller's label X (skips one instruction)
    p_caller = at_next()
    # caller: PROLOGUE, bl CALLEE, addi r7,r7,1 (skipped), X: addi r8,r8,1, EPILOGUE
    callee_at = p_caller + 4 * (3 + 1 + 1 + 1 + 4) + 16
    x_label = p_caller + 4 * (3 + 2)
    ws = PROLOGUE[:]
    ws.append(b_(p_caller + 4 * len(ws), callee_at, 1))
    ws += [d(14, 7, 7, 1), d(14, 8, 8, 1)] + EPILOGUE
    place(ws)
    assert at_next() == callee_at, (hex(at_next()), hex(callee_at))
    place([d(15, 12, 0, x_label >> 16), d(24, 12, 12, x_label & 0xFFFF), x(467, 12, 8, 0), BLR])
    # an import that reschedules in the middle
    p = at_next()
    ws = PROLOGUE[:]
    ws.append(call_import(p + 4 * len(ws), imp_yield))
    ws += [d(14, 9, 9, 1)] + EPILOGUE
    place(ws)
    # OSLockMutex-style: leaf call, lock (reschedules with pc on the import, returns on the retry), leaf call,
    # r28 live across the import (a nonvolatile guest register the ABI bridge keeps in a host register)
    p = at_next()
    ws = PROLOGUE + [d(14, 28, 3, 5)]
    ws.append(b_(p + 4 * len(ws), leaf, 1))
    ws.append(call_import(p + 4 * len(ws), imp_lock))
    ws.append(b_(p + 4 * len(ws), leaf, 1))
    ws += [x(266, 3, 3, 28)] + EPILOGUE   # add r3, r3, r28
    place(ws)
    # revD: an import whose handler reads nonvolatile guest registers (a whole-context snapshot, as
    # Machine::call_module_entry takes for __ghs_mtx_init / MEMAllocFromDefaultHeap hooks, MP tasks, OSDynLoad):
    # r28..r31 live across it, so the ABI bridge must leave them exact in the context, not only in host registers
    p = at_next()
    ws = PROLOGUE + [d(14, 28, 3, 5), d(14, 29, 4, 7), d(14, 31, 5, 9)]
    ws.append(call_import(p + 4 * len(ws), imp_heap))
    ws += [x(266, 3, 3, 28)] + EPILOGUE   # add r3, r3, r28
    place(ws)
    # indirect call (bctrl) to an import
    p = at_next()
    ws = PROLOGUE + [d(15, 12, 0, imp_add >> 16), d(24, 12, 12, imp_add & 0xFFFF), MTCTR12, BCTRL,
                     d(14, 5, 5, 1)] + EPILOGUE
    place(ws)
    # direct call to an outside function holding an installed patch at its entry (an HLE hook): the tier leaves,
    # the executor runs the patch
    hooked = place([d(14, 4, 4, 9), BLR], tier=False)
    p = at_next()
    ws = PROLOGUE[:]
    ws.append(b_(p + 4 * len(ws), hooked, 1))
    ws += [d(14, 4, 4, 1)] + EPILOGUE
    place(ws)
    # tail branch into another set function
    p = at_next()
    place([d(14, 10, 10, 2), b_(p + 4, leaf)])
    sentinel = at_next()
    words.append(0x48000000)   # b .
    pc += 4
    img = bytearray(BASE - T0) + b"".join(struct.pack(">I", w) for w in words)
    end = BASE + 4 * len(words)
    return bytes(img), entries, outside, imports, sentinel, end, overrides, hooked, recursion


def write_overrides(path, overrides):
    open(path, "w").write("".join("%08X %08X\n" % kv for kv in sorted(overrides.items())))


def write_header(path, synthetic, sentinel, entries, imports, overrides=None, hooks=(), recursion=0):
    """imports: {pc: kind} (0 = generic, 1 = r3 += 100, 2 = reschedule, 3 = lock: reschedule on the import, return on the retry,
    4 = reads nonvolatile r28..r31 from the context)."""
    with open(path, "w") as h:
        h.write("// generated by tools/wiiu_fn_tier_fixture.py (%s)\n#pragma once\n#include <cstdint>\n" %
                ("synthetic, no game content" if synthetic else "from a local game text: keep local"))
        h.write("struct FixtureImport {\n    uint32_t pc;\n    uint32_t kind;\n};\n")
        h.write("constexpr bool kFixtureSynthetic = %s;\n" % ("true" if synthetic else "false"))
        h.write("constexpr uint32_t kFixtureT0 = 0x%08Xu;\nconstexpr uint32_t kFixtureSentinel = 0x%08Xu;\n"
                % (T0, sentinel))
        h.write("constexpr FixtureImport kFixtureImports[] = {%s};\n" %
                ",".join("{0x%08Xu, %du}" % kv for kv in sorted(imports.items())))
        h.write("constexpr uint32_t kFixtureEntries[] = {%s};\n" % ",".join("0x%08Xu" % e for e in entries))
        h.write("struct FixtureOverride {\n    uint32_t source;\n    uint32_t target;\n};\n")
        h.write("constexpr FixtureOverride kFixtureOverrides[] = {%s};\n" %
                (",".join("{0x%08Xu, 0x%08Xu}" % kv for kv in sorted((overrides or {}).items())) or "{0u, 0u}"))
        h.write("constexpr uint32_t kFixtureHooks[] = {%s};\n" % (",".join("0x%08Xu" % e for e in hooks) or "0u"))
        h.write("constexpr uint32_t kFixtureRecursion = 0x%08Xu;\n" % recursion)


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", required=True)
    ap.add_argument("--seed", type=int, default=11)
    ap.add_argument("--zoo", type=int, default=200)
    ap.add_argument("--real-text", help="real mode: a guest text image from T0 (local game data)")
    ap.add_argument("--real-funcs")
    ap.add_argument("--real-list", help="the tier list (one PC per line or comma separated)")
    ap.add_argument("--real-imports", help='"PC name" lines (run-time import addresses)')
    ap.add_argument("--real-overrides", default="", help='"source target" lines (tools/wiiu_rpx_branch_overrides.py)')
    a = ap.parse_args(argv)
    os.makedirs(a.out, exist_ok=True)
    if a.real_text:
        # the real set against the interpreter: same test, a game text (+ a `b .` sentinel after its end),
        # every import a generic handler; out-of-set calls run in the interpreter (both runs)
        img = bytearray(open(a.real_text, "rb").read())
        img += bytes((-len(img)) % 4)
        sentinel = T0 + len(img)
        img += struct.pack(">I", 0x48000000)
        entries = sorted(int(x, 16) for x in open(a.real_list).read().replace(",", "\n").split() if x.strip())
        # blocking imports (lock / wait / yield / sleep) take the lock handler: reschedule with pc on the import,
        # return on the retry after a savestate round trip; every other import is the generic handler
        blocking = re.compile(r"Lock|Wait|Yield|Sleep|Join")
        imports = {}
        for l in open(a.real_imports):
            q = l.split()
            if q:
                imports[int(q[0], 16)] = 3 if len(q) > 1 and blocking.search(q[1]) else 0
        open(os.path.join(a.out, "text.bin"), "wb").write(img)
        open(os.path.join(a.out, "funcs.txt"), "w").write(open(a.real_funcs).read() + "%08X 1 0\n" % sentinel)
        open(os.path.join(a.out, "list.txt"), "w").write(",".join("%08X" % e for e in entries))
        open(os.path.join(a.out, "imports.txt"), "w").write(open(a.real_imports).read())
        overrides = {}
        if a.real_overrides:
            for l in open(a.real_overrides):
                q = l.split()
                if len(q) >= 2:
                    overrides[int(q[0], 16)] = int(q[1], 16)
        write_overrides(os.path.join(a.out, "overrides.txt"), overrides)
        write_header(os.path.join(a.out, "fixture.h"), False, sentinel, entries, imports, overrides)
        return 0
    img, entries, outside, imports, sentinel, end, overrides, hooked, recursion = build(a.seed, a.zoo)
    open(os.path.join(a.out, "text.bin"), "wb").write(img)
    starts = sorted(entries + outside + [sentinel])
    open(os.path.join(a.out, "funcs.txt"), "w").write("".join("%08X 1 0\n" % s for s in starts) +
                                                       "%08X 1 0\n" % end)
    open(os.path.join(a.out, "list.txt"), "w").write(",".join("%08X" % e for e in entries))
    open(os.path.join(a.out, "imports.txt"), "w").write("".join("%08X %s\n" % kv for kv in sorted(imports.items())))
    write_overrides(os.path.join(a.out, "overrides.txt"), overrides)
    kinds = {pc: {"fnt_add100": 1, "fnt_yield": 2, "fnt_lock": 3, "fnt_heaphook": 4}[name] for pc, name in imports.items()}
    write_header(os.path.join(a.out, "fixture.h"), True, sentinel, entries, kinds, overrides, [hooked], recursion)
    return 0


if __name__ == "__main__":
    sys.exit(main())
