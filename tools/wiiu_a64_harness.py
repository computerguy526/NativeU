#!/usr/bin/env python3
"""P2b harness bundle: emitted .S + reference interpreter host (wiiu_a64_host.c) + build/run script.

prepare (any host):  wiiu_a64_harness.py prepare --json fn.json --asm fn.S --text text.bin --out DIR
run (AArch64 macOS with devkitA64):  DIR/run.sh SEEDS      (DEVKITPRO must point at the devkitpro root)
The bundle holds translated game code and the game's text: keep it local / on the build box, delete after.
"""
import argparse
import json
import os
import shutil
import sys

LD = "SECTIONS { . = 0; .text : { *(.text*) } .rodata : { *(.rodata*) } .data : { *(.data*) *(.bss*) } }\n"

RUN = r"""#!/bin/sh
# build the flat blob from the .S, the host, and run the differential test
set -e
cd "$(dirname "$0")"
DK=${DEVKITPRO:?}/devkitA64/bin/aarch64-none-elf-
${DK}as -mcpu=cortex-a57 fn.S -o fn.o
${DK}ld -T flat.ld fn.o -o fn.elf
${DK}objcopy -O binary fn.elf blob.bin
${DK}nm fn.elf | grep -E ' (fn_|nxa_enter)' > syms.txt
clang -O1 -ffp-contract=off -fno-fast-math -Wall -Wno-unused-function wiiu_a64_host.c -o host
./host blob.bin text.bin syms.txt "${1:-200}" ${2:-}
"""


def tables_h(meta):
    pcs, entries = meta["pcs"], sorted(e for e, _ in meta["ranges"])   # the host binary-searches these
    headers = sorted({h for v in meta["headers"].values() for h in v})

    def arr(name, vals):
        body = ",".join("0x%08Xu" % v for v in vals)
        return "static const uint32_t %s[] = {%s};\n#define N_%s %d\n" % (name, body, name, len(vals))

    return arr("PCS", pcs) + arr("ENTRIES", entries) + arr("HEADERS", headers)


# ------------------------------------------------------------------------------------------------ synthetic zoo
def _d(op, d, a, imm):
    return (op << 26) | (d << 21) | (a << 16) | (imm & 0xFFFF)


def _x(xo, s, a, b, rc=0, op=31):
    return (op << 26) | (s << 21) | (a << 16) | (b << 11) | (xo << 1) | rc


def _m(op, s, a, sh, mb, me, rc=0):
    return (op << 26) | (s << 21) | (a << 16) | (sh << 11) | (mb << 6) | (me << 1) | rc


def _af(op, d, a, b, c, xo):
    return (op << 26) | (d << 21) | (a << 16) | (b << 11) | (c << 6) | (xo << 1)


