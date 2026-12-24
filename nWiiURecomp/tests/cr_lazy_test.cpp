// nxcr --cr-lazy (cr_liveness.h / cr_codegen.h).
//
// 1. Unit checks: the per-instruction CR effects (incl. mtcrf / mcrf / cror /
//    crand, which neither the generator nor the interpreter supports today:
//    the analysis must still be right if they ever appear), live_after,
//    successors, the whole-CFG solver (calls, loops, imports / hooks,
//    unknown targets), and the per-block plan (fused / dead / kept, with the
//    gap, SO-bit, live-out, relocation and bcctr-CTR rules).
// 2. Differential: 200 random multi-block guest functions (seeded) built from
//    integer ALU ops, record forms, compares on every field, crxor / creqv,
//    mfcr, lwz / stw, bc on any CR bit, b, fall-through, conditional bclr /
//    bcctr exits and a blr. Liveness is solved over each function as the
//    project generator does it; every block is generated with --cr-lazy in
//    two flavours (pinned + --lean-pc2, plain --batch-accounting), and ~20 %
//    of the blocks are left to the interpreter (mixed execution). Each run
//    starts from random GPR / CR / XER and runs to the exit sentinel; the
//    final state (all CR fields are live there) must equal a pure
//    interpreter run.
// 3. Negative control: the same functions generated with every block's
//    live-out forced to 0 (a liveness bug) must differ from the interpreter.
//
// Regenerate the fixture: NWIIU_REGEN_FIXTURE=1 ./cr_lazy_test, then rebuild.
#include "nwiiu/analyzer/rpx.h"
#include "nwiiu/recomp/cr_codegen.h"
#include "nwiiu/recomp/cr_liveness.h"
#include "nwiiu/recomp/native_generator.h"
#include "runtime/execution_image.h"
#include "runtime/executor.h"
#include "test_support.h"

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <string>
#include <vector>

using nwii::runtime::CPUContext;
using nwii::runtime::ExecutionImage;
using nwii::runtime::Executor;
using nwii::runtime::GuestMemory;
namespace crlive = nwiiu::recomp::crlive;
namespace crcode = nwiiu::recomp::crcode;
using Block = void (*)(CPUContext&, GuestMemory&);

struct CrlEntry {
    unsigned program;
    unsigned flavour;  // 0 pinned + pc2, 1 plain batch, 2 mutant (live-out 0, pinned + pc2)
    uint32_t start;
    Block fn;
};
extern const CrlEntry crl_table[];
extern const unsigned crl_table_size;

