#!/usr/bin/env python3
"""nxprobes: share of hot guest instructions that sit in functions with a closed CFG (size of a function-level tier).

usage: wiiu_closed_cfg.py game.rpx WEIGHTS.txt [--per-instruction] [--top 15]
WEIGHTS: "GUEST_PC_HEX WEIGHT [...]" lines. Default: the weight is already a share of time / instructions of the block
at PC (e.g. profiler samples). --per-instruction: the weight counts block entries (hot_pcs lists), so it is
multiplied by the block length (PC to the next branch).

A function is CLOSED when every way through it is visible statically: all direct branches stay inside it or go to
another function's start (tail call), nothing branches into its middle, it does not fall through its end, and every
non-linking bctr is a switch table (compare with an immediate + table load / table address arithmetic) or a tail call
through a function pointer. Calls (bl, bctrl, blrl) and blr do not open a function.
Function starts: bl targets, code pointers in data that look like a prologue or follow a terminator, `stwu` after
`blr`, and targets of outside `b` that follow a terminator.
"""
import argparse
import bisect
import collections
import struct
import sys
import zlib

BLR, BCTR = 0x4E800020, 0x4E800420


def s26(w):
    v = w & 0x03FFFFFC
    return v - 0x04000000 if v & 0x02000000 else v


def s16(w):
    v = w & 0xFFFC
    return v - 0x10000 if v & 0x8000 else v


def xo(w):
    return (w >> 1) & 0x3FF


def direct_target(w, pc):
    """(target, links) of b / bc, else None."""
    op = w >> 26
    if op == 18:
        return (s26(w) if w & 2 else pc + s26(w)) & 0xFFFFFFFF, bool(w & 1)
    if op == 16:
        return (s16(w) if w & 2 else pc + s16(w)) & 0xFFFFFFFF, bool(w & 1)
    return None


def is_branch(w):
    return w >> 26 in (16, 17, 18) or (w >> 26 == 19 and xo(w) in (16, 528))


def is_terminator(w):
    """No fall-through: b, blr, bctr, rfi."""
    if w >> 26 == 18:
        return not w & 1
    return w in (BLR, BCTR, 0x4C000064)