def zoo_function(rng, n=48, kind=None):
    """random straight-line native forms with forward compare / branch diamonds and one counted loop; blr."""
    out = []
    G = lambda: rng.choice([0, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 14, 20, 24, 25, 28, 29, 30, 31])
    GN = lambda: rng.choice([3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 14, 20, 24, 28, 29, 30, 31])   # never r0 (rA = 0 forms)
    FR = lambda: rng.choice([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 12, 13, 14, 20, 24, 27, 28, 29, 30, 31])
    imm = lambda: rng.choice([0, 1, 4, 8, 16, 0x7FFF, -1, -4, -0x8000, rng.randrange(-0x8000, 0x8000)])
    disp = lambda: rng.choice([0, 4, 8, 12, -4, -8, 0x100, rng.randrange(-0x200, 0x200) & ~3])
    def one():
        k = rng.randrange(42) if kind is None else kind
        d, a, b = G(), GN(), G()
        if k == 0: return [_d(14, d, rng.choice([0, a]), imm())]
        if k == 1: return [_d(15, d, rng.choice([0, a]), imm())]
        if k == 2: return [_x(rng.choice([266, 40, 235, 75, 11, 491, 459]), d, a, b, rng.randrange(2))]
        if k == 3: return [_x(104, d, a, 0, rng.randrange(2))]
        if k == 4: return [_d(7, d, a, imm())]
        if k == 5: return [_d(rng.choice([12, 13]), d, a, imm())]
        if k == 6: return [_d(8, d, a, imm())]
        if k == 7: return [_x(rng.choice([138, 136, 10, 8]), d, a, b, rng.randrange(2))]
        if k == 8: return [_x(202, d, a, 0, rng.randrange(2))]
        if k == 9: return [_x(824, a, d, rng.randrange(32), rng.randrange(2))]
        if k == 10: return [_x(rng.choice([28, 60, 444, 412, 316, 124, 476, 284, 24, 536]), d, a, b, rng.randrange(2))]
        if k == 11: return [_d(rng.choice([24, 25, 26, 27, 28, 29]), d, a, rng.randrange(0x10000))]
        if k == 12:
            mb, me = rng.randrange(32), rng.randrange(32)
            return [_m(21, d, a, rng.randrange(32), mb, me, rng.randrange(2))]
        if k == 13:
            mb = rng.randrange(32); me = rng.randrange(mb, 32)
            return [_m(20, d, a, rng.randrange(32), mb, me, rng.randrange(2))]
        if k == 14:
            return [_m(23, d, a, b, rng.randrange(32), rng.randrange(32), rng.randrange(2))]
        if k == 15: return [_x(rng.choice([922, 954, 26]), d, a, 0, rng.randrange(2))]
        if k in (16, 17):   # loads / stores, D form
            op = rng.choice([32, 34, 40, 42, 36, 38, 44, 33, 35, 41, 43, 37, 39, 45])
            upd = op in (33, 35, 41, 43, 37, 39, 45)
            base = GN()
            t = G()
            if upd and op in (33, 35, 41, 43) and t == base:
                t = 0 if base else 3
            return [_d(op, t, base if upd else rng.choice([base, base, 0]), disp())]
        if k == 18:   # indexed
            xo = rng.choice([23, 87, 279, 343, 534, 151, 215, 407, 662, 55, 119, 311, 375, 183, 247, 439])
            base, t = GN(), G()
            upd = xo in (55, 119, 311, 375, 183, 247, 439)
            if upd and xo in (55, 119, 311, 375) and t == base:
                t = 0
            return [_x(xo, t, base, rng.choice([0, 3, 4, 5]) if False else G())]
        if k == 19:
            t = rng.randrange(20, 32)
            return [_d(rng.choice([46, 47]), t, rng.choice([3, 4, 5, 6, 7, 8, 9, 10, 11, 12]), disp())]
        if k == 20: return [_d(rng.choice([48, 50, 52, 54, 49, 51, 53, 55]), FR(), GN(), disp())]
        if k == 21: return [_x(rng.choice([535, 599, 663, 727, 567, 631, 695, 759]), FR(), GN(), G())]
        if k == 22: return [_af(59, FR(), FR(), FR(), FR(), rng.choice([18, 20, 21, 25, 28, 29, 30, 31]))]
        if k == 23: return [_af(63, FR(), FR(), FR(), FR(), rng.choice([18, 20, 21, 25, 28, 29, 30, 31]))]
        if k == 24: return [_x(rng.choice([72, 40, 264, 136, 12]), FR(), 0, FR(), 0, op=63)]
        if k == 25: return [_af(4, FR(), FR(), FR(), FR(), rng.choice([10, 11, 12, 13, 14, 15, 18, 20, 21, 23, 25, 28, 29, 30, 31]))]
        if k == 26: return [_x(rng.choice([40, 72, 136, 264, 528, 560, 592, 624]), FR(), FR(), FR(), 0, op=4)]
        if k == 27:
            op = rng.choice([56, 57, 60, 61])
            return [(op << 26) | (FR() << 21) | (GN() << 16) | (rng.randrange(2) << 15) | (rng.choice([0, 0, 0, 1, 2, 4, 7]) << 12) | (disp() & 0xFFF)]
        if k == 28: return [_x(467, G(), 8 & 31, 0)]          # mtlr
        if k == 29: return [_x(339, G(), 8 & 31, 0)]          # mflr
        if k == 30: return [_x(467, G(), 9, 0), _x(339, G(), 9, 0)]   # mtctr ; mfctr
        if k == 31: return [_x(rng.choice([0, 32]), rng.randrange(8) << 2, a, b)]   # cmp / cmpl
        if k == 32: return [_d(rng.choice([10, 11]), rng.randrange(8) << 2, a, imm())]
        if k == 33: return [_x(rng.choice([0, 32]), rng.randrange(8) << 2, FR(), FR(), 0, op=63)]   # fcmpu / fcmpo
        if k == 34: return [_x(rng.choice([0, 32]), rng.randrange(8) << 2, FR(), FR(), 0, op=4)]    # ps_cmpu0 / o0
        if k == 35: return [_x(rng.choice([193, 449, 257, 289]), rng.randrange(32), rng.randrange(32), rng.randrange(32), 0, op=19)]
        if k == 36: return [_x(19, G(), 0, 0), _x(144, G(), 0, 0) | (rng.randrange(256) << 12)]   # mfcr / mtcrf
        if k == 37: return [_af(63, FR(), FR(), FR(), FR(), 23) | rng.randrange(2)]                  # fsel(.)
        if k == 38: return [_x(rng.choice([14, 15]), FR(), 0, FR(), rng.randrange(2), op=63)]      # fctiw(.) / fctiwz(.)
        if k == 39: return [_x(26, FR(), 0, FR(), rng.randrange(2), op=63)]                        # frsqrte(.)
        if k == 40: return [_x(983, FR(), rng.choice([0, GN()]), G())]                             # stfiwx
        return [_x(444, d, a, a)]   # mr
    while len(out) < n:
        if kind is not None:
            out += one()
        elif rng.random() < 0.18:
            # forward diamond: cmp ; bc over 1-3 instructions
            body = []
            for _ in range(rng.randrange(1, 4)):
                body += one()
            cmpi = _d(rng.choice([10, 11]), rng.randrange(8) << 2, GN(), imm())
            bi = rng.randrange(32)
            bo = rng.choice([12, 4, 12, 4, 16, 18])
            out += [cmpi, (16 << 26) | (bo << 21) | (bi << 16) | ((4 * (len(body) + 1)) & 0xFFFC)] + body
        elif rng.random() < 0.05:
            # counted loop: li r12,n ; mtctr r12 ; body ; bdnz body
            body = []
            for _ in range(rng.randrange(1, 4)):
                body += one()
            out += [_d(14, 12, 0, rng.randrange(1, 6)), _x(467, 12, 9, 0)] + body
            out.append((16 << 26) | (16 << 21) | ((-4 * len(body)) & 0xFFFC))
        else:
            out += one()
    out.append(0x4E800020)   # blr
    return out


