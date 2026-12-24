#!/usr/bin/env python3
"""fablefn stage P1: do devkitA64 GCC global register variables hold up as a build-wide pinned register file?

Needs an AArch64 macOS host with devkitA64 (the generated ELF code is position independent, so it is linked flat and
run natively; x18 is reserved for that run only). Synthetic code only.

  run    random call graphs that read / write pins (pins build) against the same program with the pins as struct
         fields (mem build): every seed must give the same final state. Controls that MUST differ: the runtime call
         without the saving thunk (x9-x15 clobbered) and newlib memcpy called directly.
  static real C++ sources compiled with -ffixed-<pins> and no global declarations must never mention a pinned
         register, including frames > 64 KiB. Known limits (KNOWN_LIMITS) are listed, not failed.
  lib    which pinnable registers the libraries behind implicit calls write.

Findings the flags encode: global register variables work in x9-x28 and d8-d15 with FN_FLAGS; -ffixed-dN must
not be used; a fn TU may call only fn functions and saving thunks.

usage: wiiu_fn_pins_probe.py --devkit $DEVKITPRO --work DIR [--seeds 200] [--ninja BUILD_DIR --sources a.cpp,b.cpp]
"""
import argparse
import collections
import os
import random
import re
import shlex
import subprocess
import sys

GUEST = [1, 3, 4, 5, 29, 30, 31, 0, 6, 7, 8, 9, 10, 11, 12]  # pinned guest GPRs, in pinning order
HOSTS = ["x22", "x23", "x24", "x25", "x26", "x27", "x28", "x9", "x10", "x11", "x12", "x13", "x14", "x15", "x8"]
# pin set -> (guest GPRs, FPRs). ctx x19, arena base x20, budget x21 are pinned in every set.
SETS = {"s7": (7, 0), "s14": (14, 8), "s15": (15, 8)}
COMMON = "-mcpu=cortex-a57+crypto -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti -std=gnu++20 -ffp-contract=off"

# Required on every TU that declares pin registers. GCC 16.1 without them moves a read of a global register past a
# call whose callee writes it (run_part's "no-ipa-flags" control; found with seeds 71 / s7 and 50 / s14).
FN_FLAGS = ["-fno-ipa-ra", "-fno-ipa-pure-const"]
IPA_REPRO = (("s7", 71), ("s14", 50))


def regs_of(pinset):
    ng, nf = SETS[pinset]
    return ["x19", "x20", "x21"] + HOSTS[:ng] + ["d%d" % (8 + i) for i in range(nf)]


def fixed_flags(pinset):
    """-ffixed for the general registers only. Never -ffixed-dN: GCC 16.1 then still allocates dN and does not even
    save it (run_static's "ffixed-d" control). The FP pins are reserved by their global declarations."""
    return ["-ffixed-%s" % r for r in regs_of(pinset) if r[0] == "x"]


# What no flag or declaration can keep GCC away from (reported, and a build rule instead of a failure):
# x8 = indirect result register of struct returns; x12 / x13 = stack adjustment of frames over 4 KiB
# (fn TUs need -Werror=frame-larger-than=4000).
KNOWN_LIMITS = {"x8", "x12", "x13"}


def declarations(pinset):
    """Only the global register declarations, for -include in front of any source."""
    out = ["#pragma once"]
    out += ['register unsigned long long nwfn_%s asm("%s");' % (r, r) for r in regs_of(pinset) if r[0] == "x"]
    out += ['register double nwfn_%s asm("%s");' % (r, r) for r in regs_of(pinset) if r[0] == "d"]
    return "\n".join(out) + "\n"


FFIXED_D = """extern long g();
long f(const long* p) { double x = p[8]; long d = g() - p[0]; return (long)((double)d / x) + p[1]; }
"""


def header(pinset, mode):
    """pins build: global register variables. mem build: the same names as fields of State (in x19 = st)."""
    ng, nf = SETS[pinset]
    out = ["#pragma once", "#include <stdint.h>",
           "struct State { uint64_t g[18]; double f[8]; uint64_t cpu[32]; uint8_t* mem; };"]
    if mode == "pins":
        out += ['register State* gctx asm("x19");', 'register uint8_t* gbase asm("x20");',
                'register int64_t gbudget asm("x21");']
        out += ['register uint64_t g%d asm("%s");' % (i, HOSTS[i]) for i in range(ng)]
        out += ['register double f%d asm("d%d");' % (i, 8 + i) for i in range(nf)]
        out += ["#define ST_PARAM State*", "#define ST_ARG nullptr", "#define ST gctx", "#define BASE gbase",
                "#define BUDGET gbudget"]
    else:
        out += ["#define ST_PARAM State* st", "#define ST_ARG st", "#define ST st", "#define BASE (st->mem)",
                "#define BUDGET (st->g[17])"]
        out += ["#define g%d (st->g[%d])" % (i, i) for i in range(ng)]
        out += ["#define f%d (st->f[%d])" % (i, i) for i in range(nf)]
    return "\n".join(out) + "\n"


