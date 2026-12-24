#!/usr/bin/env python3
"""fablefn stage P: hot-list size, call edges and bridge rate of a function-level tier.

usage: wiiu_fn_closure.py game.rpx BLOCK_COUNTS.txt [--sizes 192,387] [--edge-share 0.0]
BLOCK_COUNTS: "GUEST_PC_HEX ENTRIES [...]" (hot_pcs list). Weight of a function = sum of entries x block length.

The hot list is the N heaviest CLOSED functions (wiiu_closed_cfg). Dynamic events are estimated from the entry count
of the block that ends in the branch (bc with link / conditional returns: counted as taken, an upper bound):
  tier call      bl from a hot function to a hot function
  bridge-down    bl from a hot function to a function outside the list
  import         bl to a target outside the text section (stubs live there on RPX: counted when the target is an stub)
  indirect       bctrl / blrl in a hot function (target unknown statically)
  bridge-up      bl from outside the list into it
--edge-share X grows the list with every closed callee that receives more than X of all hot-caller calls ("closed
under hot call edges").
"""
import argparse
import bisect
import collections

import wiiu_closed_cfg as cfg


def block_info(base, words, weights):
    """{block pc: (entries, length, last word, pc of last)}."""
    out = {}
    for pc, n in weights.items():
        if not base <= pc < base + 4 * len(words) or n <= 0:
            continue
        length = cfg.block_length(base, words, pc)
        last = pc + 4 * (length - 1)
        out[pc] = (n, length, words[(last - base) // 4], last)
    return out


def edges(base, words, starts, blocks):
    """(calls {(caller, callee): n}, indirect {caller: n}, weight {function: guest instr})."""
    def fn(a):
        return starts[bisect.bisect_right(starts, a) - 1]

    end = base + 4 * len(words)
    startset = set(starts)
    calls, indirect, weight = collections.Counter(), collections.Counter(), collections.Counter()
    # A list block may run past a later list entry (mid-block entry): count its instructions once per entry, but
    # attribute a branch at `last` once per entry of every block that reaches it, which is what executes.
    for pc, (n, length, w, last) in blocks.items():
        f = fn(pc)
        weight[f] += n * length
        t = cfg.direct_target(w, last)
        if t is not None and t[1] and t[0] != last + 4:
            callee = t[0] if base <= t[0] < end and t[0] in startset else ("outside", t[0])
            calls[(f, callee)] += n
        elif w >> 26 == 19 and cfg.xo(w) in (16, 528) and w & 1:
            indirect[f] += n
        elif t is not None and not t[1] and base <= t[0] < end and fn(t[0]) != f and t[0] == fn(t[0]):
            calls[(f, t[0])] += n  # tail call
        elif w == cfg.BCTR:
            if cfg.classify_bctr(words, (last - base) // 4, (f - base) // 4) == "pointer":
                indirect[f] += n  # tail call through a pointer
    return calls, indirect, weight


def select(ranked, open_, size):
    return [f for f in ranked if f not in open_][:size]


def grow(selected, calls, open_, share):
    """Add closed callees of selected callers that take more than `share` of all selected-caller calls, to a fixpoint."""
    hot = set(selected)
    while True:
        total = sum(n for (a, _), n in calls.items() if a in hot) or 1
        into = collections.Counter()
        for (a, b), n in calls.items():
            if a in hot and isinstance(b, int) and b not in hot and b not in open_:
                into[b] += n
        add = [b for b, n in into.items() if n > share * total]
        if not add:
            return hot
        hot.update(add)


def stats(hot, calls, indirect, weight):
    total = sum(weight.values()) or 1
    inside = sum(weight[f] for f in hot)
    s = collections.Counter()
    for (a, b), n in calls.items():
        if a in hot:
            key = "outside_text" if not isinstance(b, int) else ("tier" if b in hot else "bridge_down")
            s[key] += n
        elif isinstance(b, int) and b in hot:
            s["bridge_up"] += n
    s["indirect"] = sum(indirect[f] for f in hot)
    return len(hot), inside / total, inside, dict(s)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("rpx")
    ap.add_argument("counts")
    ap.add_argument("--sizes", default="41,192,387,800")
    ap.add_argument("--edge-share", type=float, action="append")
    ap.add_argument("--list", type=int, help="print the N heaviest closed functions")
    a = ap.parse_args(argv)
    base, words, pointers = cfg.load_rpx(a.rpx)
    starts, open_ = cfg.analyse(base, words, pointers)
    blocks = block_info(base, words, cfg.read_weights(a.counts))
    calls, indirect, weight = edges(base, words, starts, blocks)
    ranked = [f for f, _ in weight.most_common()]
    total = sum(weight.values())
    print("guest instructions %d, functions run %d, closed-and-run %d" % (total, len(ranked),
                                                                          sum(f not in open_ for f in ranked)))
    if a.list:
        ends = dict(zip(starts, starts[1:] + [base + 4 * len(words)]))
        for f in select(ranked, open_, a.list):
            nb = sum(1 for b in blocks if f <= b < ends[f])
            print("%08X %08X %.2f%% blocks=%d calls=%d indirect=%d" % (
                f, ends[f], 100.0 * weight[f] / total, nb, sum(n for (x, _), n in calls.items() if x == f), indirect[f]))
        return
    for size in (int(x) for x in a.sizes.split(",")):
        for share in [None] + (a.edge_share or [1e-3, 1e-4]):
            sel = select(ranked, open_, size)
            hot = set(sel) if share is None else grow(sel, calls, open_, share)
            n, cover, instr, s = stats(hot, calls, indirect, weight)
            per = lambda k: 1000.0 * s.get(k, 0) / instr
            print("top %-4d share=%-6s -> %4d fns, cover %.1f %% | per 1000 tier instr: tier-call %.2f bridge-down %.2f "
                  "bridge-up %.2f indirect %.2f outside %.2f" % (
                      size, "-" if share is None else "%g" % share, n, 100 * cover, per("tier"), per("bridge_down"),
                      per("bridge_up"), per("indirect"), per("outside_text")))


if __name__ == "__main__":
    main()