ZOO_CLASSES = 42


def zoo(a):
    import random
    import struct
    rng = random.Random(a.seed)
    base, t0 = 0x02000100, 0x02000020
    words, entries = [], []
    pc = base
    for _ in range(a.n):
        k = a.kind if a.kind is None or a.kind >= 0 else (len(entries) % ZOO_CLASSES if len(entries) < ZOO_CLASSES * 4 else None)
        fn = zoo_function(rng, kind=k)
        entries.append(pc)
        words += fn
        words += [0] * 4
        pc += 4 * (len(fn) + 4)
    img = bytearray(base - t0) + b"".join(struct.pack(">I", w) for w in words)
    os.makedirs(a.out, exist_ok=True)
    open(os.path.join(a.out, "zoo_text.bin"), "wb").write(bytes(img))
    open(os.path.join(a.out, "zoo_funcs.txt"), "w").write("".join("%08X 1 0\n" % e for e in entries) + "%08X 1 0\n" % pc)
    open(os.path.join(a.out, "zoo_list.txt"), "w").write(",".join("%08X" % e for e in entries))


def prepare(a):
    os.makedirs(a.out, exist_ok=True)
    meta = json.load(open(a.json))
    open(os.path.join(a.out, "tables.h"), "w").write(tables_h(meta))
    shutil.copy(a.asm, os.path.join(a.out, "fn.S"))
    shutil.copy(os.path.join(os.path.dirname(os.path.abspath(__file__)), "wiiu_a64_host.c"), a.out)
    shutil.copy(a.text, os.path.join(a.out, "text.bin"))
    open(os.path.join(a.out, "flat.ld"), "w").write(LD)
    p = os.path.join(a.out, "run.sh")
    open(p, "w").write(RUN)
    os.chmod(p, 0o755)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("prepare")
    p.add_argument("--json", required=True)
    p.add_argument("--asm", required=True)
    p.add_argument("--text", required=True)
    p.add_argument("--out", required=True)
    z = sub.add_parser("zoo")
    z.add_argument("--out", required=True)
    z.add_argument("--n", type=int, default=64)
    z.add_argument("--seed", type=int, default=1)
    z.add_argument("--kind", type=int, default=None, help="only this instruction class; -1 = 4 functions per class, then mixed")
    a = ap.parse_args(argv)
    if a.cmd == "prepare":
        prepare(a)
    elif a.cmd == "zoo":
        zoo(a)
    return 0


if __name__ == "__main__":
    sys.exit(main())
