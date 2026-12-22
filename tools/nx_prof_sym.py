#!/usr/bin/env python3
"""nxbest3: symbolise sdmc:/nxport/prof.tsv (NWIIU_NX_PROF=1, platform/switch/src/nx_prof.cpp) against the NRO's .elf.

usage: nx_prof_sym.py prof.tsv yoshi_nx.elf [--top 40] [--window N|all] [--addr2line aarch64-none-elf-addr2line]
The .elf is the one linked with the NRO (devkitA64 links at 0, so a TSV offset = an .elf address). Prints, per thread,
the top functions by sample share (and the per-window CPU ms from #ticks), summed over the chosen windows.
"""
import argparse
import collections
import subprocess
import sys


def parse(path):
    windows, cur = [], None
    with open(path) as f:
        for line in f:
            line = line.rstrip("\n")
            if line.startswith("#window"):
                parts = line.split()
                cur = {"swap": int(parts[1]), "rows": [], "ticks": {}}
                windows.append(cur)
            elif line.startswith("#ticks") and cur is not None:
                _, thread, ms = line.split()
                cur["ticks"][thread] = int(ms)
            elif line and cur is not None:
                thread, pc, count, _ = line.split("\t")
                cur["rows"].append((thread, pc, int(count)))
    return windows


def symbolise(elf, addrs, tool):
    if not addrs:
        return {}
    out = subprocess.run([tool, "-f", "-C", "-e", elf] + addrs, capture_output=True, text=True, check=True).stdout
    lines = out.splitlines()
    return {a: lines[2 * i] for i, a in enumerate(addrs) if 2 * i < len(lines)}


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("tsv")
    ap.add_argument("elf")
    ap.add_argument("--top", type=int, default=40)
    ap.add_argument("--window", default="all")
    ap.add_argument("--addr2line", default="aarch64-none-elf-addr2line")
    a = ap.parse_args(argv)
    windows = parse(a.tsv)
    if a.window != "all":
        windows = [w for w in windows if w["swap"] == int(a.window)]
    if not windows:
        print("no windows")
        return 1
    addrs = sorted({pc for w in windows for _, pc, _ in w["rows"] if not pc.startswith("!")})
    names = symbolise(a.elf, addrs, a.addr2line)
    per = collections.defaultdict(collections.Counter)
    totals = collections.Counter()
    ticks = collections.Counter()
    for w in windows:
        for thread, ms in w["ticks"].items():
            ticks[thread] += ms
        for thread, pc, n in w["rows"]:
            per[thread][names.get(pc, pc if pc.startswith("!") else "?" + pc)] += n
            totals[thread] += n
    print(f"windows={len(windows)} swaps={[w['swap'] for w in windows]}")
    for thread in sorted(per):
        print(f"== {thread}: {totals[thread]} samples in the top rows, cpu {ticks[thread]} ms")
        for name, n in per[thread].most_common(a.top):
            print(f"{100.0 * n / max(1, totals[thread]):6.2f}%  {n:7d}  {name}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
