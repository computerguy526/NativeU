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

    def test_tables_sort_entries(self):
        t = H.tables_h({"pcs": [0x100], "ranges": [[0x200, 0x208], [0x100, 0x108]], "headers": {}})
        self.assertIn("ENTRIES[] = {0x00000100u,0x00000200u}", t)

    def test_helper_stores_destination_fpr(self):
        # mffs f13 writes one lane (helper form): the old f13 must be in ctx before the two-lane reload
        mffs = (63 << 26) | (13 << 21) | (583 << 1)
        fadd = H._af(63, 13, 13, 13, 0, 21)   # keeps f13 in the map
        src = E.build(image([fadd, mffs, 0x4E800020]), funcs_file([BASE], BASE + 12), [BASE], {}, {})[4]
        head = src.split("bl nxa_helper_f")[0]
        self.assertRegex(head, r"str q\d+, \[x29, #%d\]" % (E.CTX["fpr"] + 16 * 13))

    def test_zoo_kinds_decode_native(self):
        rng = random.Random(3)
        for kind in range(H.ZOO_CLASSES):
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


# ---- nxa64fp: native fsel / fctiw(z) / frsqrte / stfiwx
def ref_rsqrt_bits(b):
    """Python port of approximate_rsqrt (nWiiURuntime ppc_semantics_inl.h) on raw bits, positive normals only."""
    m, e = b & ((1 << 52) - 1), b & (0x7FF << 52)
    lsb = e & (1 << 52)
    e = ((0x3FF << 52) - ((e - (0x3FE << 52)) // 2)) & (0x7FF << 52)   # even multiple: // == C division
    idx = (lsb | m) >> 37
    base, dec = E.FRSQRTE_TAB[idx // 2048]
    return e | ((base + dec * (idx % 2048)) << 26)


def a64_rsqrt_bits(b):
    """the integer steps e_frsqrte emits, in Python."""
    x1 = b >> 52
    ent = ((b >> 48) & 15) | ((x1 & 1) << 4)
    base, dec = E.FRSQRTE_TAB[ent]
    x2 = base + dec * ((b >> 37) & 0x7FF)
    return ((((0xBFC - x1) >> 1) << 52) | ((x2 << 26) & ((1 << 64) - 1))) & ((1 << 64) - 1)


def ref_fctiw(v, rn):
    import math
    if math.isnan(v) or math.isinf(v):
        return 0x80000000
    if rn == 0:
        lo = math.floor(v)
        fr = v - lo
        r = lo if fr < 0.5 else lo + 1 if (fr > 0.5 or math.fmod(lo, 2.0) != 0) else lo
    else:
        r = (math.trunc, math.ceil, math.floor)[rn - 1](v)
    return (int(r) & 0xFFFFFFFF) if -2147483648.0 <= r < 2147483648.0 else 0x80000000


def a64_fctiw(v, rn):
    import math
    if math.isnan(v):
        return 0x80000000                       # fcmp vs -> w1
    if math.isinf(v):
        x = (1 << 63) - 1 if v > 0 else -(1 << 63)
    else:
        r = {0: round(v), 1: math.trunc(v), 2: math.ceil(v), 3: math.floor(v)}[rn]   # round() = half-even = frintn
        x = max(-(1 << 63), min((1 << 63) - 1, int(r)))                             # fcvtzs x saturates
    return (x & 0xFFFFFFFF) if -(1 << 31) <= x < (1 << 31) else 0x80000000


class FpFormsTest(unittest.TestCase):
    def test_forms_native(self):
        for w, op in ((H._af(63, 1, 2, 3, 4, 23), "fsel"), (H._x(15, 1, 0, 2, 0, op=63), "fctiwz"),
                      (H._x(14, 1, 0, 2, 0, op=63), "fctiw"),
                      (H._x(26, 1, 0, 2, 0, op=63), "frsqrte"), (H._x(983, 1, 3, 4), "stfiwx")):
            i = E.decode(BASE, w)
            self.assertEqual(i.op, op)
            self.assertTrue(i.native, "%s %08x" % (op, w))
        for w in (H._x(15, 1, 0, 2, 1, op=63), H._af(63, 1, 2, 3, 4, 23) | 1, H._x(26, 1, 0, 2, 1, op=63)):
            self.assertFalse(E.decode(BASE, w).native)   # Rc=1: the runtime executor stops on it, helper
        st = E.decode(BASE, H._x(983, 1, 0, 4))
        self.assertEqual((st.mem, st.gr, st.fr, st.f["size"]), ("store", [4], [1], 4))

    def test_table_matches_runtime_and_host(self):
        here = os.path.dirname(os.path.abspath(__file__))
        with open(os.path.join(here, "..", "nWiiURuntime", "include", "runtime", "ppc_semantics_inl.h")) as fh:
            hdr = fh.read()
        body = hdr.split("kFrsqrteTable{{")[1].split("}};")[0]
        rt = [(int(a, 16), -int(b, 16)) for a, b in re.findall(r"\{(0x[0-9a-f]+), -(0x[0-9a-f]+)\}", body)]
        self.assertEqual(rt, list(E.FRSQRTE_TAB))
        with open(os.path.join(here, "wiiu_a64_host.c")) as fh:
            host = fh.read().split("kFrsqrteTable[32] = {")[1].split("};")[0]
        hs = [(int(a, 16), -int(b, 16)) for a, b in re.findall(r"\{(0x[0-9a-f]+), -(0x[0-9a-f]+)\}", host)]
        self.assertEqual(hs, list(E.FRSQRTE_TAB))

    def test_rsqrt_integer_path_equals_reference(self):
        rng = random.Random(7)
        vals = [struct.unpack(">Q", struct.pack(">d", v))[0] for v in (1.0, 2.0, 0.25, 3.0, 1e300, 1e-300, 1.17549435e-38)]
        vals += [(rng.randrange(1, 0x7FF) << 52) | rng.getrandbits(52) for _ in range(20000)]
        vals += [(e << 52) | m for e in (1, 2, 0x3FE, 0x3FF, 0x7FD, 0x7FE) for m in (0, (1 << 52) - 1, 1 << 37, 0x7FF << 37)]
        for b in vals:
            self.assertEqual(a64_rsqrt_bits(b), ref_rsqrt_bits(b), hex(b))

    def test_fctiw_saturation_model(self):
        inf, nan = float("inf"), float("nan")
        edge = [0.0, -0.0, 0.5, 1.5, 2.5, -0.5, -1.5, -2.5, 2147483647.0, 2147483647.5, 2147483648.0, -2147483648.0,
                -2147483648.5, -2147483649.0, 4294967296.0, 1e300, -1e300, 5e-324, inf, -inf, nan, 9.3e18, -9.3e18]
        rng = random.Random(3)
        edge += [rng.uniform(-3e9, 3e9) for _ in range(5000)]
        for v in edge:
            for rn in range(4):
                self.assertEqual(a64_fctiw(v, rn), ref_fctiw(v, rn), (v, rn))

    def _emit(self, words):
        n = len(words) * 4 + 4
        return E.build(image(words + [0x4E800020]), funcs_file([BASE], BASE + n), [BASE], {}, {})[4]

    def test_fsel_and_fctiwz_inline(self):
        src = self._emit([H._af(63, 1, 2, 3, 4, 23), H._x(15, 5, 0, 1, 0, op=63)])
        body = src.split("nxa_enter:")[0]
        self.assertIn("fcsel d16,", body)
        self.assertIn(", ge", body)
        self.assertIn("fcvtzs x0,", body)
        self.assertNotIn("bl nxa_helper", body)
        self.assertNotIn("str x30", body)       # leaf: no helper path

    def test_frsqrte_cold_path(self):
        cmpw = H._d(11, 0, 3, 0)                  # cmpwi r3,0 (CR0 cached in x17 across frsqrte)
        beq = (16 << 26) | (12 << 21) | (2 << 16) | 8
        src = self._emit([cmpw, H._x(26, 1, 0, 2, 0, op=63), beq, H._d(14, 3, 0, 1)])
        body = src.split("nxa_enter:")[0]
        self.assertIn("str x30, [sp, #-16]!", body)
        self.assertIn("adrp x16, nxa_frsqrte_tab", body)
        cold = body.split("b.hs ")[1]
        self.assertIn("str x17, [sp, #-16]!", cold)
        self.assertIn("ldr x17, [sp], #16", cold)
        self.assertRegex(cold, r"str q\d+, \[x29, #%d\]" % (E.CTX["fpr"] + 16 * 1))   # fD stored before reload
        self.assertIn("nxa_frsqrte_tab:", src)

    def test_stfiwx_store(self):
        body = self._emit([H._x(983, 1, 3, 4)]).split("nxa_enter:")[0]
        self.assertRegex(body, r"fmov w2, s\d+")
        self.assertIn("rev w2, w2", body)
        self.assertRegex(body, r"str w2, \[x28, w\d+, uxtw\]")


class LazyCrTest(unittest.TestCase):
    """nxa64cr: CR fields stay in x17 inside the function and are stored at exits / calls / returns only."""
    CMPW0 = H._d(11, 0, 3, 0)                                   # cmpwi r3,0
    CRV0 = "str x17, [x29, #%d]" % E.CTX["crv"]

    def _emit(self, words):
        n = len(words) * 4
        return E.build(image(words), funcs_file([BASE], BASE + n), [BASE], {}, {})[4].split("nxa_enter:")[0]

    def _loop(self):
        # cmpwi r3,0 ; beq out ; loop: addi r3,r3,-1 ; cmpwi r3,0 ; bne loop ; out: blr
        return [self.CMPW0, (16 << 26) | (12 << 21) | (2 << 16) | 16, H._d(14, 3, 3, -1), self.CMPW0,
                (16 << 26) | (4 << 21) | (2 << 16) | ((-8) & 0xFFFC), 0x4E800020]

    def test_loop_compare_not_stored_per_iteration(self):
        src = self._emit(self._loop())
        loop = src.split(".B%08X_%08X:" % (BASE, BASE + 8))[1].split(".B%08X_%08X:" % (BASE, BASE + 20))[0]
        self.assertIn("subs x27, x27, #1", loop)
        self.assertNotIn("str x17", loop)
        # stored at the return (in line) and in the loop header's budget stub (out of line)
        self.assertGreaterEqual(src.count(self.CRV0), 2)
        self.assertIn("strb wzr, [x29, #%d]" % E.CTX["crso"], src)

    def test_budget_stub_stores_pending_field(self):
        src = self._emit(self._loop())
        try:
            E.MUTATE = "crbudget"          # negative control: the budget exit drops the live field
            bad = self._emit(self._loop())
        finally:
            E.MUTATE = ""
        self.assertEqual(src.count(self.CRV0) - bad.count(self.CRV0), 1)

    def test_helper_and_return_store_first(self):
        # cmpwi r3,0 ; mfcr r5 (helper, reads every field) ; blr
        src = self._emit([self.CMPW0, H._x(19, 5, 0, 0), 0x4E800020])
        self.assertLess(src.index(self.CRV0), src.index("bl nxa_helper"))

    def test_other_field_read_keeps_pending(self):
        # cmpwi cr0,r3,0 ; beq cr1,+8 ; blr ; blr : cr1 is read from the context into x16, cr0 stays in x17
        src = self._emit([self.CMPW0, (16 << 26) | (12 << 21) | (6 << 16) | 8, 0x4E800020, 0x4E800020])
        self.assertIn("ldr x16, [x29, #%d]" % (E.CTX["crv"] + 8), src)
        self.assertNotIn("ldr x17, [x29", src)

    def test_switching_live_fields_stores_the_old_one(self):
        # cmpwi cr0,r3,0 ; cmpwi cr1,r4,0 ; beq cr0 ; ... : cr0 is still read after cr1 takes x17
        w = [self.CMPW0, H._d(11, 4, 4, 0), (16 << 26) | (12 << 21) | (2 << 16) | 8, 0x4E800020, 0x4E800020]
        src = self._emit(w)
        first = src.split("sxtw x17, w")[2]       # after the second compare's sxtw: cr0 already stored
        self.assertIn(self.CRV0, src.split("sxtw x17, w")[1])
        self.assertIn("ldr x16, [x29, #%d]" % E.CTX["crv"], first)

    def test_fixpoint_merges(self):
        # a diamond whose arms do not touch CR hands the same pending field to the join: one in-line store (blr)
        w = [self.CMPW0, (16 << 26) | (12 << 21) | (2 << 16) | 12, H._d(14, 4, 4, 1), H._d(14, 5, 5, 1),
             0x4E800020]
        src = self._emit(w)
        body = src.split("ret")[0]
        self.assertEqual(body.count(self.CRV0), 1)

    def test_edge_store_hands_over_nothing(self):
        # cmplwi cr6,r13,4 ; beq cr0,L ; mfcr r5 ; L: blr. The edge into L stores cr6, then the branch reloads cr0
        # into x17: the fall-through block must not take x17 for cr6 again (zoo bug, 12-24)
        w = [(10 << 26) | (24 << 21) | (13 << 16) | 4, (16 << 26) | (12 << 21) | (2 << 16) | 8, H._x(19, 5, 0, 0),
             0x4E800020]
        src = self._emit(w)
        self.assertEqual(src.split("ret")[0].count("str x17, [x29, #%d]" % (E.CTX["crv"] + 48)), 1)
        self.assertIn("ldr x17, [x29, #%d]" % E.CTX["crv"], src)


if __name__ == "__main__":
    unittest.main()