def program(pinset, seed, nfuncs=24):
    """Random acyclic call graph. Every construct keeps the two builds equal by C semantics."""
    ng, nf = SETS[pinset]
    r = random.Random(seed)
    g = lambda: "g%d" % r.randrange(ng)
    fpr = lambda: "f%d" % r.randrange(nf)
    lines = ['#include "pins.h"', 'extern "C" uint64_t nufn_call_ext(uint64_t a, uint64_t b);']
    lines += ['extern "C" void fn%d(ST_PARAM);' % i for i in range(nfuncs)]
    lines += ["static __attribute__((noinline)) uint64_t peek(ST_PARAM) { return %s + %s; }" % (g(), g()),
              "static __attribute__((noinline)) void poke(ST_PARAM, uint64_t v) { %s ^= v; }" % g()]
    for i in range(nfuncs):
        body = []
        loc = ["l%d" % k for k in range(r.choice([2, 6, 14, 24]))]  # up to more live values than free registers
        body += ["uint64_t %s = %s + %d;" % (n, g(), r.randrange(1, 999)) for n in loc]
        body += ["double d0 = 1.5, d1 = (double)(uint32_t)%s;" % g()]
        calls = 0
        for _ in range(r.randrange(8, 28)):
            k = r.randrange(15)
            L = lambda: r.choice(loc)
            if k == 0:
                body.append("%s = %s + %s * %d;" % (g(), g(), L(), r.randrange(1, 9)))
            elif k == 1:
                body.append("%s ^= %s >> %d;" % (L(), g(), r.randrange(1, 17)))
            elif k == 2 and calls < 2 and i + 1 < nfuncs:
                body.append("fn%d(ST_ARG);" % r.randrange(i + 1, min(nfuncs, i + 6)))
                calls += 1
            elif k == 3:
                body.append("%s += nufn_call_ext(%s, %s);" % (L(), L(), g()))
            elif k == 4:
                body.append("%s = *(uint32_t*)(BASE + ((%s) & 0xffc)); *(uint32_t*)(BASE + ((%s) & 0xffc)) = %s;"
                            % (g(), g(), L(), g()))
            elif k == 5:
                body.append("if (%s & %d) { %s += %s; } else { %s = %s ^ %s; }" % (L(), 1 << r.randrange(5), g(), L(), g(), g(), L()))
            elif k == 6:
                body.append("for (unsigned k = 0; k < (%s & 3) + 1; ++k) { %s += k + %s; BUDGET -= 2; }" % (L(), g(), L()))
            elif k == 7:
                cases = "".join("case %d: %s += %d; break; " % (c, g(), r.randrange(99)) for c in range(8))
                body.append("switch (%s & 7) { %s}" % (L(), cases))
            elif k == 8:
                body.append("poke(ST_ARG, %s); %s += peek(ST_ARG);" % (L(), L()))
            elif k == 9 and nf:
                body.append("%s = %s * 0.5 + d%d + (double)(uint32_t)%s;" % (fpr(), fpr(), r.randrange(2), L()))
            elif k == 10 and nf:
                body.append("d%d += %s / 3.0; %s = (double)(float)(d0 - %s);" % (r.randrange(2), fpr(), fpr(), fpr()))
            elif k == 11 and calls < 2 and i + 2 < nfuncs:
                a, b = r.sample(range(i + 1, min(nfuncs, i + 6)), 2) if nfuncs - i > 3 else (i + 1, i + 2)
                body.append("{ void (*p)(ST_PARAM) = (%s & 1) ? fn%d : fn%d; p(ST_ARG); }" % (L(), a, b))
                calls += 1
            elif k == 12:
                body.append("%s = __builtin_bswap32((uint32_t)%s) + %s / (%s | 1);" % (g(), g(), L(), g()))
            elif k == 13:
                body.append("ST->cpu[%d] = %s; %s += ST->cpu[%d];" % (r.randrange(32), g(), L(), r.randrange(32)))
            else:
                body.append("%s += %s;" % (L(), L()))
        body.append("%s += %s;" % (g(), " + ".join(loc)))
        body.append("%s += (uint64_t)(uint32_t)d0 + (uint64_t)(uint32_t)d1;" % g())
        lines.append('extern "C" void fn%d(ST_PARAM) {\n    %s\n}' % (i, "\n    ".join(body)))
    return "\n".join(lines) + "\n"


