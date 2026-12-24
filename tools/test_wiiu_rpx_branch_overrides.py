#!/usr/bin/env python3
"""nxa64imp: branch overrides (R_PPC_REL24 import calls) in the RPX reader and the A64 function-tier emitter.
Synthetic data only."""
import os
import struct
import sys
import tempfile
import unittest
import zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))  # ctest runs with -I
import wiiu_a64_emit as E  # noqa: E402
import wiiu_rpx_branch_overrides as O  # noqa: E402

LAYOUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "nWiiURuntime", "include", "runtime",
                      "fn_tier_layout.h")
BASE = 0x02000100
STUB = 0x02F00000       # link-time import stub: not mapped at run time
IMPORT = 0xC0000040     # run-time import address (the symbol value)
BLR = 0x4E800020


def bl(at, to):
    return 0x48000001 | ((to - at) & 0x03FFFFFC)


def elf(sections):
    """a big-endian ELF with the given sections [(name, type, flags, addr, data, link, info)], shstrtab last."""
    names = b"\0"
    offs = []
    for s in sections:
        offs.append(len(names))
        names += s[0].encode() + b"\0"
    shstr_name = len(names)
    names += b".shstrtab\0"
    all_secs = [("", 0, 0, 0, b"", 0, 0)] + list(sections) + [(".shstrtab", 3, 0, 0, names, 0, 0)]
    name_offs = [0] + offs + [shstr_name]
    body = b""
    placed = []
    for s in all_secs:
        placed.append(0x34 + len(body) if s[4] else 0)
        body += s[4]
    shoff = 0x34 + len(body)
    hdr = bytearray(0x34)
    hdr[0:4] = b"\x7fELF"
    struct.pack_into(">I", hdr, 0x20, shoff)
    struct.pack_into(">HHH", hdr, 0x2E, 40, len(all_secs), len(all_secs) - 1)
    sh = b""
    for k, s in enumerate(all_secs):
        sh += struct.pack(">10I", name_offs[k], s[1], s[2], s[3], placed[k], len(s[4]), s[5], s[6], 4, 0)
    return bytes(hdr) + body + sh


def sample_rpx():
    # section indices: 1 .text, 2 .fimport_coreinit, 3 .symtab, 4 .strtab, 5 .rela.text
    words = [0x7C0802A6, bl(BASE + 4, STUB), bl(BASE + 8, BASE + 16), BLR, BLR]
    text = b"".join(struct.pack(">I", w) for w in words)
    strtab = b"\0OSLockMutex\0local\0"
    sym = bytes(16)
    sym += struct.pack(">IIIBBH", 1, IMPORT, 0, 0x12, 0, 2)          # OSLockMutex, FUNC, in .fimport
    sym += struct.pack(">IIIBBH", 13, BASE + 16, 4, 0x12, 0, 1)       # local, FUNC, in .text
    rela = struct.pack(">IIi", BASE + 4, (1 << 8) | O.R_PPC_REL24, 0)   # import call: target != encoding
    rela += struct.pack(">IIi", BASE + 8, (2 << 8) | O.R_PPC_REL24, 0)  # local call: target == encoding
    return elf([(".text", 1, 6, BASE, text, 0, 0),
                (".fimport_coreinit", 1, 2, IMPORT, bytes(8), 0, 0),
                (".symtab", 2, 0, 0, sym, 4, 0),
                (".strtab", 3, 0, 0, strtab, 0, 0),
                (".rela.text", 4, 0, 0, rela, 3, 1)]), words


class ReaderTest(unittest.TestCase):
    def test_overrides_and_imports(self):
        data, _ = sample_rpx()
        secs = O.sections(data)
        self.assertEqual(O.overrides(secs), {BASE + 4: IMPORT})
        self.assertEqual(O.overrides(secs, every=True), {BASE + 4: IMPORT, BASE + 8: BASE + 16})
        self.assertEqual(O.imports(secs), {IMPORT: "OSLockMutex"})

    def test_text_section(self):
        data, words = sample_rpx()
        secs = O.sections(data)
        text = next(s for s in secs if s["n"] == ".text")
        self.assertEqual(struct.unpack(">I", text["raw"][4:8])[0], words[1])

    def test_encoded_target(self):
        self.assertEqual(O.encoded_target(bl(BASE, STUB), BASE), STUB)
        self.assertEqual(O.encoded_target(0x4182FFF8, BASE), BASE - 8)  # beq -8
        self.assertIsNone(O.encoded_target(BLR, BASE))


class EmitterTest(unittest.TestCase):
    def setUp(self):
        _, self.words = sample_rpx()
        self.text = bytes(BASE - E.T0) + b"".join(struct.pack(">I", w) for w in self.words)
        f = tempfile.NamedTemporaryFile("w", suffix=".txt", delete=False)
        f.write("%08X 1 0\n%08X 1 0\n%08X 1 0\n" % (BASE, BASE + 16, BASE + 20))
        f.close()
        self.funcs = f.name

    def tearDown(self):
        E.set_branch_overrides({})
        E.set_flavour("harness")
        os.unlink(self.funcs)

    def test_decode_applies_override(self):
        E.set_branch_overrides({BASE + 4: IMPORT})
        self.assertEqual(E.decode(BASE + 4, self.words[1]).target, IMPORT)
        self.assertEqual(E.decode(BASE + 8, self.words[2]).target, BASE + 16)
        E.set_branch_overrides({})
        self.assertEqual(E.decode(BASE + 4, self.words[1]).target, STUB)

    def test_crc_folds_overrides(self):
        plain = zlib.crc32(self.text[BASE - E.T0:BASE + 16 - E.T0]) & 0xFFFFFFFF
        self.assertEqual(E.fn_crc(self.text, BASE, BASE + 16), plain)
        E.set_branch_overrides({BASE + 4: IMPORT, BASE + 0x100: 1})   # the second row is outside the range
        folded = zlib.crc32(self.text[BASE - E.T0:BASE + 16 - E.T0] + struct.pack(">II", BASE + 4, IMPORT))
        self.assertEqual(E.fn_crc(self.text, BASE, BASE + 16), folded & 0xFFFFFFFF)

    def test_nx_import_call_bridges_with_override(self):
        E.set_flavour("nx", macho=True, layout_path=LAYOUT)
        E.set_branch_overrides({BASE + 4: IMPORT})
        src = E.build(self.text, self.funcs, [BASE], {IMPORT: "OSLockMutex"}, {}, harness=False)[4]
        body = src.split("nufn_02000100:")[1].split("_nufn_enter:")[0]
        self.assertIn("bl nufn_ext", body)
        lo, hi = IMPORT & 0xFFFF, IMPORT >> 16
        self.assertIn("movz w1, #%d\n    movk w1, #%d, lsl #16\n" % (lo, hi), body)
        self.assertNotIn("#%d, lsl #16" % (STUB >> 16), body)

    def test_nx_refuses_raw_stub_call(self):
        E.set_flavour("nx", macho=True, layout_path=LAYOUT)
        with self.assertRaises(SystemExit) as cm:
            E.build(self.text, self.funcs, [BASE], {}, {}, harness=False)
        self.assertIn("--branch-overrides", str(cm.exception))


if __name__ == "__main__":
    unittest.main()
