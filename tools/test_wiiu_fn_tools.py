#!/usr/bin/env python3
"""Unit tests of the fablefn stage P tools (synthetic data, no compiler needed)."""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))  # ctest runs with -I

import wiiu_closed_cfg as cfg
import wiiu_fn_closure as closure
import wiiu_fn_pins_probe as pins
import wiiu_fn_proto as proto

BASE = 0x02000000
BLR = 0x4E800020


def bl(at, to):
    return 0x48000001 | ((to - at) & 0x03FFFFFC)


class Closure(unittest.TestCase):
    def setUp(self):
        # A calls B twice (two blocks) and C once; B and C are leaves; a bctrl in C.
        a, b, c = BASE, BASE + 24, BASE + 32
        self.words = [bl(a, b), bl(a + 4, b), bl(a + 8, c), 0x60000000, 0x60000000, BLR,
                      0x60000000, BLR, 0x4E800421, BLR]
        self.fn = (a, b, c)
        starts = [a, b, c]
        counts = {a: 10, a + 4: 10, a + 8: 1, a + 12: 1, b: 20, c: 1, c + 4: 1}
        blocks = closure.block_info(BASE, self.words, counts)
        self.starts = starts
        self.calls, self.indirect, self.weight = closure.edges(BASE, self.words, starts, blocks)

    def test_edges(self):
        a, b, c = self.fn
        self.assertEqual(self.calls[(a, b)], 20)
        self.assertEqual(self.calls[(a, c)], 1)
        self.assertEqual(self.indirect[c], 1)
        self.assertGreater(self.weight[b], self.weight[c])

    def test_stats_and_closure(self):
        a, b, c = self.fn
        n, _, _, s = closure.stats({a}, self.calls, self.indirect, self.weight)
        self.assertEqual((n, s["bridge_down"]), (1, 21))
        hot = closure.grow([a], self.calls, {}, 0.5)
        self.assertEqual(hot, {a, b})
        self.assertEqual(closure.grow([a], self.calls, {b: {"open"}}, 0.5), {a})


class Pins(unittest.TestCase):
    def test_sets(self):
        self.assertEqual(len(pins.regs_of("s7")), 10)
        self.assertEqual(len(pins.regs_of("s15")), 3 + 15 + 8)
        self.assertEqual(len(set(pins.HOSTS)), len(pins.GUEST))

    def test_mentions(self):
        text = ("0000000000000000 <f>:\n   0:\t2a0003e9 \tmov\tw9, w0\n   4:\t1e604100 \tfmov\td0, d8\n"
                "   8:\t91000000 \tadd\tx0, x0, #0x19\n   c:\t94000000 \tbl\t0 <x19>\n"
                "  10:\t34000000 \tcbz\tx0, d8 <f+0xd8>\n  14:\t54000000 \tb.eq\td8 <f+0xd8>\n")
        hit = pins.mentions(text, ["x9", "x19", "d8"])
        self.assertEqual(len(hit["f"]), 2)


class Proto(unittest.TestCase):
    def test_ending(self):
        self.assertEqual(proto.ending(0x100, bl(0x100, 0x200)), ("call", 0x200))
        self.assertEqual(proto.ending(0x100, 0x48000010), ("jump", 0x110))
        self.assertEqual(proto.ending(0x100, 0x4182FFF0), ("cond", 0xF0))
        self.assertEqual(proto.ending(0x100, BLR), ("ret", None))
        self.assertEqual(proto.ending(0x100, 0x4E800421), ("indirect", None))
        self.assertEqual(proto.ending(0x100, 0x60000000), ("fall", None))

    def test_walk(self):
        text = ("0000000000000000 <f>:\n   0:\t00000000 \tcbz\tw0, 10 <f+0x10>\n   4:\t00000000 \tldr\tw1, [sp]\n"
                "   8:\t00000000 \tnop\n   c:\t00000000 \tret\n  10:\t00000000 \tb\t10 <f+0x10>\n"
                "\t\t\t10: R_AARCH64_JUMP26\trecomp_X\n")
        fns, _ = proto.parse_objdump(text)
        chain = lambda a, m, o, first: "after" if m == "b" and o.startswith("@recomp_") else None
        self.assertEqual([m for _, m, _ in proto.walk(fns["f"], 0, chain)], ["cbz", "b"])
        ret = lambda a, m, o, first: "after" if m == "ret" else None
        self.assertEqual(len(proto.walk(fns["f"], 0, ret)), 4)


if __name__ == "__main__":
    unittest.main()
