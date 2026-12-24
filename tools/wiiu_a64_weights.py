#!/usr/bin/env python3
"""Block-level HW weighting for the wiiu_a64_emit.py count (fablefn rev 2 P2b recount).

Inputs: --blocks FILE, one per profiled build (repeatable): "guest_block_hex samples a64_size" per line, from a HW PC
profile symbolised against that build's ELF (size = the recomp_ symbol size / 4). Game-derived: keep them local.
  wiiu_a64_weights.py --text text.bin --funcs funcs.txt --imports imports.txt --blocks b15.tsv --blocks b12.tsv \\
      --top 192 --certain 20 --pps 20 [--out fn.S --json fn.json --boot 400]
Function weight = HW samples. Block weight = execution estimate (samples / A64 size of the block).
The set = the --certain hottest functions plus --pps functions drawn systematically by weight from the rest of the
top --top; the aggregate is stratified, its interval comes from a bootstrap (Poisson block samples, resampled draws).
"""
import argparse
import bisect
import collections
import json
import os
import random
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wiiu_a64_emit as E  # noqa: E402


def split_unreached(starts, sampled, text):
    """add function starts where sampled code follows a function's reachable body (funcs.txt lacks them)."""
    starts, added = sorted(starts), 0
    done = set()
    while True:
        by = collections.defaultdict(list)
        for a in sampled:
            k = bisect.bisect_right(starts, a) - 1
            if k >= 0:
                by[starts[k]].append(a)
        new = []
        for f, blocks in by.items():
            if f in done:
                continue
            k = bisect.bisect_right(starts, f)
            end = starts[k] if k < len(starts) else f + 0x4000
            end = min(end, E.T0 + len(text))
            fn = E.Fn(f, end, text)
            unc = [a for a in blocks if a not in fn.ins]
            g = f
            while g < end and (g in fn.ins or struct.unpack(">I", text[g - E.T0:g - E.T0 + 4])[0] == 0):
                g += 4
            if unc and g < end and g <= max(unc):
                new.append(g)
            else:
                done.add(f)
        if not new:
            return starts, added
        for g in new:
            bisect.insort(starts, g)
        added += len(new)


def pc_weights(pcs, profiles, orders=None):
    """profiles: [(samples{block: n}, sizes{block: a64})] -> {pc: estimated executions}."""
    w = collections.defaultdict(float)
    orders = orders or [sorted(sizes) for _, sizes in profiles]
    for (samples, sizes), order in zip(profiles, orders):
        for pc in pcs:
            k = bisect.bisect_right(order, pc) - 1
            if k >= 0 and samples.get(order[k]) and sizes[order[k]]:
                w[pc] += samples[order[k]] / sizes[order[k]]
    return w


def block_weights(fn, profiles, orders=None):
    w = pc_weights(fn.ins, profiles, orders)
    return {s: sum(w.get(i.pc, 0) for i in lst) / len(lst) for s, lst in fn.blocks}


def pick(fweight, top, certain, pps):
    """-> (certain list, drawn list, weight share of the rest within the top set)."""
    ranked = [f for f, _ in sorted(fweight.items(), key=lambda kv: (-kv[1], kv[0]))][:top]
    cert, rest = ranked[:certain], ranked[certain:]
    total = sum(fweight[f] for f in ranked)
    rest_w = sum(fweight[f] for f in rest)
    drawn, acc, step = [], 0.0, rest_w / pps if pps else 0.0
    x = step / 2
    for f in rest:
        acc += fweight[f]
        while step and x < acc:
            drawn.append(f)
            x += step
    return cert, drawn, rest_w / total if total else 0.0


def aggregate(values, cert_weights, rest_share, drawn_index=None):
    """values: per-function numbers, certain first. Certain by weight, drawn ones as a plain mean."""
    n = len(cert_weights)
    idx = list(drawn_index) if drawn_index is not None else list(range(n, len(values)))
    cw = sum(cert_weights)
    c = sum(w * v for w, v in zip(cert_weights, values)) / cw if cw else 0.0
    if not idx:
        return c
    return (1.0 - rest_share) * c + rest_share * sum(values[k] for k in idx) / len(idx)


def fn_ratio(per_block, weights):
    """(a64/unit, native share) of one function, None when nothing is weighted."""
    a = u = n = 0.0
    for s, (cost, units, native, _) in per_block.items():
        e = weights.get(s, 0)
        a, u, n = a + e * cost, u + e * units, n + e * native
    return (a / u, n / u) if u else None


