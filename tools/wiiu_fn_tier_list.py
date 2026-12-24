#!/usr/bin/env python3
"""nxa64s1: pick the function-tier hot list (stage 1) and write it for wiiu_a64_emit.py --flavour nx and
nwiiu-recompile --fn-entries.

Rank: function weights (--weights: "FUNC_PC_HEX SAMPLES" lines, e.g. a HW level profile folded to functions), else
block entries x length from --blocks. The top --size functions are closed under direct call edges: a callee that
takes more than --share of all calls made by the list (block entry counts of blocks ending in `bl`, from --blocks)
joins, to a fixpoint (fablefn "closed under hot call edges"; nxfnP counted 426 functions for 192 + 1e-4).

Left out (and reported): functions that hold a profile hook address (--hooks: the [hle_hooks] table of the profile
TOML; every 8-hex-digit word in a row counts, so loop exits / tails are covered too), functions the emitter cannot
bound (no end in funcs.txt), and any PC in --exclude.

Writes --out (one PC per line, ascending): the emitter's --functions @file and the generator's --fn-entries file.
Usage: wiiu_fn_tier_list.py --text text.bin --funcs funcs.txt --blocks hot_pcs.txt [--weights fw.txt]
                            [--hooks profile.toml] [--size 192] [--share 1e-4] [--first 0213F544,...] --out list.txt
"""
import argparse
import bisect
import collections
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wiiu_a64_emit as E  # noqa: E402


def read_pairs(path):
    out = collections.Counter()
    for line in open(path):
        parts = line.split()
        if len(parts) >= 2 and not line.startswith("#"):
            try:
                out[int(parts[0], 16)] += int(float(parts[1]))
            except ValueError:
                continue
    return out


def hook_addresses(toml_path):
    """every 02xxxxxx-style 8-hex-digit word in the [hle_hooks] table rows (keys and values)."""
    out, inside = set(), False
    for line in open(toml_path):
        s = line.strip()
        if s.startswith("["):
            inside = s == "[hle_hooks]"
            continue
        if inside and s and not s.startswith("#"):
            for tok in re.findall(r"\b[0-9A-Fa-f]{8}\b", s):
                v = int(tok, 16)
                if 0x01000000 <= v < 0x10000000:
                    out.add(v)
    return out


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--text", required=True)
    ap.add_argument("--funcs", required=True)
    ap.add_argument("--blocks", required=True)
    ap.add_argument("--weights")
    ap.add_argument("--hooks")
    ap.add_argument("--exclude", default="")
    ap.add_argument("--first", default="", help="comma list always in the set (e.g. the counted 12)")
    ap.add_argument("--size", type=int, default=192)
    ap.add_argument("--share", type=float, default=1e-4)
    ap.add_argument("--out", required=True)
    a = ap.parse_args(argv)
    text = open(a.text, "rb").read()
    starts = sorted({int(l.split()[0], 16) for l in open(a.funcs) if l.strip()})
    end_of = dict(zip(starts, starts[1:]))

    def fn(pc):
        i = bisect.bisect_right(starts, pc) - 1
        return starts[i] if i >= 0 else None

    def word(pc):
        o = pc - E.T0
        return struct.unpack(">I", text[o:o + 4])[0] if 0 <= o <= len(text) - 4 else 0

    blocks = read_pairs(a.blocks)
    calls = collections.Counter()
    weight = collections.Counter()
    for b, n in blocks.items():
        f = fn(b)
        if f is None or f not in end_of:
            continue
        pc = b
        while pc < end_of[f]:      # walk to the block's end (first branch)
            w = word(pc)
            op = w >> 26
            if op in (16, 18, 19) and (op != 19 or ((w >> 1) & 0x3FF) in (16, 528)):
                break
            pc += 4
        weight[f] += n * ((pc - b) // 4 + 1)
        w = word(pc)
        if w >> 26 == 18 and w & 1:   # bl
            li = w & 0x3FFFFFC
            li -= (1 << 26) if li & (1 << 25) else 0
            tgt = (li if w & 2 else pc + li) & 0xFFFFFFFF
            calls[(f, tgt)] += n
    if a.weights:
        weight = read_pairs(a.weights)
    bad = set(int(x, 16) for x in a.exclude.split(",") if x.strip())
    hooks = hook_addresses(a.hooks) if a.hooks else set()
    hooked = {fn(h) for h in hooks if fn(h) is not None}
    reasons = collections.Counter()

    def ok(f):
        if f in hooked:
            reasons["hook"] += 1
            return False
        if f in bad:
            reasons["excluded"] += 1
            return False
        if f not in end_of:
            reasons["no end"] += 1
            return False
        return True

    ranked = [f for f, _ in sorted(weight.items(), key=lambda kv: (-kv[1], kv[0])) if f in end_of or f in hooked]
    sel = []
    for f in [int(x, 16) for x in a.first.split(",") if x.strip()] + ranked:
        if len(sel) >= a.size + len(a.first.split(",")) * bool(a.first):
            break
        if f not in sel and ok(f):
            sel.append(f)
    hot = set(sel)
    while True:
        total = sum(n for (c, _), n in calls.items() if c in hot) or 1
        into = collections.Counter()
        for (c, t), n in calls.items():
            if c in hot and t not in hot and fn(t) == t:
                into[t] += n
        add = [t for t, n in into.items() if n > a.share * total and ok(t)]
        if not add:
            break
        hot.update(add)
    tot = sum(weight.values()) or 1
    cover = sum(weight[f] for f in hot) / tot
    total = sum(n for (c, _), n in calls.items() if c in hot) or 1
    down = sum(n for (c, t), n in calls.items() if c in hot and t not in hot)
    up = sum(n for (c, t), n in calls.items() if c not in hot and t in hot)
    with open(a.out, "w") as out:
        out.write("".join("%08X\n" % f for f in sorted(hot)))
    print("fn-tier list: %d functions (top %d + closure at %g), weight cover %.1f %%, calls from the list %d "
          "(out of the list %.1f %%), calls into it from outside %d; left out: %s; hook functions %d" % (
              len(hot), len(sel), a.share, 100 * cover, total, 100.0 * down / total, up, dict(reasons), len(hooked)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
