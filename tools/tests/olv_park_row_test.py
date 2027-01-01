#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""emu-insights-exact 2027-01-02: the Wind Waker HD Miiverse-thread park row (NWIIU_CODE_PATCH_OLVPARK).

The row must be exactly the community pack's edit (Workarounds/WindWakerHD_FPSSlowdownFix, [WWHDEU]
0x025AC21C = nop): one word, the old word a `bl 0203BBB0` (the olv manager start-up), the new one `nop`.
It is a definition only: no profile or env file may switch it on until its effect is measured.
Optional game check (never in CI, no game data in the repo): NWIIU_TEST_WWHD_RPX=<EU v0 cking.rpx> checks
the old word and the `lwz r3,0(r31)` before it in the real code.
"""
import os
import pathlib
import re
import struct
import sys
import tomllib
import unittest
import zlib

ROOT = pathlib.Path(__file__).resolve().parents[2]
CONFIG = ROOT / "configs" / "wwhd-eu-v0.toml"
SPEC = "025AC21C:4BA8F995>60000000"
START = 0x0203BBB0  # olv manager start-up (creates OliveHeap / CurlHeap, resumes OliveOperationMgrThread)
LWZ_R3_0_R31 = 0x807F0000
NOP = 0x60000000
OFF = ("", "0")  # code_patch::enabled_in: any other value switches a patch on


def parse_spec(spec):
    """Same grammar as runtime/code_patch.h parse(): ADDR:OLD>NEW[;...]."""
    words = []
    for part in re.split(r"[;,]", spec):
        part = part.strip()
        m = re.fullmatch(r"([0-9A-Fa-f]{1,8}):([0-9A-Fa-f]{1,8})>([0-9A-Fa-f]{1,8})", part)
        if not m:
            raise ValueError("malformed word %r" % part)
        words.append(tuple(int(g, 16) for g in m.groups()))
    return words


def bl_target(at, word):
    if word >> 26 != 18 or word & 3 != 1:
        return None
    li = word & 0x03FFFFFC
    if li & 0x02000000:
        li -= 0x04000000
    return (at + li) & 0xFFFFFFFF


def rpx_word(path, address):
    d = open(path, "rb").read()
    shoff, = struct.unpack_from(">I", d, 0x20)
    shentsize, shnum = struct.unpack_from(">HH", d, 0x2E)
    for i in range(shnum):
        _n, typ, flags, addr, off, size, _l, _i, _a, _e = struct.unpack_from(">10I", d, shoff + i * shentsize)
        if typ != 1 or not flags & 4:
            continue
        data = d[off:off + size]
        if flags & 0x08000000:
            data = zlib.decompress(data[4:])
        if addr <= address < addr + len(data):
            return struct.unpack_from(">I", data, address - addr)[0]
    return None


def env_words():
    """(file, word, value) for every env-style assignment in the repo's configs, profiles, tools, platform code."""
    for path in list((ROOT / "configs").glob("**/*.toml")):
        data = tomllib.loads(path.read_text())
        for name, table in data.get("env_profile", {}).items():
            for k, v in table.items():
                yield "%s[%s]" % (path.name, name), k, str(v)
    pat = re.compile(r"\b(NWIIU_OLVPARK|NWIIU_CODE_PATCHES)\b\W{0,6}?(?:=|,)\s*\"?([^\"\n]*)")
    for sub in ("profiles", "configs", "tools", "platform", "nWiiURuntime/include", "backends"):
        for path in (ROOT / sub).glob("**/*"):
            if not path.is_file() or path.name == pathlib.Path(__file__).name or "code_patch" in path.name:
                continue
            if path.suffix not in (".txt", ".env", ".sh", ".toml", ".py", ".h", ".cpp", ".json", ".ini"):
                continue
            for line in path.read_text(errors="replace").splitlines():
                if line.lstrip().startswith(("#", "//", "*", "/*")):  # comments name the word, they do not set it
                    continue
                for m in pat.finditer(line):
                    yield str(path.relative_to(ROOT)), m.group(1), m.group(2).split("#")[0].strip()


class OlvParkRow(unittest.TestCase):
    def setUp(self):
        self.cfg = tomllib.loads(CONFIG.read_text())

    def test_row_is_the_pack_edit(self):
        row = self.cfg["env_profile"]["wwhd"].get("NWIIU_CODE_PATCH_OLVPARK")
        self.assertEqual(row, SPEC)
        words = parse_spec(row)
        self.assertEqual(len(words), 1, "one word, as the pack")
        addr, old, new = words[0]
        self.assertEqual(addr, 0x025AC21C, "EU address of [WWHDEU]")
        self.assertEqual(new, NOP, "the pack writes nop")
        self.assertEqual(bl_target(addr, old), START, "old word = bl to the olv manager start-up")

    def test_defined_once(self):
        text = CONFIG.read_text()
        self.assertEqual(len(re.findall(r"^NWIIU_CODE_PATCH_OLVPARK\s*=", text, re.M)), 1)

    def test_off_by_default(self):
        for where, word, value in env_words():
            if word == "NWIIU_OLVPARK":
                self.assertIn(value, OFF, "%s switches the olv park on (%s=%s)" % (where, word, value))
            elif word == "NWIIU_CODE_PATCHES":
                names = [t.lower() for t in re.split(r"[,;\s]+", value) if t]
                self.assertFalse("olvpark" in names or "all" in names,
                                 "%s switches the olv park on (%s=%s)" % (where, word, value))

    def test_parser_rejects_bad_rows(self):
        for bad in ("", "025AC21C:4BA8F995", "025AC21C>60000000", "zz:1>2"):
            with self.assertRaises(ValueError):
                parse_spec(bad)

    def test_bl_decode(self):
        self.assertIsNone(bl_target(0x025AC21C, NOP))
        self.assertIsNone(bl_target(0x025AC21C, 0x4BA8F994))  # b, no link
        self.assertEqual(bl_target(0x02000000, 0x48000009), 0x02000008)

    @unittest.skipUnless(os.environ.get("NWIIU_TEST_WWHD_RPX"), "game check needs NWIIU_TEST_WWHD_RPX")
    def test_game_words(self):
        rpx = os.environ["NWIIU_TEST_WWHD_RPX"]
        addr, old, _ = parse_spec(SPEC)[0]
        self.assertEqual(rpx_word(rpx, addr), old)
        self.assertEqual(rpx_word(rpx, addr - 4), LWZ_R3_0_R31)


if __name__ == "__main__":
    sys.exit(0 if unittest.main(exit=False).result.wasSuccessful() else 1)
