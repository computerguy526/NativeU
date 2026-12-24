#!/usr/bin/env python3
"""Synthetic PPC words for tools/wiiu_closed_cfg.py."""
import unittest

import wiiu_closed_cfg as c

BASE = 0x02000000
BLR, BCTR = c.BLR, c.BCTR
NOP = 0x60000000
STWU = 0x9421FFF0


def b(src, dst, link=False):
    return (18 << 26) | ((dst - src) & 0x03FFFFFC) | int(link)


def at(i):
    return BASE + 4 * i


MTCTR = lambda r: (31 << 26) | (r << 21) | (0x120 << 11) | (467 << 1)
CMPLWI = (10 << 26) | (3 << 16) | 5
LWZX = lambda rd: (31 << 26) | (rd << 21) | (23 << 1)
LWZ = lambda rd: (32 << 26) | (rd << 21) | (3 << 16)
ADDI = lambda rd: (14 << 26) | (rd << 21)


class ClosedCfg(unittest.TestCase):
    def test_bctr_kinds(self):
        self.assertEqual(c.classify_bctr([CMPLWI, LWZX(12), MTCTR(12), BCTR], 3, 0), "switch")
        self.assertEqual(c.classify_bctr([LWZ(12), MTCTR(12), BCTR], 2, 0), "pointer")
        self.assertEqual(c.classify_bctr([MTCTR(4), BCTR], 1, 0), "pointer")
        self.assertEqual(c.classify_bctr([ADDI(12), MTCTR(12), BCTR], 2, 0), "unknown")
        self.assertEqual(c.classify_bctr([NOP, BCTR], 1, 0), "unknown")

    def test_functions_and_reasons(self):
        words = [
            b(at(0), at(3), link=True), b(at(1), at(7), link=True), BLR,  # 0: closed, calls 3 and 7
            STWU, b(at(4), at(9)), BLR,             # 3: tail-jumps into the middle of 7
            NOP,                                    # 6: falls into 7 (start because called)
            STWU, NOP, NOP, BLR,                    # 7
            b(at(11), at(7)),                       # 11: tail call to a start: closed
            ADDI(12), MTCTR(12), BCTR,              # 12: computed jump
        ]
        words[6] = NOP
        pointers = {at(6), at(11), at(12)}  # 11 follows a blr
        starts, open_ = c.analyse(BASE, words, pointers)
        self.assertEqual(starts, [at(0), at(3), at(6), at(7), at(11), at(12)])
        self.assertNotIn(at(0), open_)
        self.assertEqual(open_[at(3)], {"jumps into another function"})
        self.assertEqual(open_[at(6)], {"falls through"})
        self.assertEqual(open_[at(7)], {"entered in the middle", "entered by fall-through"})
        self.assertNotIn(at(11), open_)
        self.assertEqual(open_[at(12)], {"computed jump"})

    def test_weights(self):
        words = [NOP, NOP, BLR, ADDI(12), MTCTR(12), BCTR]
        starts, open_ = c.analyse(BASE, words, {at(3)})
        total, closed, reasons, _ = c.shares(BASE, words, starts, open_, {at(0): 10, at(3): 30, 0x10: 99})
        self.assertEqual((total, closed, reasons), (40, 10, {"computed jump": 30}))
        total, closed, _, _ = c.shares(BASE, words, starts, open_, {at(1): 10, at(3): 10}, per_instruction=True)
        self.assertEqual((total, closed), (50, 20))


if __name__ == "__main__":
    unittest.main()
