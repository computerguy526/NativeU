#!/usr/bin/env python3
"""fablefn stage P2/P3: hand-build the function form of a few real functions from an NX export and count it.

The block bodies of the export (pinned + fault-access flavour) are pasted as labels of one function over a view whose
pinned guest registers are GCC global registers (wiiu_fn_pins_probe.SETS); everything else stays a context slot (no C
locals, no write-through cache: the count is an upper bound for the design). Calls are `bl` + return check, imports and
indirect calls go to external stubs. The baseline is the same blocks as they are in the export. Both are compiled with
devkitA64 and walked the same way: cheapest path from a block to the next one (fn: a block label or ret; blocks: the
chain tail, else ret). Output is compile-only, nothing runs. The generated TUs hold game code: keep them in --work.

usage: wiiu_fn_proto.py --devkit $DEVKITPRO --export DIR --include DIR[,DIR] --counts hot_pcs.txt
                        --functions 02BD7CCC:02BD7DD4,... --work DIR [--sets s7,s15]
"""
import argparse
import collections
import glob
import heapq
import os
import re
import sys

import wiiu_fn_pins_probe as pins

FLAGS = ("-mcpu=cortex-a57+crypto -mtp=soft -ftls-model=local-exec -ffunction-sections -fdata-sections -D__SWITCH__ "
         "-Os -DNDEBUG -std=gnu++20 -fPIC -Wno-psabi")
HEAD = re.compile(r'^extern "C" (?:NWII_\w+ )*?NWII_PIN_CC void (?:nwii_t\d_)?recomp_([0-9A-F]{8})_p\(NWII_PIN_PARAMS\) \{', re.M)
INCLUDES = ["runtime/executor.h", "runtime/patch_guard.h", "runtime/pinned_args.h", "runtime/fault_access.h",
            "runtime/cpu_context.h", "runtime/memory.h", "runtime/ppc_semantics.h", "runtime/ppc_nopc.h",
            "runtime/batch_accounting.h", "runtime/block_chain.h"]


def read_blocks(export, ranges):
    """{pc: whole function text} of every pinned-form block inside `ranges`."""
    out = {}
    for path in sorted(glob.glob(os.path.join(export, "block_*.cpp"))):
        text = open(path).read()
        for m in HEAD.finditer(text):
            pc = int(m.group(1), 16)
            if any(a <= pc < b for a, b in ranges):
                body = text[m.end():text.index("\n}\n", m.start()) + 3]
                # hot-tier bodies (nwii_t1_recomp_X_p + alias) become the plain symbol again
                out[pc] = 'extern "C" NWII_PIN_CC void recomp_%08X_p(NWII_PIN_PARAMS) {' % pc + body
    return out


def body_of(text):
    """(body between try and catch, instruction count, [(pc, word)]) or None for another block shape."""
    a, b = text.find("    try {\n"), text.find("    } catch")
    n = re.search(r"cpu\.account\((\d+)\);", text)
    if a < 0 or b < 0 or not n:
        return None
    body = text[a + len("    try {\n"):b]
    words = [(int(p, 16), int(w, 16)) for p, w in re.findall(r"// 0x([0-9A-F]{8}): 0x([0-9A-F]{8})", body)]
    return body, int(n.group(1)), words


def s26(w):
    v = w & 0x03FFFFFC
    return v - 0x04000000 if v & 0x02000000 else v


def s16(w):
    v = w & 0xFFFC
    return v - 0x10000 if v & 0x8000 else v


def ending(pc, word):
    """(kind, static target or None) of a block's last instruction at pc."""
    op, link = word >> 26, bool(word & 1)
    if op in (16, 18):
        off = s26(word) if op == 18 else s16(word)
        target = (off if word & 2 else pc + off) & 0xFFFFFFFF
        if link and target != pc + 4:
            return ("call", target)
        return ("jump" if op == 18 else "cond", target)
    if op == 19 and (word >> 1) & 0x3FF == 16:
        return ("indirect" if link else "ret", None)
    if op == 19 and (word >> 1) & 0x3FF == 528:
        return ("indirect" if link else "switch", None)
    return ("fall", None)


