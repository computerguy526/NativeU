#!/usr/bin/env python3
"""nxa64s1: wiiu_fn_lint.py must pass a clean tier object and flag each rule on a seeded bad one."""
import os
import shutil
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wiiu_fn_lint as L  # noqa: E402

CLEAN = """    .text
    .global nufn_02000100
nufn_02000100:
LM02000100_1:
    ldr w0, [x28, #0]
    add w3, w3, #1
    bl _nufn_helper_c
    ret
    .section __DATA,__nwii_extab
    .p2align 3
    .quad LM02000100_1, nufn_02000100
"""

BAD = """    .text
    .global nufn_02000200
nufn_02000200:
LM02000200_1:
    ldr w0, [x28, #0]
LM02000200_2:
    ldr w1, [x28, #4]
    mov x18, x0
    blr x1
    mov x29, x0
    svc #0
    bl _memcpy
    ret
    .section __DATA,__nwii_extab
    .p2align 3
    .quad LM02000200_1, nufn_02000200
"""


@unittest.skipUnless(sys.platform == "darwin" and shutil.which("clang") and shutil.which("objdump"),
                     "needs clang + objdump (macOS arm64 host)")
class LintTest(unittest.TestCase):
    def lint(self, src):
        d = tempfile.mkdtemp()
        try:
            s, o = os.path.join(d, "t.S"), os.path.join(d, "t.o")
            open(s, "w").write(src)
            subprocess.run(["clang", "-c", "-arch", "arm64", s, "-o", o], check=True, capture_output=True)
            return L.lint(o, s, "objdump", "nm")[0]
        finally:
            shutil.rmtree(d)

    def test_clean(self):
        self.assertEqual(self.lint(CLEAN), [])

    def test_bad(self):
        f = "\n".join(self.lint(BAD))
        for needle in ("memcpy", "x18", "indirect call", "pinned register", "forbidden", "extab rows 1 != guest "
                       "access labels 2"):
            self.assertIn(needle, f)


if __name__ == "__main__":
    unittest.main()