def poisson(rng, lam):
    if lam > 30:
        return max(0, round(rng.gauss(lam, lam ** 0.5)))
    limit, k, p = 2.718281828459045 ** -lam, 0, 1.0
    while True:
        p *= rng.random()
        if p <= limit:
            return k
        k += 1


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for name in ("--text", "--funcs"):
        ap.add_argument(name, required=True)
    ap.add_argument("--imports", default="")
    ap.add_argument("--blocks", action="append", required=True)
    ap.add_argument("--top", type=int, default=192)
    ap.add_argument("--certain", type=int, default=20)
    ap.add_argument("--pps", type=int, default=20)
    ap.add_argument("--boot", type=int, default=400)
    ap.add_argument("--out", default="")
    ap.add_argument("--json", default="")
    a = ap.parse_args(argv)
    text = E.load_text(a.text)
    imports = {}
    if a.imports:
        with open(a.imports) as fh:
            imports = {int(p[0], 16): p[1] for p in (l.split() for l in fh) if len(p) > 1}
    profiles = []
    for path in a.blocks:
        samples, sizes = {}, {}
        with open(path) as fh:
            for p in (l.split() for l in fh):
                b = int(p[0], 16)
                samples[b], sizes[b] = int(p[1]), int(p[2])
        profiles.append((samples, sizes))
    sampled = {b for s, _ in profiles for b, n in s.items() if n}
    with open(a.funcs) as fh:
        starts, added = split_unreached([int(l.split()[0], 16) for l in fh if l.strip()], sampled, text)
    fweight = collections.Counter()
    for samples, _ in profiles:
        for b, n in samples.items():
            k = bisect.bisect_right(starts, b) - 1
            if n and k >= 0:
                fweight[starts[k]] += n
    cert, drawn, rest_share = pick(fweight, a.top, a.certain, a.pps)
    sel = cert + drawn
    ends = {f: (starts[bisect.bisect_right(starts, f)] if f != starts[-1] else f + 0x4000) for f in sel}
    alloc = {}
    for f in sel:
        alloc.update(block_weights(E.Fn(f, ends[f], text), profiles))
    gmap, fmap = E.allocate([E.Fn(f, ends[f], text) for f in sel], alloc)
    fns, ems, lines = [], [], ["// generated by wiiu_a64_weights.py. Holds translated game code: keep local.", "    .text"]
    for f in sel:
        fn = E.Fn(f, ends[f], text)
        em = E.Emit(fn, gmap, fmap, set(sel), imports, "harness", bool(fmap))
        lines += em.emit()
        fns.append(fn)
        ems.append(em)
    lines.append(E.runtime_s(gmap, fmap))
    if a.out:
        with open(a.out, "w") as fh:
            fh.write("\n".join(lines) + "\n")
    if a.json:
        with open(a.json, "w") as fh:
            json.dump(dict(headers={"%08X" % f.entry: sorted(f.headers) for f in fns},
                           ranges=[(f.entry, f.end) for f in fns], pcs=sorted(pc for f in fns for pc in f.ins)), fh)
    per_block = [E.per_block_cost(em) for em in ems]
    cw = [fweight[f] for f in cert]
    orders = [sorted(z) for _, z in profiles]

    def ratios(profs, fallback=None):
        out = []
        for k, fn in enumerate(fns):
            r = fn_ratio(per_block[k], block_weights(fn, profs, orders))
            if r is None:
                if fallback is None:
                    raise SystemExit("fn %08X: no weighted block" % fn.entry)
                r = fallback[k]
            out.append(r)
        return out

    base = ratios(profiles)
    for k, f in enumerate(sel):
        print("fn %08X %s hw=%d a64/unit=%.2f native=%.3f" % (f, "cert" if k < len(cert) else "pps", fweight[f], *base[k]))
    print("added_starts %d weighted a64/unit %.3f native %.4f" %
          (added, *(aggregate([r[j] for r in base], cw, rest_share) for j in (0, 1))))
    rng, boot = random.Random(1), ([], [])
    for _ in range(a.boot):
        profs = [({b: poisson(rng, n) for b, n in s.items()}, z) for s, z in profiles]
        r = ratios(profs, base)
        idx = [rng.randrange(len(cert), len(sel)) for _ in drawn] if drawn else None
        for j in (0, 1):
            boot[j].append(aggregate([x[j] for x in r], cw, rest_share, idx))
    if a.boot:
        for name, v in (("a64/unit", sorted(boot[0])), ("native", sorted(boot[1]))):
            print("boot %s 95%% [%.4f, %.4f]" % (name, v[int(0.025 * (len(v) - 1))], v[int(0.975 * (len(v) - 1))]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