def fn_source(lo, hi, blocks, text_lo, text_hi):
    """C++ of one function form; -> (name, source, [block pcs])."""
    pcs = sorted(p for p in blocks if lo <= p < hi)
    have = set(pcs)
    callees, out = set(), []

    def go(t):
        return "goto B_%08X;" % t if t in have else "return 0x%08X;" % t

    for i, pc in enumerate(pcs):
        parsed = body_of(blocks[pc])
        if parsed is None:
            raise ValueError("block %08X is not a plain pinned block" % pc)
        body, n, words = parsed
        body = body.replace("nwii::runtime::pin::fault::ppc::", "fnppc::")
        last_pc, word = words[-1]
        kind, target = ending(last_pc, word)
        nxt = last_pc + 4
        out.append("B_%08X: {\n    asm volatile(\"gb_%08X_%%=:\" :::);\n    FnView cpu{*gctx, L};\n"
                   "    nwii::runtime::pin::fault::GuestMemoryView memory{gbase, gbase};\n    (void)memory;\n"
                   "    uint32_t nwii_next = 0x%08X;\n%s"
                   "    gbudget -= %d;\n" % (pc, pc, pc + 4 * n, body, 2 * n))
        back = target is not None and target <= pc and kind in ("jump", "cond")
        if back:
            out.append("    if (gbudget < 0) return nwii_next;\n")
        if kind == "call":
            if text_lo <= target < text_hi:
                callees.add(target)
                out.append("    if (recomp_fn_%08X() != 0x%08X) return nufn_discard();\n    %s\n" % (target, nxt, go(nxt)))
            else:
                out.append("    if (nufn_import(0x%08X) != 0x%08X) return nufn_discard();\n    %s\n" % (target, nxt, go(nxt)))
        elif kind == "indirect":
            out.append("    if (nufn_indirect(nwii_next) != 0x%08X) return nufn_discard();\n    %s\n" % (nxt, go(nxt)))
        elif kind == "jump":
            out.append("    %s\n" % go(target))
        elif kind == "cond":
            out.append("    if (nwii_next == 0x%08X) %s\n    %s\n" % (target, go(target), go(nxt)))
        elif kind == "ret":
            out.append("    if (nwii_next != 0x%08X) return nwii_next;\n    %s\n" % (nxt, go(nxt)) if word != 0x4E800020
                       else "    return nwii_next;\n")
        elif kind == "switch":
            out.append("    switch (nwii_next) {\n%s    default: return nwii_next;\n    }\n" %
                       "".join("    case 0x%08X: goto B_%08X;\n" % (p, p) for p in pcs))
        else:
            out.append("    %s\n" % go(pc + 4 * n))
        out.append("}\n")
    name = "recomp_fn_%08X" % lo
    decls = "".join('extern "C" uint32_t recomp_fn_%08X();\n' % c for c in sorted(callees | {lo}))
    text = "".join(out)
    used = sorted({int(x) for x in re.findall(r"cpu\.gpr\[(\d+)\]", text)} |
                  {int(x) for x in re.findall(r"nwii_v, (?:memory, )?(\d+)", text)})
    if "mw(nwii_v" in text:
        used = list(range(32))
    volatile = [i for i in used if i in (2, 13)]
    crs = sorted({int(x) for x in re.findall(r"nopc::(?:cmp|cmpi|cmpl|cmpli|fcmpu|fcmpo)\(nwii_v, (\d+)", text)} |
                 ({0} if re.search(r", true\); }|addic_|andi|andis", text) else set()))
    flush = "".join("gctx->cr[%d] = L.cr[%d]; " % (c, c) for c in crs)
    flush += "gctx->lr = L.lr; " if re.search(r"mtspr\(nwii_v, \d+, 8\)|recomp_fn_|nufn_", text) else ""
    flush += "gctx->ctr = L.ctr; " if re.search(r"mtspr\(nwii_v, \d+, 9\)|bcctr", text) else ""
    flush += "gctx->xer = L.xer; " if re.search(r"addic|subfic|sraw|adde|subfe|addze|subfc|addc", text) else ""
    flush += "".join("gctx->gpr[%d] = L.g[%d]; " % (i, i) for i in volatile)
    load = "".join("L.g[%d] = gctx->gpr[%d]; " % (i, i) for i in used) + "L.cr = gctx->cr; L.lr = gctx->lr; L.ctr = gctx->ctr; L.xer = gctx->xer;"
    text = re.sub(r"(if \((?:recomp_fn_\w+\(\)|nufn_import\(0x\w+\)|nufn_indirect\(nwii_next\)) != 0x\w+\) return nufn_discard\(\);\n)",
                  lambda m: flush + "\n    " + m.group(1) + "    " + load + "\n", text)
    text = text.replace("return nwii_next;", "{ %sreturn nwii_next; }" % flush)
    src = '%sextern "C" uint32_t %s() {\n    Locals L;\n    %s\n%s}\n' % (decls, name, load, text)
    return name, src, pcs