namespace {
constexpr uint32_t kText = 0x02400000;
constexpr uint32_t kProgramStride = 0x400;
constexpr unsigned kPrograms = 200;
constexpr uint32_t kData = 0x10000000;
constexpr uint32_t kDataSize = 0x1000;
constexpr uint32_t kSentinel = 0x02000000;  // outside the text: the exit

// ---- encoders --------------------------------------------------------------
uint32_t d_form(uint32_t op, uint32_t rt, uint32_t ra, int32_t d) {
    return (op << 26) | (rt << 21) | (ra << 16) | (static_cast<uint32_t>(d) & 0xFFFF);
}
uint32_t x_form(uint32_t rt, uint32_t ra, uint32_t rb, uint32_t xo, bool rc = false) {
    return (31u << 26) | (rt << 21) | (ra << 16) | (rb << 11) | (xo << 1) | (rc ? 1 : 0);
}
uint32_t cmp_form(uint32_t op, uint32_t bf, uint32_t ra, uint32_t imm_or_rb, uint32_t xo = 0) {
    if (op == 31) return (31u << 26) | (bf << 23) | (ra << 16) | (imm_or_rb << 11) | (xo << 1);
    return (op << 26) | (bf << 23) | (ra << 16) | (imm_or_rb & 0xFFFF);
}
uint32_t rlwinm(uint32_t ra, uint32_t rs, uint32_t sh, uint32_t mb, uint32_t me, bool rc) {
    return (21u << 26) | (rs << 21) | (ra << 16) | (sh << 11) | (mb << 6) | (me << 1) | (rc ? 1 : 0);
}
uint32_t cr_op(uint32_t xo, uint32_t bt, uint32_t ba, uint32_t bb) {
    return (19u << 26) | (bt << 21) | (ba << 16) | (bb << 11) | (xo << 1);
}
uint32_t bc(uint32_t bo, uint32_t bi, int32_t displacement, bool link = false) {
    return (16u << 26) | (bo << 21) | (bi << 16) | (static_cast<uint32_t>(displacement) & 0xFFFC) | (link ? 1 : 0);
}
uint32_t b(int32_t displacement, bool link = false) {
    return (18u << 26) | (static_cast<uint32_t>(displacement) & 0x03FFFFFC) | (link ? 1 : 0);
}
uint32_t bclr(uint32_t bo, uint32_t bi) { return cr_op(16, bo, bi, 0); }
uint32_t bcctr(uint32_t bo, uint32_t bi) { return cr_op(528, bo, bi, 0); }
uint32_t mfcr(uint32_t rt) { return x_form(rt, 0, 0, 19); }
constexpr uint32_t kBlr = 0x4E800020u;
uint32_t fcmpu(uint32_t bf, uint32_t fa, uint32_t fb) { return (63u << 26) | (bf << 23) | (fa << 16) | (fb << 11); }

// ---- 1. unit checks --------------------------------------------------------
void test_effects() {
    using crlive::effect;
    using crlive::field;
    const auto is = [](uint32_t w, uint8_t use, uint8_t def) {
        const auto e = effect(w);
        return e.use == use && e.def == def;
    };
    test::require(is(cmp_form(11, 5, 3, 7), 0, field(5)) && is(cmp_form(10, 0, 3, 7), 0, field(0)) &&
                      is(cmp_form(31, 7, 3, 4, 0), 0, field(7)) && is(cmp_form(31, 2, 3, 4, 32), 0, field(2)),
                  "compares define their field");
    test::require(is(rlwinm(3, 4, 0, 0, 31, true), 0, field(0)) && is(rlwinm(3, 4, 0, 0, 31, false), 0, 0) &&
                      is(d_form(28, 4, 3, 1), 0, field(0)) && is(d_form(29, 4, 3, 1), 0, field(0)) &&
                      is(d_form(13, 3, 4, -1), 0, field(0)) && is(d_form(12, 3, 4, -1), 0, 0) &&
                      is(x_form(5, 3, 4, 266, true), 0, field(0)) &&
                      is(x_form(5, 3, 4, 266 | 512, true), 0, field(0)) &&  // addo.
                      is(x_form(3, 5, 4, 444, true), 0, field(0)) && is(x_form(3, 5, 4, 444), 0, 0) &&
                      is(x_form(3, 0, 20, 150, true), 0, field(0)),          // stwcx.
                  "record forms / stwcx. define cr0, plain forms nothing");
    test::require(is(fcmpu(3, 1, 2), 0, field(3)) && is((63u << 26) | (1 << 21) | (2 << 11) | (72 << 1) | 1, 0, field(1)) &&
                      is((4u << 26) | (6 << 23) | (1 << 16) | (2 << 11), 0, field(6)),  // ps_cmpu0 cr6
                  "fcmpu / FP record forms / ps_cmpu0");
    test::require(is(x_form(0, 0, 0, 144) | (0x81u << 12), 0, field(0) | field(7)) &&   // mtcrf 0x81
                      is(cr_op(0, 5 << 2, 2 << 2, 0), field(2), field(5)) &&           // mcrf cr5, cr2
                      is(cr_op(449, 6, 1, 13), field(1) | field(0) | field(3), 0) &&  // cror 6,1,13
                      is(cr_op(257, 30, 30, 30), field(7), 0) &&                       // crand
                      is(cr_op(193, 6, 6, 6), field(1), 0) && is(mfcr(3), crlive::kAll, 0),
                  "mtcrf / mcrf / CR logical / mfcr");
    test::require(is(bc(12, 6, 8), field(1), 0) && is(bc(20, 6, 8), 0, 0) && is(bc(16, 6, 8), 0, 0) &&
                      is(bc(8, 30, 8), field(7), 0) && is(bclr(12, 2), field(0), 0) && is(kBlr, 0, 0) &&
                      is(bcctr(4, 9), field(2), 0),
                  "branches use the tested field only");
    test::require(is(0x44000002u, crlive::kAll, 0) && is(x_form(31, 0, 0, 4), crlive::kAll, 0) &&
                      is(0x00000000u, crlive::kAll, 0) && is(cr_op(50, 0, 0, 0), crlive::kAll, 0) &&
                      is(cr_op(150, 0, 0, 0), 0, 0),
                  "sc / tw / unknown / rfi read everything; isync nothing");
    // live_after over a block: cmpwi cr0; crxor 6,6,6 (cr1); mfcr r3; cmpwi cr2; beq cr2
    const std::vector<uint32_t> words{cmp_form(11, 0, 3, 0), cr_op(193, 6, 6, 6), mfcr(3), cmp_form(11, 2, 4, 0),
                                      bc(12, 10, 8)};
    const auto after = crlive::live_after(words, field(4));
    test::require(after[4] == field(4) && after[3] == (field(2) | field(4)) && after[2] == field(4) &&
                      after[1] == crlive::kAll && after[0] == crlive::kAll &&
                      crlive::live_in(words, field(4)) == static_cast<uint8_t>(crlive::kAll & ~field(0)),
                  "live_after / live_in");
    // successors
    const std::map<uint32_t, uint32_t> none;
    auto s = crlive::successors(0x1000, std::vector<uint32_t>{bc(12, 2, 0x40)}, none);
    test::require(!s.opaque && s.targets == std::vector<uint32_t>{0x1040, 0x1004}, "bc: target + fall");
    s = crlive::successors(0x1000, std::vector<uint32_t>{0x60000000u, b(-0x10, true)}, none);
    test::require(!s.opaque && s.targets == std::vector<uint32_t>{0x0FF4}, "bl: the callee");
    s = crlive::successors(0x1000, std::vector<uint32_t>{b(0x10)}, {{0x1000, 0x5000}});
    test::require(s.opaque, "relocated branch: opaque");
    test::require(crlive::successors(0x1000, std::vector<uint32_t>{bclr(12, 2)}, none).opaque &&
                      crlive::successors(0x1000, std::vector<uint32_t>{kBlr}, none).opaque,
                  "bclr / bcctr: opaque");
    s = crlive::successors(0x1000, std::vector<uint32_t>{0x60000000u}, none);
    test::require(!s.opaque && s.targets == std::vector<uint32_t>{0x1004}, "fall-through");
}

void test_solver() {
    using crlive::field;
    const auto bc_at = [](uint32_t bo, uint32_t bi, uint32_t at, uint32_t to) {
        return bc(bo, bi, static_cast<int32_t>(to - at));
    };
    // A 0x100: cmpwi cr0; beq C        B 0x108: cmpwi cr0; bne E      C 0x110: cmpwi cr0; b D
    // D 0x118: nop (falls into E)      E 0x11C: crxor 8,8,8 (reads cr2); cmpwi cr0; blr
    std::map<uint32_t, crlive::Block> blocks;
    blocks[0x100] = {{cmp_form(11, 0, 3, 0), bc_at(12, 2, 0x104, 0x110)}, {}};
    blocks[0x108] = {{cmp_form(11, 0, 4, 0), bc_at(4, 2, 0x10C, 0x11C)}, {}};
    blocks[0x110] = {{cmp_form(11, 0, 5, 0), b(4)}, {}};
    blocks[0x118] = {{0x60000000u}, {}};
    blocks[0x11C] = {{cr_op(193, 8, 8, 8), cmp_form(11, 0, 3, 0), kBlr}, {}};
    auto out = crlive::solve(blocks, {});
    test::require(!(out.at(0x100) & field(0)) && !(out.at(0x108) & field(0)) && !(out.at(0x110) & field(0)) &&
                      !(out.at(0x118) & field(0)),
                  "cr0 rewritten on every path: dead");
    test::require((out.at(0x100) & field(2)) && (out.at(0x118) & field(2)) && out.at(0x11C) == crlive::kAll &&
                      (out.at(0x100) & field(5)),
                  "cr2 read by crxor: live; fields nobody writes reach the blr: live; blr: all");
    out = crlive::solve(blocks, {0x11C});
    test::require(out.at(0x118) == crlive::kAll && out.at(0x108) == crlive::kAll, "opaque start (import / hook): all live");
    blocks.erase(0x118);
    out = crlive::solve(blocks, {});
    test::require(out.at(0x110) == crlive::kAll && !(out.at(0x108) & field(0)), "unknown successor: all live");
    // Loop L 0x200: cmpwi cr1; bne cr1, L   0x208: beq cr3 -> 0x210   0x20C / 0x210: cmpwi cr1; blr
    std::map<uint32_t, crlive::Block> loop;
    loop[0x200] = {{cmp_form(11, 1, 3, 0), bc_at(4, 6, 0x204, 0x200)}, {}};
    loop[0x208] = {{bc_at(12, 14, 0x208, 0x210)}, {}};
    loop[0x20C] = {{cmp_form(11, 1, 3, 0), kBlr}, {}};
    loop[0x210] = {{cmp_form(11, 1, 3, 0), kBlr}, {}};
    out = crlive::solve(loop, {});
    test::require((out.at(0x200) & field(3)) && !(out.at(0x200) & field(1)), "loop: cr3 live, cr1 dead");
    // Call F 0x300: cmpwi cr6; cmpwi cr0; bl G (0x408). G reads cr6, then writes cr0 on every path before blr.
    std::map<uint32_t, crlive::Block> call;
    call[0x300] = {{cmp_form(11, 6, 3, 0), cmp_form(11, 0, 3, 0), b(0x100, true)}, {}};
    call[0x30C] = {{kBlr}, {}};
    call[0x408] = {{bc_at(12, 26, 0x408, 0x410)}, {}};
    call[0x40C] = {{cmp_form(11, 0, 3, 0), kBlr}, {}};
    call[0x410] = {{cmp_form(11, 0, 3, 0), kBlr}, {}};
    out = crlive::solve(call, {});
    const auto after = crlive::live_after(call.at(0x300).words, out.at(0x300));
    test::require((after[0] & field(6)) && !(after[1] & field(0)), "call: callee reads cr6 (live), writes cr0 (dead)");
    call[0x40C] = {{kBlr}, {}};
    out = crlive::solve(call, {});
    test::require((out.at(0x300) & field(0)), "call: a callee path that returns without writing cr0 keeps it live");
}

void test_plan() {
    using crcode::Mode;
    const auto modes = [](const std::vector<uint32_t>& w, uint8_t out, std::map<uint32_t, uint32_t> ov = {}) {
        return crcode::plan(0x1000, w, out, ov).mode;
    };
    const uint32_t cmp0 = cmp_form(11, 0, 3, 0), addi = d_form(14, 5, 5, 1), lwz = d_form(32, 6, 20, 0);
    test::require(modes({cmp0, bc(12, 2, 8)}, 0) == std::vector<Mode>{Mode::produce, Mode::consume}, "cmpwi; beq: fused");
    test::require(modes({cmp0, addi, rlwinm(7, 5, 1, 0, 30, false), bc(4, 2, 8)}, 0) ==
                      std::vector<Mode>{Mode::produce, Mode::keep, Mode::keep, Mode::consume},
                  "pure gap: fused");
    test::require(modes({cmp0, lwz, bc(12, 2, 8)}, 0) == std::vector<Mode>{Mode::keep, Mode::keep, Mode::keep},
                  "memory access in the gap: not fused");
    test::require(modes({cmp0, bc(12, 2, 8)}, crlive::field(0)) == std::vector<Mode>{Mode::keep, Mode::keep},
                  "field live after the bc: not fused");
    test::require(modes({cmp0, bc(12, 3, 8)}, 0) == std::vector<Mode>{Mode::keep, Mode::keep}, "SO bit: not fused");
    test::require(modes({cmp0, bc(12, 2, 8)}, 0, {{0x1004, 0x2000}}) == std::vector<Mode>{Mode::keep, Mode::keep},
                  "relocated bc: not fused");
    test::require(modes({cmp0, bclr(12, 2)}, crlive::kAll) == std::vector<Mode>{Mode::keep, Mode::keep} &&
                      modes({cmp0, bclr(12, 2)}, 0) == std::vector<Mode>{Mode::keep, Mode::keep},
                  "bclr / bcctr closers are never fused (opaque: all live after them)");
    test::require(modes({fcmpu(1, 1, 2), bc(12, 5, 8)}, 0) == std::vector<Mode>{Mode::produce, Mode::consume} &&
                      modes({rlwinm(3, 4, 0, 31, 31, true), bc(12, 2, 8)}, 0) ==
                          std::vector<Mode>{Mode::produce, Mode::consume} &&
                      modes({d_form(28, 4, 3, 1), bc(4, 2, 8)}, 0) == std::vector<Mode>{Mode::produce, Mode::consume},
                  "fcmpu / rlwinm. / andi. producers");
    test::require(modes({cmp_form(11, 1, 3, 0), bc(12, 2, 8)}, 0) == std::vector<Mode>{Mode::dead, Mode::keep},
                  "compare of another, dead field: dropped; the bc reads cr0 from the context");
    test::require(modes({x_form(5, 3, 4, 266, true), cmp0, bc(12, 2, 8)}, 0) ==
                      std::vector<Mode>{Mode::dead, Mode::produce, Mode::consume},
                  "add. overwritten by cmpwi: dead");
    test::require(modes({x_form(5, 3, 4, 266, true), mfcr(6), cmp0, bc(12, 2, 8)}, 0) ==
                      std::vector<Mode>{Mode::keep, Mode::keep, Mode::produce, Mode::consume},
                  "mfcr reads all: kept");
    test::require(modes({cmp0, cr_op(193, 2, 2, 2), bc(12, 2, 8)}, 0) ==
                      std::vector<Mode>{Mode::keep, Mode::keep, Mode::keep},
                  "crxor on the field in the gap: not fused");
    // bcctr with a CTR decrement is not translatable at all; the plan never fuses it.
    // Text: the consumer branches on the local with BO | 0x10, BI 0.
    const std::string text = crcode::consume(0x1004, bc(12, 2, 8), true);
    test::require(text.find("bc(cpu, nwii_crb ? 0x0000100C : 0x00001008, 28, 0, false);") != std::string::npos,
                  "consume text");
}

// ---- 2./3. random functions ------------------------------------------------
uint64_t g_seed = 0;
uint32_t rnd() {
    g_seed ^= g_seed << 13;
    g_seed ^= g_seed >> 7;
    g_seed ^= g_seed << 17;
    return static_cast<uint32_t>(g_seed);
}

struct Program {
    std::vector<uint32_t> starts;              // block starts
    std::vector<std::vector<uint32_t>> words;  // per block
    std::vector<bool> native;                  // false = left to the interpreter
};

uint32_t program_base(unsigned p) { return kText + p * kProgramStride; }

uint32_t body_instruction() {
    const uint32_t rt = 3 + rnd() % 10, ra = 3 + rnd() % 10, rb = 3 + rnd() % 10;
    const bool rc = rnd() % 2;
    switch (rnd() % 16) {
    case 0: return d_form(14, rt, ra, static_cast<int32_t>(rnd() % 7) - 3);
    case 1: return x_form(rt, ra, rb, 266, rc);   // add
    case 2: return x_form(rt, ra, rb, 40, rc);    // subf
    case 3: return x_form(ra, rt, rb, 28, rc);    // and
    case 4: return x_form(ra, rt, rb, 444, rc);   // or
    case 5: return rlwinm(rt, ra, rnd() % 32, rnd() % 32, rnd() % 32, rc);
    case 6: return d_form(28, ra, rt, rnd() & 0xFFFF);  // andi.
    case 7: return d_form(13, rt, ra, static_cast<int32_t>(rnd() % 5) - 2);  // addic.
    case 8: case 9: return cmp_form(11, rnd() % 8, ra, static_cast<int32_t>(rnd() % 5) - 2);
    case 10: return cmp_form(10, rnd() % 8, ra, rnd() % 4);
    case 11: return cmp_form(31, rnd() % 8, ra, rb, rnd() % 2 ? 0 : 32);
    case 12: return cr_op(rnd() % 2 ? 193 : 289, rnd() % 32, rnd() % 32, rnd() % 32);  // crxor / creqv
    case 13: return mfcr(rt);
    case 14: return d_form(32, rt, 20, static_cast<int32_t>(rnd() % 16) * 4);  // lwz
    default: return x_form(ra, rt, rb & 31, 824, rc);  // srawi
    }
}

Program make_program(unsigned p) {
    g_seed = 0x9E3779B97F4A7C15ull ^ (static_cast<uint64_t>(p + 1) * 0xD1B54A32D192ED03ull);
    Program prog;
    const unsigned n = 3 + rnd() % 5;
    // Bodies first, terminators after the layout is known.
    std::vector<std::vector<uint32_t>> bodies(n);
    std::vector<int> kind(n);
    std::vector<int> tested(n, -1);  // the field the closing bc should test (-1: any)
    for (unsigned i = 0; i < n; ++i) {
        // The last block rewrites cr0 / cr7 first (so they can be dead before it).
        if (i + 1 == n && rnd() % 4 != 0) {
            bodies[i].push_back(cmp_form(11, 0, 3 + rnd() % 10, 1));
            bodies[i].push_back(cmp_form(10, 7, 3 + rnd() % 10, 2));
        }
        const unsigned m = 1 + rnd() % 4;
        for (unsigned k = 0; k < m; ++k) bodies[i].push_back(body_instruction());
        // Bias towards the fused shape: a compare or record form, a pure op or two, then the branch on it.
        if (rnd() % 4 != 0) {
            const uint32_t f = rnd() % 3 == 0 ? rnd() % 8 : (rnd() % 2 ? 0 : 7);
            const bool record = f == 0 && rnd() % 2;
            bodies[i].push_back(record ? rlwinm(3 + rnd() % 10, 3 + rnd() % 10, 0, 28, 31, true)
                                       : cmp_form(rnd() % 2 ? 11 : 10, f, 3 + rnd() % 10, rnd() % 3));
            if (rnd() % 3 == 0) bodies[i].push_back(d_form(14, 3 + rnd() % 10, 3 + rnd() % 10, 1));
            if (rnd() % 4 != 0) tested[i] = static_cast<int>(f);
        }
        kind[i] = i + 1 == n ? 4 : static_cast<int>(rnd() % 6);  // 0-1 bc, 2 b, 3 fall, 4 blr, 5 bclr/bcctr exit
        if (kind[i] == 4 && i + 1 != n) kind[i] = 0;
    }
    uint32_t at = program_base(p);
    for (unsigned i = 0; i < n; ++i) {
        prog.starts.push_back(at);
        at += static_cast<uint32_t>((bodies[i].size() + (kind[i] == 3 ? 0 : 1)) * 4);
    }
    for (unsigned i = 0; i < n; ++i) {
        auto w = bodies[i];
        const uint32_t here = prog.starts[i] + static_cast<uint32_t>(w.size() * 4);
        const unsigned j = i + 1 + rnd() % (n - i);  // forward target (may be the last block)
        const uint32_t target = prog.starts[std::min(j, n - 1)];
        static constexpr uint32_t kBo[] = {12, 4, 12, 4, 20};
        switch (kind[i]) {
        case 0: case 1: {
            const uint32_t bi = tested[i] >= 0 ? static_cast<uint32_t>(tested[i]) * 4 + rnd() % 3 : rnd() % 32;
            w.push_back(bc(kBo[rnd() % 5], bi, static_cast<int32_t>(target - here)));
            break;
        }
        case 2: w.push_back(b(static_cast<int32_t>(target - here))); break;
        case 3: break;
        case 4: w.push_back(kBlr); break;
        default: {
            const uint32_t bi = tested[i] >= 0 ? static_cast<uint32_t>(tested[i]) * 4 + rnd() % 3 : rnd() % 32;
            w.push_back(rnd() % 2 ? bclr(rnd() % 2 ? 12 : 4, bi) : bcctr(rnd() % 2 ? 12 : 4, bi));
        }
        }
        prog.words.push_back(std::move(w));
        prog.native.push_back(rnd() % 5 != 0);
    }
    return prog;
}

std::map<uint32_t, uint8_t> program_liveness(const Program& prog) {
    std::map<uint32_t, crlive::Block> blocks;
    for (size_t i = 0; i < prog.starts.size(); ++i) blocks[prog.starts[i]] = {prog.words[i], {}};
    return crlive::solve(blocks, {});
}

nwiiu::recomp::NativeBlockOptions flavour_options(unsigned flavour) {
    nwiiu::recomp::NativeBlockOptions o;
    o.batch_accounting = true;
    if (flavour != 1) {
        o.lean_pc = o.lean_pc2 = true;
        o.chain = o.lean_guard = o.fast_guard = o.pinned_args = true;
    }
    return o;
}

struct FixtureStats {
    size_t fused{0}, dead{0}, blocks{0};
};

std::string generate_fixture(FixtureStats* stats) {
    std::string text, table = "\nextern const CrlEntry crl_table[] = {\n";
    unsigned entries = 0;
    for (unsigned p = 0; p < kPrograms; ++p) {
        const Program prog = make_program(p);
        const auto live = program_liveness(prog);
        for (size_t i = 0; i < prog.starts.size(); ++i) {
            if (!prog.native[i]) continue;
            const auto counted = crcode::plan(prog.starts[i], prog.words[i], live.at(prog.starts[i]), {});
            if (stats) {
                stats->fused += counted.fused;
                stats->dead += counted.dead;
                ++stats->blocks;
            }
            for (unsigned f = 0; f < 3; ++f) {
                auto o = flavour_options(f);
                o.cr_live_out[prog.starts[i]] = f == 2 ? 0 : live.at(prog.starts[i]);
                const std::string name = "crl_" + std::to_string(f) + "_" + std::to_string(p) + "_" + std::to_string(i);
                text += nwiiu::recomp::generate_native_block(name, prog.starts[i], prog.words[i], {}, o);
                table += "    {" + std::to_string(p) + ", " + std::to_string(f) + ", " +
                         crcode::hex(prog.starts[i]) + ", &" + name + "},\n";
                ++entries;
            }
        }
    }
    return "// Generated by cr_lazy_test (NWIIU_REGEN_FIXTURE=1). Do not edit.\n"
           "#include \"runtime/cpu_context.h\"\n#include \"runtime/memory.h\"\n"
           "struct CrlEntry { unsigned program; unsigned flavour; unsigned start; "
           "void (*fn)(nwii::runtime::CPUContext&, nwii::runtime::GuestMemory&); };\n" +
           text + table + "};\nextern const unsigned crl_table_size = " + std::to_string(entries) + ";\n";
}

std::string read_file(const char* path) {
    std::ifstream in(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

ExecutionImage& image() {
    static ExecutionImage made = [] {
        nwiiu::analyzer::RpxImage rpx;
        rpx.entry_point = kText;
        rpx.file_info = nwiiu::analyzer::RpxFileInfo{};
        rpx.file_info->core_stack_size = 0x1000;
        nwiiu::analyzer::Section text;
        text.name = ".text";
        text.type = nwiiu::analyzer::kShtProgbits;
        text.flags = nwiiu::analyzer::kShfAlloc | nwiiu::analyzer::kShfExec;
        text.address = kText;
        std::vector<uint32_t> words(kPrograms * kProgramStride / 4, 0x60000000u);
        for (unsigned p = 0; p < kPrograms; ++p) {
            const Program prog = make_program(p);
            for (size_t i = 0; i < prog.starts.size(); ++i)
                for (size_t k = 0; k < prog.words[i].size(); ++k)
                    words[(prog.starts[i] - kText) / 4 + k] = prog.words[i][k];
        }
        for (const uint32_t word : words)
            for (int shift = 24; shift >= 0; shift -= 8) text.data.push_back(static_cast<uint8_t>(word >> shift));
        text.stored_size = static_cast<uint32_t>(text.data.size());
        text.decompressed_size = text.stored_size;
        rpx.sections.push_back(std::move(text));
        auto image = nwii::runtime::make_execution_image(rpx);
        image.memory.map(kData, kDataSize, {true, true, false});
        return image;
    }();
    return made;
}

constexpr std::array<uint32_t, 8> kEdge{0, 1, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, 2, 0xFFFFFFFE, 3};

CPUContext make_cpu(unsigned p, unsigned variant) {
    CPUContext cpu;
    for (auto& g : cpu.gpr) g = (variant & 1) ? kEdge[rnd() % kEdge.size()] : rnd() % 7 - 3;
    if (variant & 2)
        for (auto& g : cpu.gpr) g = rnd();
    cpu.gpr[20] = kData + 0x100;
    for (auto& field : cpu.cr) field = static_cast<uint8_t>(rnd() & 0xF);
    cpu.xer = rnd() & 0x60000000u;  // SO stays 0 (no OE form in the pool)
    cpu.lr = kSentinel;
    cpu.ctr = kSentinel;
    cpu.pc = program_base(p);
    cpu.instruction_count = 1000;
    return cpu;
}

bool same(const CPUContext& a, const CPUContext& b) {
    return a.pc == b.pc && a.instruction_count == b.instruction_count && a.gpr == b.gpr && a.cr == b.cr &&
           a.xer == b.xer && a.lr == b.lr && a.ctr == b.ctr;
}

void reset_data() {
    for (uint32_t i = 0; i < kDataSize; i += 4) image().memory.write32(kData + i, i * 0x01010101u, 0);
}

// Interpreter only, one instruction per slice, to the sentinel.
CPUContext interpret(CPUContext cpu) {
    reset_data();
    Executor executor(image());
    for (int steps = 0; cpu.pc != kSentinel && steps < 1000; ++steps)
        executor.run_slice(cpu, cpu.instruction_count + 1);
    return cpu;
}

// Native blocks where the fixture has one, the interpreter elsewhere.
CPUContext mixed(CPUContext cpu, const std::map<uint32_t, Block>& blocks, size_t* native_runs) {
    reset_data();
    Executor executor(image());
    for (int steps = 0; cpu.pc != kSentinel && steps < 1000; ++steps) {
        const auto found = blocks.find(cpu.pc);
        if (found != blocks.end()) {
            found->second(cpu, image().memory);
            ++*native_runs;
        } else {
            executor.run_slice(cpu, cpu.instruction_count + 1);
        }
    }
    return cpu;
}

void test_differential() {
    FixtureStats stats;
    const std::string fixture = generate_fixture(&stats);
    if (std::getenv("NWIIU_REGEN_FIXTURE") != nullptr) {
        std::ofstream(NWIIU_CRL_FIXTURE_PATH, std::ios::binary) << fixture;
        std::puts("fixture written: rebuild and rerun");
        std::exit(0);
    }
    test::require(read_file(NWIIU_CRL_FIXTURE_PATH) == fixture, "fixture matches the generator (NWIIU_REGEN_FIXTURE=1)");
    std::printf("cr_lazy_test: fixture %zu native blocks, %zu fused, %zu dead\n", stats.blocks, stats.fused, stats.dead);
    test::require(stats.fused >= 60 && stats.dead >= 100, "the functions exercise fused and dead CR writes");
    std::map<std::pair<unsigned, unsigned>, std::map<uint32_t, Block>> tables;
    for (unsigned i = 0; i < crl_table_size; ++i)
        tables[{crl_table[i].program, crl_table[i].flavour}][crl_table[i].start] = crl_table[i].fn;
    size_t runs = 0, native_runs = 0, mutant_runs = 0, mutant_diffs = 0, sentinel = 0;
    for (unsigned p = 0; p < kPrograms; ++p) {
        g_seed = 0xA0761D6478BD642Full ^ (static_cast<uint64_t>(p + 7) * 0xE7037ED1A0B428DBull);
        for (unsigned variant = 0; variant < 4; ++variant)
            for (unsigned rep = 0; rep < 6; ++rep) {
                const CPUContext in = make_cpu(p, variant);
                const CPUContext reference = interpret(in);
                sentinel += reference.pc == kSentinel;
                for (unsigned f = 0; f < 2; ++f) {
                    const CPUContext out = mixed(in, tables[{p, f}], &native_runs);
                    test::require(same(out, reference), "cr-lazy equals the interpreter: program " +
                                                            std::to_string(p) + " flavour " + std::to_string(f));
                    ++runs;
                }
                const CPUContext bad = mixed(in, tables[{p, 2}], &native_runs);
                mutant_diffs += !same(bad, reference);
                ++mutant_runs;
            }
    }
    test::require(sentinel == kPrograms * 24, "every reference run reaches the exit");
    test::require(mutant_diffs > 0, "negative control: live-out forced to 0 differs from the interpreter");
    std::printf("cr_lazy_test: %u functions, %zu native blocks (%zu fused, %zu dead CR writes), %zu runs "
                "(%zu native block executions) equal; mutant differs in %zu / %zu runs\n",
                kPrograms, stats.blocks, stats.fused, stats.dead, runs, native_runs, mutant_diffs, mutant_runs);
}

void test_off_unchanged() {
    // Without a cr_live_out entry the block text is the plain text (the word's off state).
    const Program prog = make_program(3);
    for (size_t i = 0; i < prog.starts.size(); ++i)
        for (unsigned f = 0; f < 2; ++f) {
            auto with = flavour_options(f);
            with.cr_live_out[prog.starts[i] + 4] = 0;  // another block's entry only
            test::require(nwiiu::recomp::generate_native_block("x", prog.starts[i], prog.words[i], {}, flavour_options(f)) ==
                              nwiiu::recomp::generate_native_block("x", prog.starts[i], prog.words[i], {}, with),
                          "blocks without an entry are unchanged");
        }
}
} // namespace

int main() {
    ::setenv("NWIIU_GMEM_FAST", "1", 1);
    test_effects();
    test_solver();
    test_plan();
    test_off_unchanged();
    test_differential();
    std::puts("cr_lazy_test ok");
    return 0;
}
