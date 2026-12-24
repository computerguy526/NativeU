#!/usr/bin/env python3
"""Synthetic-data tests for wiiu_a64_weights.py."""
import os
import struct
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wiiu_a64_emit as E  # noqa: E402
import wiiu_a64_weights as W  # noqa: E402

BLR, NOP = 0x4E800020, 0x60000000


def image(words):
    return bytes(0x100 - 0x20) + b"".join(struct.pack(">I", w) for w in words)


BASE = E.T0 - 0x20 + 0x100


class Weights(unittest.TestCase):
    def test_exec_estimate_divides_by_block_size(self):
        w = W.pc_weights([0x100, 0x104, 0x108], [({0x100: 20, 0x108: 30}, {0x100: 10, 0x108: 60})])
        self.assertEqual((w[0x100], w[0x104], w[0x108]), (2.0, 2.0, 0.5))

    def test_two_builds_add_with_their_own_sizes(self):
        w = W.pc_weights([0x100], [({0x100: 10}, {0x100: 10}), ({0x100: 10}, {0x100: 5})])
        self.assertEqual(w[0x100], 3.0)

    def test_split_adds_a_start_for_code_behind_a_return(self):
        text = image([NOP, BLR, NOP, BLR])
        starts, added = W.split_unreached([BASE], {BASE, BASE + 8}, text)
        self.assertEqual((starts, added), ([BASE, BASE + 8], 1))

    def test_split_keeps_a_reachable_function(self):
        text = image([NOP, BLR])
        self.assertEqual(W.split_unreached([BASE], {BASE}, text), ([BASE], 0))

    def test_pick_is_certain_head_plus_weight_proportional_draws(self):
        fw = {1: 100, 2: 50, 3: 30, 4: 10, 5: 10, 6: 1}
        cert, drawn, rest = W.pick(fw, top=5, certain=2, pps=2)
        self.assertEqual(cert, [1, 2])
        self.assertEqual(drawn, [3, 4])
        self.assertAlmostEqual(rest, 50 / 200)

    def test_aggregate_is_stratified(self):
        self.assertAlmostEqual(W.aggregate([2.0, 4.0, 6.0, 8.0], [3, 1], 0.5), 0.5 * 2.5 + 0.5 * 7.0)

    def test_fn_ratio(self):
        pb = {0: (10, 2, 2, None), 4: (3, 3, 0, None)}
        self.assertEqual(W.fn_ratio(pb, {0: 1, 4: 2}), (16 / 8, 2 / 8))
        self.assertIsNone(W.fn_ratio(pb, {}))


if __name__ == "__main__":
    unittest.main()