def view_header(pinset):
    """FnView: CPUContextView with pinned gpr / fpr lane 0 resolving to global registers."""
    ng, nf = pins.SETS[pinset]
    guest = pins.GUEST[:ng]
    out = ['register nwii::runtime::CPUContext* gctx asm("x19");', 'register uint8_t* gbase asm("x20");',
           'register int64_t gbudget asm("x21");']
    out += ['register uint32_t gr%d asm("%s");' % (g, pins.HOSTS[i]) for i, g in enumerate(guest)]
    out += ['register double fr%d asm("d%d");' % (i + 1, 8 + i) for i in range(nf)]
    get = "".join("        case %d: return gr%d;\n" % (g, g) for g in guest)
    put = "".join("        case %d: gr%d = v; return *this;\n" % (g, g) for g in guest)
    fget = "".join("        case %d: return __builtin_bit_cast(uint64_t, fr%d);\n" % (i + 1, i + 1) for i in range(nf))
    fput = "".join("        case %d: fr%d = __builtin_bit_cast(double, v); return *this;\n" % (i + 1, i + 1) for i in range(nf))
    ops = "".join("    AI R& operator%s=(uint32_t v) { return *this = uint32_t(*this) %s v; }\n" % (o, o)
                  for o in ("+", "-", "|", "&", "^", "<<", ">>"))
    out.append("""
#define AI inline __attribute__((always_inline))
struct Locals {
    uint32_t g[32];
    decltype(nwii::runtime::CPUContext::cr) cr;
    uint32_t ctr, lr, xer;
};
struct GprRef {
    Locals* l; size_t i;
    using R = GprRef;
    AI operator uint32_t() const {
        switch (i) {
%(get)s        default: return l->g[i];
        }
    }
    AI R& operator=(uint32_t v) {
        switch (i) {
%(put)s        default: l->g[i] = v; if (i >= 14) gctx->gpr[i] = v; return *this;
        }
    }
    AI R& operator=(const R& o) { return *this = uint32_t(o); }
%(ops)s};
struct Gprs { Locals* l; AI GprRef operator[](size_t i) const { return {l, i}; } static constexpr size_t size() { return 32; } };
struct LaneRef {
    size_t i, lane;
    AI operator uint64_t() const {
        if (lane == 0) switch (i) {
%(fget)s        default: break;
        }
        return gctx->fpr[i][lane];
    }
    AI LaneRef& operator=(uint64_t v) {
        if (lane == 0) switch (i) {
%(fput)s        default: break;
        }
        gctx->fpr[i][lane] = v; return *this;
    }
    AI LaneRef& operator=(const LaneRef& o) { return *this = uint64_t(o); }
};
struct Pair { size_t i; AI LaneRef operator[](size_t lane) const { return {i, lane}; } };
struct Fprs { AI Pair operator[](size_t i) const { return {i}; } };
struct FnView {
    nwii::runtime::CPUContext& real;
    Gprs gpr; Fprs fpr;
    decltype(nwii::runtime::CPUContext::cr)& cr;
    uint32_t &xer, &lr, &ctr, &pc, &fpscr, &reservation_address, &reservation_value;
    bool& reservation_valid;
    decltype(nwii::runtime::CPUContext::gqr)& gqr;
    AI FnView(nwii::runtime::CPUContext& r, Locals& l)
        : real(r), gpr{&l}, fpr{}, cr(l.cr), xer(l.xer), lr(l.lr),
          ctr(l.ctr), pc(r.pc), fpscr(r.fpscr), reservation_address(r.reservation_address),
          reservation_value(r.reservation_value), reservation_valid(r.reservation_valid), gqr(r.gqr) {}
};
// the helpers over this view (fault_access.h does the same for the pinned view)
#define FN_HELPERS                                              \\
    using namespace ::nwii::runtime;                            \\
    using GuestMemory = ::nwii::runtime::pin::fault::GuestMemoryView;
#define NWII_PPC_INL_REINCLUDE 1
namespace fnppc {
using CPUContext = ::FnView;
FN_HELPERS
#pragma push_macro("inline")
#define inline inline __attribute__((always_inline))
#include "ppc_fn_inl.h"
#pragma pop_macro("inline")
}
namespace fnppc::nopc {
using CPUContext = ::nwii::runtime::PcView<::FnView>;
using Ctx = CPUContext;
FN_HELPERS
#define NWII_PPC_NOPC_REINCLUDE 1
#pragma push_macro("inline")
#define inline inline __attribute__((always_inline))
#include "ppc_fn_inl.h"
#pragma pop_macro("inline")
#undef NWII_PPC_NOPC_REINCLUDE
}
#undef NWII_PPC_INL_REINCLUDE
extern "C" uint32_t nufn_import(uint32_t);
extern "C" uint32_t nufn_indirect(uint32_t);
extern "C" uint32_t nufn_discard();
""" % dict(get=get, put=put, fget=fget, fput=fput, ops=ops))
    return "\n".join(out)