# The "C++ runtime": built without -ffixed, so it uses x9-x15 / x19-x28 / d8-d15 as the ABI allows.
EXT = r"""
#include <stdint.h>
extern "C" uint64_t ext_body(uint64_t a, uint64_t b) {
    volatile uint64_t s[24];
    volatile double d[12];
    for (int i = 0; i < 24; ++i) s[i] = a * (i + 1) + b;
    for (int i = 0; i < 12; ++i) d[i] = (double)(uint32_t)s[i];
    uint64_t v[20]; double w[12];
    for (int i = 0; i < 20; ++i) v[i] = s[i];
    for (int i = 0; i < 12; ++i) w[i] = d[i];
    asm volatile("mov x9,#-1; mov x10,#-2; mov x11,#-3; mov x12,#-4; mov x13,#-5; mov x14,#-6; mov x15,#-7; mov x8,#-8"
                 ::: "x8", "x9", "x10", "x11", "x12", "x13", "x14", "x15");
    uint64_t acc = 0;
    for (int k = 0; k < 3; ++k) {
        for (int i = 0; i < 20; ++i) acc = acc * 31 + v[i];
        for (int i = 0; i < 12; ++i) acc += (uint64_t)(uint32_t)w[i];
        asm volatile("" : "+r"(acc));
    }
    return acc;
}
"""


def bridge_asm(pinset, thunk):
    ng, nf = SETS[pinset]
    s = [".section .text.entry,\"ax\"", ".global _start", "_start:", "bridge:"]  # x0 = State*
    s += ["sub sp, sp, #176", "stp x29, x30, [sp]", "stp x19, x20, [sp, #16]", "stp x21, x22, [sp, #32]",
          "stp x23, x24, [sp, #48]", "stp x25, x26, [sp, #64]", "stp x27, x28, [sp, #80]", "stp d8, d9, [sp, #96]",
          "stp d10, d11, [sp, #112]", "stp d12, d13, [sp, #128]", "stp d14, d15, [sp, #144]"]
    s += ["mov x19, x0", "ldr x20, [x19, #%d]" % (8 * (18 + 8 + 32)), "ldr x21, [x19, #136]"]
    s += ["ldr %s, [x19, #%d]" % (HOSTS[i], 8 * i) for i in range(ng)]
    s += ["ldr d%d, [x19, #%d]" % (8 + i, 8 * (18 + i)) for i in range(nf)]
    s += ["mov x0, x19", "bl fn0"]
    s += ["str %s, [x19, #%d]" % (HOSTS[i], 8 * i) for i in range(ng)]
    s += ["str d%d, [x19, #%d]" % (8 + i, 8 * (18 + i)) for i in range(nf)]
    s += ["str x21, [x19, #136]", "ldp x29, x30, [sp]", "ldp x19, x20, [sp, #16]", "ldp x21, x22, [sp, #32]",
          "ldp x23, x24, [sp, #48]", "ldp x25, x26, [sp, #64]", "ldp x27, x28, [sp, #80]", "ldp d8, d9, [sp, #96]",
          "ldp d10, d11, [sp, #112]", "ldp d12, d13, [sp, #128]", "ldp d14, d15, [sp, #144]", "add sp, sp, #176", "ret"]
    s += [".text", ".global nufn_call_ext", "nufn_call_ext:"]
    if thunk:
        s += ["stp x29, x30, [sp, #-80]!", "stp x8, x9, [sp, #16]", "stp x10, x11, [sp, #32]", "stp x12, x13, [sp, #48]",
              "stp x14, x15, [sp, #64]", "bl ext_body", "ldp x8, x9, [sp, #16]", "ldp x10, x11, [sp, #32]",
              "ldp x12, x13, [sp, #48]", "ldp x14, x15, [sp, #64]", "ldp x29, x30, [sp], #80", "ret"]
    else:
        s += ["b ext_body"]
    return "\n".join(s) + "\n"


