#!/usr/bin/env python3
"""Unit tests for wiiu_a64_emit.py / wiiu_a64_harness.py (P2b asm-text backend probe). Synthetic code only.

The differential run against the reference interpreter needs an AArch64 macOS host with devkitA64
(wiiu_a64_harness.py prepare + run.sh); these tests cover what can be checked anywhere.
"""
import os
import random
import re
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wiiu_a64_emit as E  # noqa: E402
import wiiu_a64_harness as H  # noqa: E402

BASE = 0x02000100


def image(words, base=BASE):
    return bytes(base - E.T0) + b"".join(struct.pack(">I", w) for w in words)


def funcs_file(entries, end):
    f = tempfile.NamedTemporaryFile("w", suffix=".txt", delete=False)
    f.write("".join("%08X 1 0\n" % e for e in entries) + "%08X 1 0\n" % end)
    f.close()
    return f.name


class DecodeTest(unittest.TestCase):
    def test_addi_and_li(self):
        i = E.decode(0, H._d(14, 3, 1, -16))
        self.assertEqual((i.op, i.f["d"], i.f["a"], i.f["imm"]), ("addi", 3, 1, -16))
        self.assertEqual(i.gr, [1])
        li = E.decode(0, H._d(14, 3, 0, 5))
        self.assertEqual(li.gr, [])          # rA = 0 is the literal 0

    def test_rlwinm_fields_and_rc(self):
        i = E.decode(0, H._m(21, 4, 5, 3, 0, 28, 1))
        self.assertEqual((i.op, i.f["sh"], i.f["mb"], i.f["me"], i.f["rc"]), ("rlwinm", 3, 0, 28, 1))
        self.assertEqual(i.crw, {0})
        self.assertTrue(i.native)

    def test_stmw_units_per_register(self):
        i = E.decode(0, H._d(47, 20, 1, 8))
        self.assertEqual((i.op, i.units), ("stmw", 12))
        self.assertEqual(i.gr[0], 1)

    def test_branch_kinds(self):
        self.assertEqual(E.decode(0x100, 0x48000011).kind, "call")          # bl +0x10
        self.assertEqual(E.decode(0x100, 0x48000011).target, 0x110)
        bc = E.decode(0x100, (16 << 26) | (12 << 21) | (2 << 16) | 8)     # beq +8
        self.assertEqual((bc.kind, bc.target, bc.crr), ("cond", 0x108, {0}))
        self.assertEqual(E.decode(0, 0x4E800020).kind, "ret")
        self.assertEqual(E.decode(0, 0x4E800421).kind, "icall")             # bctrl
        bdnz = E.decode(0x100, (16 << 26) | (16 << 21) | (0xFFF8 & 0xFFFC))
        self.assertTrue(bdnz.ctr_r and bdnz.ctr_w)

    def test_paired_singles_named(self):
        self.assertEqual(E.decode(0, H._af(4, 1, 2, 3, 4, 29)).op, "ps_madd")
        self.assertEqual(E.decode(0, H._x(592, 1, 2, 3, 0, op=4)).op, "ps_merge10")
        q = E.decode(0, (56 << 26) | (5 << 21) | (3 << 16) | (1 << 15) | (2 << 12) | 0xFF8)
        self.assertEqual((q.op, q.f["wbit"], q.f["q"], q.f["d"]), ("psq_l", 1, 2, -8))
        self.assertTrue(q.native)
        self.assertFalse(E.decode(0, H._af(4, 1, 2, 3, 4, 24)).native)     # ps_res stays on the helper

    def test_misc_x_forms_name_their_registers(self):
        mfcr = E.decode(0, H._x(19, 31, 0, 0))
        self.assertEqual((mfcr.op, mfcr.gw, mfcr.crr), ("mfcr", [31], set(range(8))))
        mtcrf = E.decode(0, H._x(144, 12, 0, 0) | (0x20 << 12))
        self.assertEqual((mtcrf.op, mtcrf.gr), ("mtcrf", [12]))
        lwarx = E.decode(0, H._x(20, 5, 0, 4))
        self.assertEqual((lwarx.gr, lwarx.gw), ([4], [5]))
        stwcx = E.decode(0, H._x(150, 5, 3, 4, 1))
        self.assertEqual(stwcx.gr, [5, 3, 4])

    def test_oe_forms_stay_on_helper(self):
        self.assertFalse(E.decode(0, H._x(266, 3, 4, 5) | (1 << 10)).native)   # addo
        self.assertTrue(E.decode(0, H._x(266, 3, 4, 5)).native)