def includes():
    return "".join('#include "%s"\n' % i for i in INCLUDES)


def parse_objdump(text):
    """objdump -dr text -> {function: [(addr, mnemonic, operands)]}, {function: {addr: guest pc}} (gb_ markers).
    A branch with a relocation gets the operand "@symbol"."""
    fns, marks, cur = {}, {}, None
    for line in text.splitlines():
        m = re.match(r"^([0-9a-f]+) <(.*)>:$", line)
        if m:
            name, addr = m.group(2), int(m.group(1), 16)
            g = re.match(r"gb_([0-9A-F]{8})_", name)
            if g:
                marks[cur][addr] = int(g.group(1), 16)
            elif not name.startswith("$"):
                cur = name
                fns.setdefault(cur, [])
                marks.setdefault(cur, {})
            continue
        m = re.match(r"^\s*[0-9a-f]+: R_AARCH64_(?:JUMP26|CALL26)\s+(\S+)", line)
        if m and cur and fns[cur]:
            addr, mn, _ = fns[cur][-1]
            fns[cur][-1] = (addr, mn, "@" + m.group(1))
            continue
        m = re.match(r"^\s*([0-9a-f]+):\t[0-9a-f]{8} \t(\S+)\s*(.*)$", line)
        if m and cur:
            fns[cur].append((int(m.group(1), 16), m.group(2), m.group(3).split("//")[0].strip()))
    return fns, marks


def walk(insns, start, is_end):
    """Cheapest path (instruction list) from address `start` to an end: is_end(addr, mn, ops, first) -> 'at'
    (the path stops in front of this instruction), 'after' (it includes it) or None. Calls fall through."""
    index = {a: k for k, (a, _, _) in enumerate(insns)}
    heap, seen = [(0, index[start], ())], set()
    while heap:
        cost, k, path = heapq.heappop(heap)
        if k in seen or k >= len(insns):
            continue
        seen.add(k)
        addr, mn, ops = insns[k]
        end = is_end(addr, mn, ops, not path)
        if end == "at":
            return [insns[i] for i in path]
        path = path + (k,)
        if end == "after":
            return [insns[i] for i in path]
        succ = []
        t = re.search(r"\b([0-9a-f]+) <", ops)
        inside = t and int(t.group(1), 16) in index
        if mn == "b":
            succ = [index[int(t.group(1), 16)]] if inside else []
        elif mn.startswith("b.") or mn in ("cbz", "cbnz", "tbz", "tbnz"):
            succ = ([index[int(t.group(1), 16)]] if inside else []) + [k + 1]
        elif mn not in ("br", "brk", "udf", "ret"):
            succ = [k + 1]
        for s in succ:
            heapq.heappush(heap, (cost + 1, s, path))
    return None


def classify(mn, ops):
    if mn in ("bl", "blr", "b", "br", "ret") or mn.startswith("b.") or mn in ("cbz", "cbnz", "tbz", "tbnz"):
        return "branch/call"
    if re.match(r"(ld|st)", mn):
        if "[sp" in ops or "[x29" in ops:
            return "stack"
        if "[x19" in ops:
            return "context"
        return "other ld/st"
    return "alu/other"


def totals(paths, weights):
    """paths {pc: (path, guest n)} -> (A64 per guest, {class: per guest})."""
    a64 = guest = 0.0
    cls = collections.Counter()
    for pc, (path, n) in paths.items():
        w = weights.get(pc, 0)
        a64 += w * len(path)
        guest += w * n
        for _, mn, ops in path:
            cls[classify(mn, ops)] += w
    return a64 / guest, {k: v / guest for k, v in cls.items()}


def compile_obj(t, name, src, include, extra):
    path = t.write(name + ".cpp", src)
    obj = os.path.join(t.work, name + ".o")
    t.run([t.bin("g++"), *FLAGS.split(), *["-I" + i for i in include.split(",")], *extra, "-c", path, "-o", obj])
    return parse_objdump(t.run([t.bin("objdump"), "-dr", obj]))