HOST = r"""
#include <libkern/OSCacheControl.h>
#include <pthread.h>
#include <sys/mman.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct State { uint64_t g[18]; double f[8]; uint64_t cpu[32]; uint8_t* mem; };
int main(int argc, char** argv) {
    FILE* f = fopen(argv[1], "rb");
    size_t size = 4u << 20;
    void* code = mmap(0, size, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANON | MAP_JIT, -1, 0);
    if (!f || code == MAP_FAILED) return 2;
    static char buf[1 << 20];
    size_t n = fread(buf, 1, sizeof buf, f);
    pthread_jit_write_protect_np(0); memcpy(code, buf, n); pthread_jit_write_protect_np(1);
    sys_icache_invalidate(code, n);
    uint64_t hash = 1469598103934665603ull;
    static uint8_t mem[8192];
    for (int input = 0; input < 16; ++input) {
        State s; memset(&s, 0, sizeof s); srand(input * 77 + 1);
        for (int i = 0; i < 17; ++i) s.g[i] = ((uint64_t)rand() << 20) ^ rand();
        for (int i = 0; i < 8; ++i) s.f[i] = rand() % 100000 / 7.0;
        for (int i = 0; i < 8192; ++i) mem[i] = rand();
        s.mem = mem; s.g[17] = 1u << 20;
        ((void (*)(State*))code)(&s);
        const uint8_t* p = (const uint8_t*)&s;
        for (size_t i = 0; i < offsetof(State, mem); ++i) hash = (hash ^ p[i]) * 1099511628211ull;
        for (int i = 0; i < 8192; ++i) hash = (hash ^ mem[i]) * 1099511628211ull;
    }
    printf("%016llx\n", (unsigned long long)hash);
    return 0;
}
"""

LD = "SECTIONS { . = 0; .text : { *(.text.entry) *(.text*) } .rodata : { *(.rodata*) } .data : { *(.data*) *(.bss*) *(COMMON) } }\n"


class Tools:
    def __init__(self, devkit, work):
        self.dk = os.path.join(devkit, "devkitA64")
        self.work = work
        os.makedirs(work, exist_ok=True)

    def bin(self, name):
        return os.path.join(self.dk, "bin", "aarch64-none-elf-" + name)

    def run(self, cmd, **kw):
        p = subprocess.run(cmd, capture_output=True, text=True, **kw)
        if p.returncode:
            raise RuntimeError("%s\n%s" % (" ".join(cmd)[:400], p.stderr[-3000:]))
        return p.stdout

    def write(self, name, text):
        path = os.path.join(self.work, name)
        with open(path, "w") as f:
            f.write(text)
        return path


def build_blob(t, pinset, mode, seed, opt, thunk=True, memcpy=False, flags=FN_FLAGS):
    t.write("pins.h", header(pinset, mode))
    src = program(pinset, seed)
    if memcpy:  # negative control: a libcall between pin uses, as the compiler would insert it
        src = '#include <string.h>\n' + src.replace('extern "C" void fn0(ST_PARAM) {',
                                                     'extern "C" void fn0(ST_PARAM) {\n    { volatile size_t n = 700;'
                                                     ' memcpy(BASE + 4096, BASE, n); }')
    fn = t.write("fn.cpp", src)
    objs = [os.path.join(t.work, o) for o in ("bridge.o", "fn.o", "ext.o")]
    fixed = fixed_flags(pinset) if mode == "pins" else ["-ffixed-x19"]
    t.run([t.bin("g++"), *COMMON.split(), "-" + opt, "-ffixed-x18", "-fno-pic", "-fno-builtin-memcpy", "-w", *fixed, *flags,
           "-c", fn, "-o", objs[1]])
    t.run([t.bin("g++"), *COMMON.split(), "-O2", "-ffixed-x18", "-fno-pic", "-w", "-c", t.write("ext.cpp", EXT), "-o", objs[2]])
    bridge = bridge_asm(pinset, thunk)
    if mode == "mem":  # st->g / st->f are the live state: the bridge must not copy over them
        bridge = re.sub(r"(?m)^(ldr|str) (x(8|9|1[0-5]|2[2-8])|d\d+), \[x19, #\d+\]\n", "", bridge)
        bridge = re.sub(r"(?m)^str x21, \[x19, #136\]\n", "", bridge)
    t.run([t.bin("gcc"), "-c", t.write("bridge.s", bridge), "-o", objs[0]])
    elf, blob = os.path.join(t.work, "a.elf"), os.path.join(t.work, "a.bin")
    libs = []
    if memcpy:
        libs = [t.run([t.bin("g++"), "-mcpu=cortex-a57+crypto", "-print-file-name=libc.a"]).strip()]
    t.run([t.bin("ld"), "-T", t.write("a.ld", LD), *objs, *libs, "-o", elf])
    t.run([t.bin("objcopy"), "-O", "binary", elf, blob])
    return blob