class ImmTest(unittest.TestCase):
    def test_mask(self):
        self.assertEqual(E.ppc_mask(0, 31), 0xFFFFFFFF)
        self.assertEqual(E.ppc_mask(24, 31), 0xFF)
        self.assertEqual(E.ppc_mask(31, 0), 0x80000001)

    def test_bitmask_immediates(self):
        for v in (0xFF, 0xFFFF0000, 0x80000001, 0x55555555, 0x0F0F0F0F, 0xFFFFFFFC):
            self.assertTrue(E.is_bitmask32(v), hex(v))
        for v in (0, 0xFFFFFFFF, 0x12345678, 0x101):
            self.assertFalse(E.is_bitmask32(v), hex(v))


class CfgTest(unittest.TestCase):
    def setUp(self):
        # li r3,0 ; loop: addi r3,r3,1 ; cmpwi r3,10 ; blt loop ; bl ext ; blr
        self.words = [H._d(14, 3, 0, 0), H._d(14, 3, 3, 1), H._d(11, 0, 3, 10),
                      (16 << 26) | (12 << 21) | (0 << 16) | ((-8) & 0xFFFC), 0x48001001, 0x4E800020]
        self.text = image(self.words)

    def test_blocks_and_headers(self):
        fn = E.Fn(BASE, BASE + 4 * len(self.words), self.text)
        starts = [s for s, _ in fn.blocks]
        self.assertEqual(starts, [BASE, BASE + 4, BASE + 16, BASE + 20])
        self.assertEqual(fn.headers, {BASE, BASE + 4})

    def test_cr_liveness(self):
        # cmpwi cr0 ; cmpwi cr0 ; beq ; blr : the first compare is dead
        w = [H._d(11, 0, 3, 1), H._d(11, 0, 4, 2), (16 << 26) | (12 << 21) | (2 << 16) | 8, 0x4E800020,
             0x4E800020]
        fn = E.Fn(BASE, BASE + 4 * len(w), image(w))
        live = E.cr_liveness(fn, {BASE})
        self.assertEqual(live[BASE] & 1, 0)
        self.assertEqual(live[BASE + 4] & 1, 1)
        self.assertEqual(live[BASE + 12], E.ALL_CR)   # blr: everything

    def test_emit_counts_loop(self):
        path = funcs_file([BASE], BASE + 4 * len(self.words))
        try:
            fns, ems, gmap, fmap, src = E.build(self.text, path, [BASE], {}, {})
        finally:
            os.unlink(path)
        self.assertIn("fn_%08X:" % BASE, src)
        self.assertIn("subs x27, x27, #1", src)          # checkpoints
        self.assertIn("b.lt", src)                        # cmpwi + blt fused on the host flags
        pb = E.per_block_cost(ems[0])
        n, u, nu, c = pb[BASE + 4]
        self.assertEqual((u, nu), (3, 3))
        self.assertLessEqual(n, 8)


class ZooEmitTest(unittest.TestCase):
    """Random native-form functions (the harness zoo) must emit text that respects the A64 operand ranges."""

    def test_zoo_emits_valid_ranges(self):
        rng = random.Random(5)
        words, entries, pc = [], [], BASE
        for _ in range(40):
            fn = H.zoo_function(rng)
            entries.append(pc)
            words += fn + [0] * 4
            pc += 4 * (len(fn) + 4)
        path = funcs_file(entries, pc)
        try:
            fns, ems, gmap, fmap, src = E.build(image(words), path, entries, {}, {})
        finally:
            os.unlink(path)
        self.assertNotRegex(src, r"\bx18\b|\bw18\b")
        self.assertNotIn("#0xffffffff\n", src.replace("and w0, w26, #0xfffffffc", ""))
        for m in re.finditer(r"stp d\d+, d\d+, \[x29, #(\d+)\]", src):
            self.assertLessEqual(int(m.group(1)), 504)
        for m in re.finditer(r"[ls]dp w\d+, w\d+, \[x\d+, #(-?\d+)\]", src):
            self.assertLessEqual(int(m.group(1)), 252)
        nat = sum(sum(em.native_units.values()) for em in ems)
        units = sum(sum(em.units.values()) for em in ems)
        self.assertGreater(nat / units, 0.85)   # ~3 % of the zoo are reserved encodings (helper: interpreter refuses)

    def test_allocation_prefers_callee_saved_for_nonvolatile(self):
        rng = random.Random(9)
        fn_words = H.zoo_function(rng)
        path = funcs_file([BASE], BASE + 4 * len(fn_words))
        try:
            fns, ems, gmap, fmap, src = E.build(image(fn_words), path, [BASE], {}, {})
        finally:
            os.unlink(path)
        self.assertEqual(gmap[1], 19)
        for r, h in gmap.items():
            if r in E.ABI_VOLATILE_GPR:
                continue
            if h < 16:   # a nonvolatile register in a caller-saved host only once x19-x24 are all used
                self.assertEqual(len([x for x in gmap.values() if x >= 19]), 6)