def stack_refs(fns):
    return {f: sum(1 for _, m, o in ins if re.match(r"(ld|st)", m) and ("[sp" in o or "[x29" in o)) for f, ins in fns.items()}


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--devkit", default=os.environ.get("DEVKITPRO"))
    ap.add_argument("--export", required=True)
    ap.add_argument("--include", required=True)
    ap.add_argument("--counts", required=True)
    ap.add_argument("--functions", required=True, help="LO:HI[,LO:HI...]")
    ap.add_argument("--work", required=True)
    ap.add_argument("--sets", default="s7,s15")
    ap.add_argument("--text", default="02000000:02E00000")
    a = ap.parse_args(argv)
    t = pins.Tools(a.devkit, os.path.abspath(a.work))
    for d in a.include.split(","):  # the helpers bit_cast FPR lanes: a lane proxy has to become its value first
        inl = os.path.join(d, "runtime", "ppc_semantics_inl.h")
        if os.path.exists(inl):
            text = re.sub(r"(std::bit_cast<\w+>\()(?=cpu\.fpr\[)", r"\1(uint64_t)", open(inl).read())
            text = re.sub(r"(std::(?:countl_zero|countr_zero|popcount|rotl|rotr)\()(?=cpu\.gpr\[)", r"\1(uint32_t)", text)
            # lmw / stmw: constant register numbers once unrolled
            text = re.sub(r"( *)(for \(uint32_t reg = r[ts]; reg < cpu\.gpr\.size\(\))", r"#pragma GCC unroll 32\n\1\2", text)
            t.write("ppc_fn_inl.h", text)
    ranges = [tuple(int(v, 16) for v in f.split(":")) for f in a.functions.split(",")]
    text_lo, text_hi = (int(v, 16) for v in a.text.split(":"))
    blocks = read_blocks(a.export, ranges)
    weights = {}
    for line in open(a.counts):
        p = line.split()
        if len(p) >= 2 and not p[0].startswith("#"):
            weights[int(p[0], 16)] = weights.get(int(p[0], 16), 0) + float(p[1])
    size = {pc: body_of(x)[1] for pc, x in blocks.items() if body_of(x)}

    # baseline: the export's blocks
    targets = set()
    for x in blocks.values():
        targets |= set(re.findall(r"recomp_([0-9A-F]{8})_p\(NWII_PIN_PASS\)", x))
    base_src = includes() + "".join('extern "C" NWII_PIN_CC void recomp_%s_p(NWII_PIN_TYPES);\n' % x for x in sorted(targets))
    base_src += "".join(blocks[p] for p in sorted(blocks))
    fns, _ = compile_obj(t, "base", base_src, a.include, [])
    paths = {}
    for pc in blocks:
        ins = fns.get("recomp_%08X_p" % pc)
        if not ins or pc not in size:
            continue
        chain = lambda ad, m, o, first: "after" if m == "br" or (m == "b" and o.startswith("@recomp_")) else None
        path = walk(ins, ins[0][0], chain)
        if path is None:
            path = walk(ins, ins[0][0], lambda ad, m, o, first: "after" if m == "ret" else None)
        if path is not None:
            paths[pc] = (path, size[pc])
    value, cls = totals(paths, weights)
    print("blocks: %d walked of %d, %.2f A64/guest  %s" % (len(paths), len(blocks), value,
                                                           " ".join("%s=%.2f" % kv for kv in sorted(cls.items()))))
    print("blocks: stack ld/st per function %.1f" % (sum(stack_refs(fns).values()) / max(1, len(fns))))
    for pinset in a.sets.split(","):
        parts, names = [], []
        for lo, hi in ranges:
            name, src, pcs = fn_source(lo, hi, blocks, text_lo, text_hi)
            parts.append(src)
            names.append((name, lo, hi, pcs))
        src = includes() + view_header(pinset) + "".join(parts)
        fns, marks = compile_obj(t, "fn_" + pinset, src, a.include, ["-I" + t.work, *pins.fixed_flags(pinset), *pins.FN_FLAGS])
        paths = {}
        for name, lo, hi, pcs in names:
            ins, lab = fns[name], marks[name]
            for addr, pc in lab.items():
                path = walk(ins, addr, lambda ad, m, o, first: "at" if not first and ad in lab else ("after" if m == "ret" else None))
                if path is not None and (pc not in paths or len(path) < len(paths[pc][0])):
                    paths[pc] = (path, size[pc])
        value, cls = totals(paths, weights)
        print("fn %-4s: %d walked of %d, %.2f A64/guest  %s" % (pinset, len(paths), len(blocks), value,
                                                                " ".join("%s=%.2f" % kv for kv in sorted(cls.items()))))
        refs = stack_refs(fns)
        print("fn %-4s: stack ld/st per function %s" % (pinset, " ".join("%s=%d" % (n[-8:], refs.get(n, 0)) for n, *_ in names)))
        print("fn %-4s: insns total %s" % (pinset, " ".join("%s=%d" % (n[-8:], len(fns[n])) for n, *_ in names)))


if __name__ == "__main__":
    sys.exit(main())