def run_part(t, seeds):
    host = os.path.join(t.work, "host")
    t.run(["clang", "-O1", "-x", "c++", t.write("host.cpp", "#include <stddef.h>\n" + HOST), "-o", host])
    bad = 0
    for pinset in SETS:
        for opt in ("Os", "O2"):
            same = 0
            for seed in range(seeds):
                out = [t.run([host, build_blob(t, pinset, m, seed, opt)], timeout=60) for m in ("mem", "pins")]
                same += out[0] == out[1]
            bad += seeds - same
            print("run %-4s -%s: %d/%d seeds equal (16 inputs each)" % (pinset, opt, same, seeds))
    repro = 0
    for pinset, seed in IPA_REPRO:
        ref = t.run([host, build_blob(t, pinset, "mem", seed, "Os")])
        repro += t.run([host, build_blob(t, pinset, "pins", seed, "Os", flags=[])]) != ref
    print("control no-ipa-flags : %d/%d known seeds differ without %s" % (repro, len(IPA_REPRO), " ".join(FN_FLAGS)))
    for name, kw in (("no-thunk", {"thunk": False}), ("direct-memcpy", {"memcpy": True})):
        differ = 0
        for seed in range(20):
            ref = t.run([host, build_blob(t, "s15", "mem", seed, "Os", **{k: v for k, v in kw.items() if k == "memcpy"})])
            p = subprocess.run([host, build_blob(t, "s15", "pins", seed, "Os", **kw)], capture_output=True, text=True, timeout=60)
            differ += p.returncode != 0 or p.stdout != ref
        print("control %-13s: %d/20 seeds differ (must be > 0)" % (name, differ))
        bad += differ == 0
    return bad


def mention_regex(regs):
    pats = []
    for r in regs:
        n = r[1:]
        pats.append(r"\b[xw]%s\b" % n if r[0] == "x" else r"\b[bhsdqv]%s\b" % n)
    return re.compile("|".join(pats))


def mentions(objdump_text, regs):
    """Instructions that name a pinned register: {function: [lines]}. Symbol annotations and comments are cut."""
    rx, out, fn = mention_regex(regs), collections.defaultdict(list), "?"
    for line in objdump_text.splitlines():
        m = re.match(r"^[0-9a-f]+ <(.*)>:$", line)
        if m:
            fn = m.group(1)
            continue
        m = re.match(r"^\s*[0-9a-f]+:\t[0-9a-f]{8} \t(.*)$", line)
        if not m:
            continue
        ins = m.group(1).split("//")[0].split("<")[0].strip()
        # a branch's last operand is a code address: "cbz x0, b8" does not name v8
        ins = re.sub(r"^(b|bl|b\.\w+)\s+[0-9a-f]+$|^((?:cbn?z|tbn?z)\s.*),\s*[0-9a-f]+$", lambda m: m.group(1) or m.group(2), ins)
        parts = ins.split(None, 1)
        if len(parts) == 2 and not parts[0].startswith(".") and rx.search(re.sub(r"0x[0-9a-f]+", "", parts[1])):
            out[fn].append(ins)
    return out


BIG = r"""
#include <stdint.h>
#include <string.h>
extern void sink(void*, int);
extern __thread int tls_v;
__int128 wide(__int128 a, __int128 b) { return a / b; }
long big(long a) { char f[70000]; sink(f, sizeof f); return a + f[a & 65535] + tls_v; }
long huge(long a) { char f[5 << 20]; sink(f, 1); return a + f[a]; }
long vla(int n) { char v[n]; sink(v, n); char w[9000]; sink(w, 1); return v[n / 2] + w[5]; }
struct S { char b[4096]; }; void copy(S* d, const S* s) { *d = *s; S t; memset(&t, 0, sizeof t); sink(&t, 1); }
"""