class LeafTest(unittest.TestCase):
    def test_psq_function_saves_x30(self):
        # psq_l f1,0(r3),0,0 ; blr : the GQR slow path calls the helper with bl, so blr must not use a clobbered x30
        w = [(56 << 26) | (1 << 21) | (3 << 16), 0x4E800020]
        path = funcs_file([BASE], BASE + 8)
        try:
            fns, ems, gmap, fmap, src = E.build(image(w), path, [BASE], {}, {})
        finally:
            os.unlink(path)
        self.assertTrue(ems[0].nonleaf)
        self.assertIn("str x30, [sp, #-16]!", src)

    def test_integer_leaf_keeps_no_frame(self):
        w = [H._d(14, 3, 3, 1), 0x4E800020]
        path = funcs_file([BASE], BASE + 8)
        try:
            fns, ems, gmap, fmap, src = E.build(image(w), path, [BASE], {}, {})
        finally:
            os.unlink(path)
        self.assertFalse(ems[0].nonleaf)


class HarnessTest(unittest.TestCase):
    def test_tables(self):
        t = H.tables_h({"pcs": [0x100, 0x104], "ranges": [[0x100, 0x108]], "headers": {"x": [0x100]}})
        self.assertIn("#define N_PCS 2", t)
        self.assertIn("0x00000100u", t)
        self.assertIn("#define N_HEADERS 1", t)

    def test_zoo_kinds_decode_native(self):
        rng = random.Random(3)
        for kind in range(36):
            for w in H.zoo_function(rng, n=8, kind=kind)[:-1]:
                i = E.decode(0x02000100, w)
                self.assertNotEqual(i.op[:2], "op", "kind %d word %08x" % (kind, w))


class NxFlavourTest(unittest.TestCase):
    """nxa64s1: the NX tier flavour (real CPUContext layout, exits through nufn_exit, guest accesses in the fault
    table). The differential is fn_tier_test (C++); these are text-level checks."""

    LAYOUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "nWiiURuntime", "include", "runtime",
                          "fn_tier_layout.h")

    def build_nx(self, macho):
        rng = random.Random(21)
        words, entries, pc = [], [], BASE
        for k in range(30):
            fn = H.zoo_function(rng, kind=k % 38)
            entries.append(pc)
            words += fn + [0] * 4
            pc += 4 * (len(fn) + 4)
        path = funcs_file(entries, pc)
        E.set_flavour("nx", macho=macho, layout_path=self.LAYOUT)
        try:
            return entries, E.build(image(words), path, entries, {}, {}, harness=False)
        finally:
            E.set_flavour("harness")
            os.unlink(path)

    def test_layout_matches_header(self):
        lay = E.read_layout(self.LAYOUT)
        self.assertEqual(lay["gpr"], 0)
        self.assertEqual(lay["fpr"], 128)
        self.assertEqual(lay["pc"], 660)
        self.assertIn("crv", lay)
        self.assertIn("stack_limit", lay)

    def test_every_access_in_fault_table(self):
        for macho in (False, True):
            entries, (fns, ems, gmap, fmap, src) = self.build_nx(macho)
            labels = re.findall(r"^(L?\.?LM[0-9A-F]{8}_\d+):", src, re.M)
            rows = re.findall(r"^\s*\.(?:long|quad)\s+(L?\.?LM[0-9A-F]{8}_\d+)", src, re.M)
            self.assertGreater(len(labels), 50)
            self.assertEqual(sorted(labels), sorted(rows))
            self.assertNotRegex(src, r"\bx18\b|\bw18\b")
            self.assertNotIn("nxa_helper", src)   # the harness thunks are not linked into the NX tier
            for e in entries:
                self.assertIn("nufn_%08X:" % e, src)   # local to the tier object: no Mach-O underscore

    def test_exit_stubs_refund_budget(self):
        entries, (fns, ems, gmap, fmap, src) = self.build_nx(False)
        # every exit stub tail: w0 = pc, w1 = reason, then the shared exit; a budget check is followed by b.mi
        stubs = re.findall(r"movz w1, #(\d+)\n    b nufn_exit\n", src)
        self.assertTrue(stubs)
        self.assertTrue(all(int(r) < 16 for r in stubs))
        self.assertRegex(src, r"subs x27, x27, #\d+\n    b\.mi ")


if __name__ == "__main__":
    unittest.main()
