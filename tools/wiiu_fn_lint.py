#!/usr/bin/env python3
"""nxa64s1: build gate for the direct-A64 function tier object (tools/wiiu_a64_emit.py --flavour nx).

Checks the assembled object, not the generator:
  * external symbols: only the runtime's C entries (nufn_helper_c, nufn_ext_c) are undefined;
  * pinned registers: no instruction names x18/w18 (platform register on Horizon/Apple) and none writes the
    pinned context / arena base (x29 / x28) except the tier's own entry and exit runtime (nufn_enter,
    nufn_exit*, nufn_unwind, nufn_discard_lr, nufn_helper*, nufn_ext*);
  * no forbidden forms: svc / hvc / smc / brk / hlt / msr (except fpcr), and no blr outside the runtime part;
  * fault table: one nwii_extab row per guest access label in the .S (LM... labels).

Usage: wiiu_fn_lint.py --obj fn.o --asm fn.S [--objdump aarch64-none-elf-objdump] [--nm aarch64-none-elf-nm]
Exit 0 = clean, 1 = findings (printed).
"""
import argparse
import re
import subprocess
import sys

ALLOWED_UNDEF = {"nufn_helper_c", "nufn_ext_c"}
RUNTIME_PREFIX = ("nufn_enter", "nufn_exit", "nufn_unwind", "nufn_discard_lr", "nufn_helper", "nufn_ext")
FORBIDDEN = re.compile(r"^(svc|hvc|smc|brk|hlt)\b")
WRITES = re.compile(r"^(?!st|cmp|cmn|tst|cb|tb|b\b|b\.|bl\b|ret|prfm)\w+\s+([xw])(28|29)\b")


def run(cmd):
    return subprocess.run(cmd, check=True, capture_output=True, text=True).stdout


def lint(obj, asm, objdump, nm):
    findings = []
    undef = set()
    for line in run([nm, "-u", obj]).splitlines():
        name = line.split()[-1] if line.split() else ""
        if name:
            undef.add(name.lstrip("_"))
    for name in sorted(undef - ALLOWED_UNDEF):
        findings.append("undefined external symbol %s" % name)
    func = None
    in_runtime = False
    n_insn = 0
    for line in run([objdump, "-d", "--no-show-raw-insn", obj]).splitlines():
        m = re.match(r"^[0-9a-f]+ <(.+)>:$", line)
        if m:
            func = m.group(1).lstrip("_")
            in_runtime = func.startswith(RUNTIME_PREFIX) and not re.match(r"nufn_[0-9A-F]{8}$", func)
            continue
        m = re.match(r"^\s*[0-9a-f]+:\s+(?:[0-9a-f]{8}\s+)?(.*)$", line)
        if not m or func is None:
            continue
        text = m.group(1).split("//")[0].split(";")[0].strip()
        if not text or text.startswith("."):
            continue
        n_insn += 1
        if re.search(r"\b[xw]18\b", text):
            findings.append("%s: uses x18: %s" % (func, text))
        if FORBIDDEN.match(text):
            findings.append("%s: forbidden instruction: %s" % (func, text))
        if text.startswith("msr") and "fpcr" not in text and "fpsr" not in text:
            findings.append("%s: system register write: %s" % (func, text))
        if not in_runtime:
            if re.match(r"^blr\b", text):
                findings.append("%s: indirect call outside the runtime: %s" % (func, text))
            if WRITES.match(text) or re.match(r"^ld\w*\s+[xw](28|29)\b", text) or \
                    re.match(r"^ldp\s+[xw]\d+,\s*[xw](28|29)\b", text):
                findings.append("%s: writes a pinned register: %s" % (func, text))
    labels = len(re.findall(r"^L?\.?LM[0-9A-F]{8}_\d+:", open(asm).read(), re.M))
    sec = None
    for line in run([objdump, "-h", obj]).splitlines():
        parts = line.split()
        if len(parts) >= 3 and parts[1] in ("nwii_extab", "__nwii_extab"):
            sec = int(parts[2], 16)
    if sec is None:
        findings.append("no nwii_extab section")
    else:
        row = 16 if "__nwii_extab" in run([objdump, "-h", obj]) else 8
        if sec // row != labels:
            findings.append("nwii_extab rows %d != guest access labels %d" % (sec // row, labels))
    return findings, n_insn, labels


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--obj", required=True)
    ap.add_argument("--asm", required=True)
    ap.add_argument("--objdump", default="objdump")
    ap.add_argument("--nm", default="nm")
    a = ap.parse_args(argv)
    findings, n_insn, labels = lint(a.obj, a.asm, a.objdump, a.nm)
    for f in findings[:50]:
        print("FNLINT: " + f)
    print("fnlint: %d instructions, %d guest accesses, %d findings" % (n_insn, labels, len(findings)))
    return 1 if findings else 0


if __name__ == "__main__":
    sys.exit(main())