def static_part(t, ninja_dir, sources):
    bad = 0
    cmds = {}
    if ninja_dir:
        for line in t.run(["ninja", "-C", ninja_dir, "-t", "commands"]).splitlines():
            for s in sources:
                if line.endswith("/" + s) and " -c " in line:
                    cmds[s] = line
        cmds = {k: v.split(" && ")[-1] for k, v in cmds.items()}
    big = t.write("big.cpp", BIG)
    obj = os.path.join(t.work, "s.o")
    t.run([t.bin("g++"), *COMMON.split(), "-Os", "-ffixed-d15", "-c", t.write("fd.cpp", FFIXED_D), "-o", obj])
    used = mentions(t.run([t.bin("objdump"), "-d", obj]), ["d15"])
    print("control ffixed-d    : d15 %s despite -ffixed-d15" % ("still used" if used else "not used"))
    # call_pinned / pin::enter pass the block tier's preserve_none arguments in x20..x28: expected, not counted
    by_design = ("call_pinned", "pin::enter")
    for pinset in ("s14", "s15"):
        regs = regs_of(pinset)
        jobs = [("big.cpp(+stack protector/clash)", [t.bin("g++"), *COMMON.split(), "-Os", "-mtp=soft", "-fPIC", "-fstack-clash-protection",
                                  "-fstack-protector-all", "-w", "-c", big]),
                ("big.cpp", [t.bin("g++"), *COMMON.split(), "-Os", "-mtp=soft", "-fPIC", "-w", "-c", big])]
        for name, line in sorted(cmds.items()):
            argv = shlex.split(line)
            out = argv.index("-o")
            del argv[out:out + 2]
            jobs.append((name, argv))
        total = 0
        decl = t.write("decl_%s.h" % pinset, declarations(pinset))
        for name, argv in jobs:
            try:
                t.run(argv + ["-include", decl] + fixed_flags(pinset) + FN_FLAGS + ["-o", obj], cwd=ninja_dir if name in cmds else t.work)
            except RuntimeError as e:
                print("static %s %s: COMPILE FAILED %s" % (pinset, name, str(e)[-600:]))
                bad += 1
                continue
            text = t.run([t.bin("objdump"), "-d", "-C", obj])
            n = len(re.findall(r"(?m)^\s*[0-9a-f]+:\t", text))
            total += n
            hit = {f: v for f, v in mentions(text, regs).items() if not any(d in f for d in by_design)}
            per = collections.Counter(r for v in hit.values() for i in v for r in regs if mention_regex([r]).search(i))
            bad += bool(set(per) - KNOWN_LIMITS)
            print("static %s %-34s %7d insns, %d pinned-register mentions %s%s" % (
                pinset, name, n, sum(map(len, hit.values())), dict(per) if per else "",
                "".join("\n      %s: %s" % (f[:90], v[:3]) for f, v in list(hit.items())[:3])))
        print("static %s total %d instructions" % (pinset, total))
    return bad


def lib_part(t):
    libc = t.run([t.bin("g++"), "-mcpu=cortex-a57+crypto", "-fPIC", "-print-file-name=libc.a"]).strip()
    libgcc = t.run([t.bin("g++"), "-mcpu=cortex-a57+crypto", "-fPIC", "-print-libgcc-file-name"]).strip()
    libnx = os.path.join(os.path.dirname(t.dk), "libnx", "lib", "libnx.a")
    regs = regs_of("s15")
    for lib, syms in ((libc, ["memcpy", "memmove", "memset"]), (libnx, ["__aarch64_read_tp"]), (libgcc, ["__divti3"])):
        text = t.run([t.bin("objdump"), "-d", lib])
        hit = mentions(text, regs)
        for s in syms:
            used = sorted({r for r in regs for i in hit.get(s, []) if mention_regex([r]).search(i)}, key=lambda r: int(r[1:]))
            print("lib %-18s pinnable registers used: %s" % (s, " ".join(used) or "none"))


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--devkit", default=os.environ.get("DEVKITPRO"))
    ap.add_argument("--work", required=True)
    ap.add_argument("--seeds", type=int, default=100)
    ap.add_argument("--ninja", help="configured NX build dir whose compile commands --sources are rebuilt from")
    ap.add_argument("--sources", default="")
    ap.add_argument("--parts", default="run,static,lib")
    a = ap.parse_args(argv)
    t = Tools(a.devkit, os.path.abspath(a.work))
    print(t.run([t.bin("g++"), "--version"]).splitlines()[0])
    bad = 0
    if "run" in a.parts:
        bad += run_part(t, a.seeds)
    if "static" in a.parts:
        bad += static_part(t, a.ninja, [s for s in a.sources.split(",") if s])
    if "lib" in a.parts:
        lib_part(t)
    print("RESULT %s" % ("PASS" if not bad else "FAIL(%d)" % bad))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