def function_starts(base, words, pointers=()):
    end = base + 4 * len(words)

    def inside(a):
        return base <= a < end and not a & 3

    def word(a):
        return words[(a - base) // 4]

    def after_terminator(a):
        a -= 4
        while a >= base and word(a) == 0:  # padding
            a -= 4
        return a < base or is_terminator(word(a))

    starts = {base}
    plain = []  # (source, target) of unlinked b
    for i, w in enumerate(words):
        t = direct_target(w, base + 4 * i)
        if t is None or not inside(t[0]):
            continue
        if t[1] and t[0] != base + 4 * i + 4:
            starts.add(t[0])
        elif not t[1] and w >> 26 == 18:
            plain.append((base + 4 * i, t[0]))
    for p in pointers:
        if inside(p) and (word(p) >> 16 == 0x9421 or after_terminator(p)):
            starts.add(p)
    for i in range(1, len(words)):
        if words[i] >> 16 == 0x9421 and words[i - 1] == BLR:
            starts.add(base + 4 * i)
    ordered = sorted(starts)
    for src, dst in plain:
        a = bisect.bisect_right(ordered, src)
        b = bisect.bisect_right(ordered, dst)
        if a != b and dst not in starts and after_terminator(dst):
            starts.add(dst)
    return sorted(starts)


def classify_bctr(words, i, first):
    """'switch' | 'pointer' | 'unknown' for the bctr at index i; `first` = index of the function start."""
    lo = max(first, i - 24)
    src, at = None, None
    for j in range(i - 1, lo - 1, -1):
        w = words[j]
        if w >> 26 == 31 and xo(w) == 467 and ((w >> 11) & 0x3FF) == 0x120:  # mtctr rS
            src, at = (w >> 21) & 31, j
            break
    if src is None:
        return "unknown"
    compared = any(words[j] >> 26 in (10, 11) for j in range(max(first, at - 20), at))
    for j in range(at - 1, lo - 1, -1):
        w = words[j]
        op, rd, ra = w >> 26, (w >> 21) & 31, (w >> 16) & 31
        if op == 31:
            x = xo(w)
            if x in (23, 87, 279, 343) and rd == src:  # lwzx lbzx lhzx lhax
                return "switch" if compared else "pointer"
            if x == 266 and rd == src:  # add: table address arithmetic
                return "switch" if compared else "unknown"
            if x == 444 and ra == src:  # or / mr
                src = rd
        elif op == 32 and rd == src:  # lwz: a function pointer
            return "pointer"
        elif op in (14, 15) and rd == src:  # addi / addis: built address
            return "switch" if compared else "unknown"
    return "pointer"  # came in a register: function pointer argument


def analyse(base, words, pointers=()):
    """-> (starts, {start: set of reasons it is open}); closed = not in the dict."""
    starts = function_starts(base, words, pointers)
    end = base + 4 * len(words)
    bounds = starts + [end]
    open_ = collections.defaultdict(set)

    def fn(a):
        return starts[bisect.bisect_right(starts, a) - 1]

    for n, s in enumerate(starts):
        first, last = (s - base) // 4, (bounds[n + 1] - base) // 4
        while last > first and words[last - 1] == 0:
            last -= 1
        for i in range(first, last):
            w, pc = words[i], base + 4 * i
            t = direct_target(w, pc)
            if t is not None and not t[1] and base <= t[0] < end:
                target_fn = fn(t[0])
                if target_fn != s and t[0] != target_fn:
                    open_[s].add("jumps into another function")
                    open_[target_fn].add("entered in the middle")
            elif w == BCTR and classify_bctr(words, i, first) == "unknown":
                open_[s].add("computed jump")
        if last > first and not is_terminator(words[last - 1]):
            open_[s].add("falls through")
            if n + 1 < len(starts):
                open_[starts[n + 1]].add("entered by fall-through")
    return starts, dict(open_)


def block_length(base, words, pc):
    i = (pc - base) // 4
    j = i
    while j < len(words) - 1 and not is_branch(words[j]):
        j += 1
    return j - i + 1


def shares(base, words, starts, open_, weights, per_instruction=False):
    """weights: {pc: weight}. -> (total, closed, {reason: weight}, {start: weight})."""
    total = closed = 0.0
    reasons, per_fn = collections.Counter(), collections.Counter()
    for pc, weight in weights.items():
        if not base <= pc < base + 4 * len(words):
            continue
        if per_instruction:
            weight *= block_length(base, words, pc)
        s = starts[bisect.bisect_right(starts, pc) - 1]
        total += weight
        per_fn[s] += weight
        if s not in open_:
            closed += weight
        else:
            for r in open_[s]:
                reasons[r] += weight
    return total, closed, dict(reasons), dict(per_fn)


def load_rpx(path):
    """-> (text base, instruction words, code pointers found in data relocations)."""
    with open(path, "rb") as f:
        d = f.read()
    if d[:4] != b"\x7fELF":
        raise ValueError("%s: not an RPX" % path)
    shoff, = struct.unpack(">I", d[0x20:0x24])
    shentsize, shnum, _ = struct.unpack(">HHH", d[0x2E:0x34])
    secs = []
    for i in range(shnum):
        _, typ, flags, addr, off, size, link, info, _, _ = struct.unpack(">10I", d[shoff + i * shentsize:][:40])
        raw = d[off:off + size] if typ != 8 else b""
        if flags & 0x08000000 and raw:
            raw = zlib.decompress(raw[4:])
        secs.append(dict(typ=typ, flags=flags, addr=addr, raw=raw, link=link, info=info))
    text = max((s for s in secs if s["flags"] & 4 and 0x02000000 <= s["addr"] < 0x10000000), key=lambda s: len(s["raw"]))
    base, n = text["addr"], len(text["raw"]) // 4
    words = list(struct.unpack(">%dI" % n, text["raw"][:4 * n]))
    pointers = set()
    for s in secs:
        if s["typ"] != 4 or secs[s["info"]] is text:
            continue
        symbols = secs[s["link"]]["raw"]
        for j in range(0, len(s["raw"]) - 11, 12):
            _, info, add = struct.unpack(">IIi", s["raw"][j:j + 12])
            if info & 0xFF == 1:  # ADDR32
                value, = struct.unpack(">I", symbols[(info >> 8) * 16 + 4:][:4])
                t = value + add
                if base <= t < base + 4 * n and not t & 3:
                    pointers.add(t)
    return base, words, pointers


def read_weights(path):
    out = collections.Counter()
    with open(path) as f:
        for line in f:
            p = line.split()
            if len(p) >= 2 and not p[0].startswith("#"):
                out[int(p[0], 16)] += float(p[1])
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("rpx")
    ap.add_argument("weights")
    ap.add_argument("--per-instruction", action="store_true")
    ap.add_argument("--top", type=int, default=15)
    a = ap.parse_args(argv)
    base, words, pointers = load_rpx(a.rpx)
    starts, open_ = analyse(base, words, pointers)
    total, closed, reasons, per_fn = shares(base, words, starts, open_, read_weights(a.weights), a.per_instruction)
    if not total:
        sys.exit("no weight falls inside the text section")
    print("functions %d, closed %d (%.1f %%)" % (len(starts), len(starts) - len(open_),
                                                  100.0 * (len(starts) - len(open_)) / len(starts)))
    print("hot weight in closed functions: %.1f %%" % (100.0 * closed / total))
    for r, w in sorted(reasons.items(), key=lambda x: -x[1]):
        print("  open, %-28s %.1f %%" % (r, 100.0 * w / total))
    ranked = sorted(per_fn.items(), key=lambda x: -x[1])
    acc, marks = 0.0, [0.5, 0.8, 0.9]
    for k, (s, w) in enumerate(ranked, 1):
        acc += w
        while marks and acc >= marks[0] * total:
            print("hottest %d functions = %d %%" % (k, round(100 * marks.pop(0))))
    for s, w in ranked[:a.top]:
        print("  %08X %5.1f %% %s" % (s, 100.0 * w / total, ",".join(sorted(open_.get(s, ()))) or "closed"))


if __name__ == "__main__":
    main()
