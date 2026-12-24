#!/usr/bin/env python3
"""wiiu_rpx_branch_overrides.py: the runtime's branch overrides of an RPX, as "source target" lines.

The runtime (execution_image.cpp) does not patch R_PPC_REL24 / R_PPC_REL14 branches into guest memory: it keeps
image.branch_overrides[source] = symbol value + addend, and the interpreter and the block generator branch there.
For calls to imports that target (the import's symbol value, e.g. 0xC0xxxxxx) is NOT what the raw instruction
encodes, so a translator that decodes the text bytes (tools/wiiu_a64_emit.py) must apply these rows.

  wiiu_rpx_branch_overrides.py game.rpx > overrides.txt          rows whose target differs from the encoding
  wiiu_rpx_branch_overrides.py --all game.rpx > overrides.txt    every REL24 / REL14 row
  wiiu_rpx_branch_overrides.py --imports game.rpx > imports.txt  "address name" of the function imports
"""
import argparse
import struct
import sys
import zlib

R_PPC_REL24, R_PPC_REL14 = 10, 11
SHT_SYMTAB, SHT_RELA = 2, 4
SHF_RPL_ZLIB = 0x08000000


def sections(d):
    shoff, = struct.unpack(">I", d[0x20:0x24])
    shentsize, shnum, shstrndx = struct.unpack(">HHH", d[0x2E:0x34])
    out = []
    for i in range(shnum):
        name, typ, flags, addr, off, size, link, info, align, entsize = struct.unpack(
            ">10I", d[shoff + i * shentsize:shoff + i * shentsize + 40])
        raw = d[off:off + size] if typ != 8 else b""
        if flags & SHF_RPL_ZLIB and raw:
            raw = zlib.decompress(raw[4:])
        out.append(dict(name=name, typ=typ, flags=flags, addr=addr, raw=raw, link=link, info=info))
    shs = out[shstrndx]["raw"]
    for s in out:
        s["n"] = shs[s["name"]:shs.index(b"\0", s["name"])].decode("latin1") if s["name"] < len(shs) else ""
    return out


def encoded_target(word, source):
    """the target a direct branch word encodes at source (None: not a relative direct branch)"""
    op = word >> 26
    if op == 18:
        disp = word & 0x03FFFFFC
        if disp & 0x02000000:
            disp -= 0x04000000
    elif op == 16:
        disp = word & 0xFFFC
        if disp & 0x8000:
            disp -= 0x10000
    else:
        return None
    return None if word & 2 else (source + disp) & 0xFFFFFFFF


def overrides(secs, every=False):
    loaded = sorted((s["addr"], s["raw"]) for s in secs if s["typ"] == 1 and s["addr"] and s["raw"])

    def word_at(a):
        for base, raw in loaded:
            if base <= a and a + 4 <= base + len(raw):
                return struct.unpack(">I", raw[a - base:a - base + 4])[0]
        return None

    rows = {}
    for s in secs:
        if s["typ"] != SHT_RELA:
            continue
        sym = secs[s["link"]]["raw"]
        r = s["raw"]
        for j in range(0, len(r) - 11, 12):
            off, inf, add = struct.unpack(">IIi", r[j:j + 12])
            if inf & 0xFF not in (R_PPC_REL24, R_PPC_REL14):
                continue
            value, = struct.unpack(">I", sym[(inf >> 8) * 16 + 4:(inf >> 8) * 16 + 8])
            target = (value + add) & 0xFFFFFFFF
            w = word_at(off)
            if every or w is None or encoded_target(w, off) != target:
                rows[off] = target
    return rows


def imports(secs):
    out = {}
    for s in secs:
        if s["typ"] != SHT_SYMTAB:
            continue
        st = secs[s["link"]]["raw"]
        r = s["raw"]
        for j in range(0, len(r) - 15, 16):
            n, v, sz, inf, oth, shn = struct.unpack(">IIIBBH", r[j:j + 16])
            if inf & 0xF == 2 and v and shn < len(secs) and secs[shn]["n"].startswith(".fimport_"):
                out[v] = st[n:st.index(b"\0", n)].decode("latin1")
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("rpx")
    ap.add_argument("--all", action="store_true", help="every REL24 / REL14 row, not only the ones that differ")
    ap.add_argument("--imports", action="store_true", help='print "address name" of the function imports instead')
    a = ap.parse_args(argv)
    secs = sections(open(a.rpx, "rb").read())
    if a.imports:
        for v, name in sorted(imports(secs).items()):
            sys.stdout.write("%08X %s\n" % (v, name))
        return 0
    for src, tgt in sorted(overrides(secs, a.all).items()):
        sys.stdout.write("%08X %08X\n" % (src, tgt))
    return 0


if __name__ == "__main__":
    sys.exit(main())
