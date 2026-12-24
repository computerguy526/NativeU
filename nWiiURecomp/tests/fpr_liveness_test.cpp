// nxfprlive (2026-12-24): FPR lane liveness (fpr_liveness.h) for --fpr-live.
//
// 1. fpr_effect on hand-picked words (lanes of scalar single / double forms,
//    paired singles, merges, loads / stores, unknown and trapping forms).
// 2. The solver on synthetic CFGs: straight line, diamond, loop (back edge),
//    self loop, call, indirect exit, unknown successor, relocated branch,
//    sc in the middle, lane precision (lfd keeps ps1 live).
// 3. The table against the interpreter: every modelled form with random
//    registers (aliasing included), run one instruction at a time in the
//    Executor with no natives. With every lane outside `use` re-randomised:
//    all GPR / CR / XER / memory results and every `def` lane must be equal,
//    and every lane outside `def` must still hold its new input. So `use`
//    lists every lane the form reads and `def` only lanes it always writes.
// 4. The generator: --fpr-live off = --fpr-local text byte for byte; on, a
//    chained tail into a successor with dead lanes passes NWII_PIN_PASS_LIVE
//    with the live masks, everything else is unchanged; refused without
//    --fpr-local.
#include "nwiiu/analyzer/rpx.h"
#include "nwiiu/recomp/fpr_liveness.h"
#include "nwiiu/recomp/native_generator.h"
#include "runtime/execution_image.h"
#include "runtime/executor.h"
#include "test_support.h"

#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

using nwiiu::recomp::FprCfgBlock;
using nwiiu::recomp::fpr_block_edges;
using nwiiu::recomp::fpr_effect;
using nwiiu::recomp::fpr_live_in;
using nwiiu::recomp::kFprAll;

namespace {
uint64_t l0(uint32_t r) { return uint64_t{1} << r; }
uint64_t l1(uint32_t r) { return uint64_t{1} << (32 + r); }
uint64_t both(uint32_t r) { return l0(r) | l1(r); }

uint32_t d_form(uint32_t op, uint32_t rt, uint32_t ra, int32_t d) {
    return (op << 26) | (rt << 21) | (ra << 16) | (static_cast<uint32_t>(d) & 0xFFFF);
}
uint32_t x_form(uint32_t op, uint32_t rt, uint32_t ra, uint32_t rb, uint32_t xo) {
    return (op << 26) | (rt << 21) | (ra << 16) | (rb << 11) | (xo << 1);
}
uint32_t a_form(uint32_t op, uint32_t t, uint32_t a, uint32_t b, uint32_t c, uint32_t xo5) {
    return (op << 26) | (t << 21) | (a << 16) | (b << 11) | (c << 6) | (xo5 << 1);
}
uint32_t psq(uint32_t op, uint32_t f, uint32_t ra, bool w, uint32_t i, int32_t d) {
    return (op << 26) | (f << 21) | (ra << 16) | (w ? 1u << 15 : 0u) | (i << 12) | (static_cast<uint32_t>(d) & 0xFFF);
}
uint32_t branch(uint32_t from, uint32_t to, bool link) {
    return (18u << 26) | ((to - from) & 0x03FFFFFCu) | (link ? 1u : 0u);
}
uint32_t bc(uint32_t from, uint32_t to, uint32_t bo, uint32_t bi) {
    return (16u << 26) | (bo << 21) | (bi << 16) | ((to - from) & 0xFFFCu);
}
constexpr uint32_t kBlr = 0x4E800020u;
constexpr uint32_t kBctr = 0x4E800420u;
constexpr uint32_t kSc = 0x44000002u;
uint32_t lfs(uint32_t f, int32_t d) { return d_form(48, f, 20, d); }
uint32_t lfd(uint32_t f, int32_t d) { return d_form(50, f, 20, d); }
uint32_t stfs(uint32_t f, int32_t d) { return d_form(52, f, 20, d); }
uint32_t fadds(uint32_t t, uint32_t a, uint32_t b) { return a_form(59, t, a, b, 0, 21); }
uint32_t fadd(uint32_t t, uint32_t a, uint32_t b) { return a_form(63, t, a, b, 0, 21); }

// ---------------------------------------------------------------- 1. effects
void test_effects() {
    auto eq = [](uint32_t w, uint64_t use, uint64_t def, const char* what) {
        const auto e = fpr_effect(w);
        if (e.use != use || e.def != def)
            std::fprintf(stderr, "%s: use %016llX def %016llX\n", what, static_cast<unsigned long long>(e.use),
                         static_cast<unsigned long long>(e.def));
        test::require(e.use == use && e.def == def, what);
    };
    eq(lfs(3, 0), 0, both(3), "lfs writes both lanes");
    eq(lfd(3, 0), 0, l0(3), "lfd writes ps0 only");
    eq(stfs(4, 8), l0(4), 0, "stfs reads ps0");
    eq(fadds(1, 2, 3), l0(2) | l0(3), both(1), "fadds: ps0 of a, b; both lanes of t");
    eq(fadd(1, 2, 3), l0(2) | l0(3), l0(1), "fadd: ps0 of t only");
    eq(a_form(59, 1, 2, 0, 3, 25), l0(2) | l0(3), both(1), "fmuls reads frc");
    eq(a_form(63, 1, 2, 4, 3, 29), l0(2) | l0(3) | l0(4), l0(1), "fmadd");
    eq(a_form(63, 1, 2, 4, 3, 23), l0(2) | l0(3) | l0(4), l0(1), "fsel");
    eq(x_form(63, 0, 5, 6, 0) | (2u << 23), l0(5) | l0(6), 0, "fcmpu");
    eq(x_form(63, 7, 0, 8, 12), l0(8), both(7), "frsp writes both lanes");
    eq(x_form(63, 7, 0, 8, 72), l0(8), l0(7), "fmr ps0");
    eq(x_form(4, 1, 2, 3, 592), l1(2) | l0(3), both(1), "ps_merge10");
    eq(x_form(4, 1, 2, 3, 560), l0(2) | l1(3), both(1), "ps_merge01");
    eq(a_form(4, 1, 2, 3, 4, 10), l0(2) | l1(3) | l1(4), both(1), "ps_sum0");
    eq(a_form(4, 1, 2, 0, 4, 12), both(2) | l0(4), both(1), "ps_muls0");
    eq(a_form(4, 1, 2, 3, 4, 29), both(2) | both(3) | both(4), both(1), "ps_madd");
    eq(psq(56, 5, 20, true, 0, 0), 0, both(5), "psq_l W still writes ps1");
    eq(psq(60, 5, 20, false, 0, 0), both(5), 0, "psq_st");
    eq(x_form(31, 3, 20, 21, 983), l0(3), 0, "stfiwx");
    eq(x_form(31, 3, 20, 21, 535), 0, both(3), "lfsx");
    eq(x_form(4, 1, 2, 3, 0), kFprAll, 0, "ps_cmpu0 (not modelled) = everything");
    eq(x_form(4, 1, 2, 3, 6), kFprAll, 0, "psq_lx = everything");
    eq(a_form(63, 1, 2, 3, 4, 31), kFprAll, 0, "fnmadd (not modelled) = everything");
    eq(x_form(63, 0, 2, 3, 32), kFprAll, 0, "fcmpo (not modelled) = everything");
    eq(kSc, kFprAll, 0, "sc = everything");
    eq(x_form(31, 4, 3, 4, 4), kFprAll, 0, "tw = everything");
    eq(d_form(3, 4, 3, 0), kFprAll, 0, "twi = everything");
    eq(d_form(32, 3, 20, 8), 0, 0, "lwz: no FPR");
    eq(d_form(14, 3, 3, 1), 0, 0, "addi: no FPR");
    // Summary: a def before the use hides it.
    const std::vector<uint32_t> words{lfs(1, 0), fadds(2, 1, 3), fadd(3, 2, 2)};
    const auto s = nwiiu::recomp::fpr_summary(words);
    test::require(s.use == l0(3) && s.def == (both(1) | both(2) | l0(3)), "summary: upward-exposed uses only");
    test::require(nwiiu::recomp::fpr_block_live_in(words, both(3) | l1(9)) == (l0(3) | l1(3) | l1(9)),
                  "block live-in: ps1 of f3 passes fadd");
}

// ---------------------------------------------------------------- 2. solver
constexpr uint32_t kA = 0x02000000;

struct Cfg {
    std::map<uint32_t, FprCfgBlock> blocks;
    void add(uint32_t start, std::vector<uint32_t> words, std::map<uint32_t, uint32_t> overrides = {}) {
        FprCfgBlock b;
        b.edges = fpr_block_edges(start, words, overrides);
        b.words = std::move(words);
        blocks.emplace(start, std::move(b));
    }
};

void test_solver() {
    const uint32_t exit = 0x03000000;  // not a block: everything live
    {  // straight line: A writes f1 (dead at B), f2 read by B
        Cfg c;
        const uint32_t b = kA + 0x100;
        c.add(kA, {lfs(1, 0), lfs(2, 4), branch(kA + 8, b, false)});
        c.add(b, {lfs(1, 8), fadds(3, 2, 1), stfs(3, 0), lfs(2, 0), lfs(3, 0), branch(b + 20, exit, false)});
        const auto live = fpr_live_in(c.blocks);
        test::require((live.at(b) & both(1)) == 0 && (live.at(b) & both(2)) == l0(2) && (live.at(b) & both(3)) == 0,
                      "straight: f1 dead, f2 ps0 live, f3 dead at B");
        test::require((live.at(b) & l1(2)) == 0, "straight: f2 ps1 dead (lfs rewrites it before the exit)");
        test::require((live.at(kA) & (both(1) | both(2))) == 0 && (live.at(kA) & l1(9)) != 0,
                      "straight: A's live-in = everything but what A writes");
    }
    {  // diamond: A -> {B, C} -> D; B writes f2, C does not; D overwrites f2 after reading it
        Cfg c;
        const uint32_t cc = kA + 0x200, d = kA + 0x300;
        c.add(kA, {lfs(5, 0), bc(kA + 4, cc, 12, 2)});  // B = the fall-through at kA + 8
        c.add(kA + 8, {lfs(2, 0), branch(kA + 12, d, false)});
        c.add(cc, {lfs(6, 0), branch(cc + 4, d, false)});
        c.add(d, {fadds(7, 2, 5), lfs(2, 0), lfs(5, 0), lfs(6, 0), lfs(7, 0), branch(d + 20, exit, false)});
        const auto live = fpr_live_in(c.blocks);
        test::require((live.at(d) & both(2)) == l0(2) && (live.at(d) & both(6)) == 0, "diamond: D reads f2, not f6");
        test::require((live.at(kA + 8) & both(2)) == 0, "diamond: B writes f2 first");
        test::require((live.at(cc) & both(2)) == l0(2) && (live.at(cc) & both(6)) == 0, "diamond: C passes f2");
        test::require((live.at(kA) & both(2)) == l0(2) && (live.at(kA) & both(5)) == 0,
                      "diamond: f2 live at A through C; f5 written by A");
    }
    {  // loop: A -> L (reads f3, writes f3, f4; bdnz L) -> E (writes f4, reads f3)
        Cfg c;
        const uint32_t loop = kA + 0x100, e = kA + 0x10C;
        c.add(kA, {lfs(3, 0), branch(kA + 4, loop, false)});
        c.add(loop, {fadds(3, 3, 3), lfs(4, 4), bc(loop + 8, loop, 16, 0)});
        c.add(e, {lfs(4, 8), fadds(1, 3, 4), stfs(1, 0), lfs(1, 0), lfs(3, 0), lfs(4, 0),
                  branch(e + 24, exit, false)});
        const auto live = fpr_live_in(c.blocks);
        test::require((live.at(loop) & both(3)) == l0(3), "loop: f3 ps0 live at the loop head (read first)");
        test::require((live.at(loop) & both(4)) == 0, "loop: f4 dead at the head (written every pass, E rewrites)");
        test::require((live.at(kA) & both(3)) == 0, "loop: A writes f3");
    }
    {  // self loop without exit-side writes: everything except its own defs stays live (fixpoint terminates)
        Cfg c;
        c.add(kA, {lfs(1, 0), bc(kA + 4, kA, 16, 0)});
        c.add(kA + 8, {branch(kA + 8, exit, false)});
        const auto live = fpr_live_in(c.blocks);
        test::require(live.at(kA) == (kFprAll & ~both(1)), "self loop: everything but f1");
    }
    {  // call: everything live at the bl, even if the callee and the return block write f1 first
        Cfg c;
        const uint32_t callee = kA + 0x100;
        c.add(kA, {lfs(2, 0), branch(kA + 4, callee, true)});
        c.add(callee, {lfs(1, 0), lfs(2, 0), kBlr});
        const auto live = fpr_live_in(c.blocks);
        test::require(live.at(kA) == (kFprAll & ~both(2)), "call: everything live at a bl");
        test::require(live.at(callee) == (kFprAll & ~(both(1) | both(2))), "blr: everything live");
    }
    {  // indirect jump, unknown successor, relocated branch, sc in the middle
        Cfg c;
        c.add(kA, {lfs(2, 0), kBctr});
        c.add(kA + 0x100, {lfs(2, 0), branch(kA + 0x104, exit, false)});
        c.add(kA + 0x200, {lfs(2, 0), branch(kA + 0x204, kA + 0x300, false)}, {{kA + 0x204, kA + 0x380}});
        c.add(kA + 0x300, {lfs(1, 0), lfs(2, 0), lfs(3, 0), branch(kA + 0x30C, exit, false)});
        c.add(kA + 0x400, {lfs(2, 0), kSc, lfs(1, 0), branch(kA + 0x40C, kA + 0x300, false)});
        const auto live = fpr_live_in(c.blocks);
        test::require(live.at(kA) == (kFprAll & ~both(2)), "bctr: everything live");
        test::require(live.at(kA + 0x100) == (kFprAll & ~both(2)), "unknown successor: everything live");
        test::require(live.at(kA + 0x200) == (kFprAll & ~both(2)), "relocated branch: everything live");
        test::require((live.at(kA + 0x300) & (both(1) | both(2) | both(3))) == 0, "the target itself kills f1-f3");
        test::require(live.at(kA + 0x400) == (kFprAll & ~both(2)), "sc: everything live past the defs before it");
    }
    {  // lane precision: lfd writes ps0, ps1 stays live through it
        Cfg c;
        const uint32_t b = kA + 0x100;
        c.add(kA, {lfs(1, 0), branch(kA + 4, b, false)});
        c.add(b, {lfd(1, 0), branch(b + 4, exit, false)});
        const auto live = fpr_live_in(c.blocks);
        test::require((live.at(b) & both(1)) == l1(1), "lfd: ps1 live, ps0 dead");
    }
    {  // edges
        const auto e = fpr_block_edges(kA, std::vector<uint32_t>{lfs(1, 0), bc(kA + 4, kA + 0x40, 12, 2)});
        test::require(!e.exits_all && e.successors == std::vector<uint32_t>{kA + 0x40, kA + 8}, "bc: taken + fall-through");
        test::require(fpr_block_edges(kA, std::vector<uint32_t>{lfs(1, 0)}).successors == std::vector<uint32_t>{kA + 4},
                      "no terminator: fall-through");
        test::require(fpr_block_edges(kA, std::vector<uint32_t>{bc(kA, kA + 0x40, 12, 2) | 1}).exits_all, "bcl: everything");
        test::require(fpr_block_edges(kA, std::vector<uint32_t>{branch(kA, kA + 0x40, false), lfs(1, 0)}).exits_all,
                      "branch before the last word: everything");
    }
}

// ---------------------------------------------------------------- 3. table vs the interpreter
constexpr uint32_t kText = 0x02400000;
constexpr uint32_t kData = 0x10000000;
constexpr uint32_t kDataSize = 0x1000;
constexpr uint32_t kBase = kData + 0x400;

uint64_t g_seed = 0x9E3779B97F4A7C15ull;
uint64_t next_random() {
    g_seed ^= g_seed << 13;
    g_seed ^= g_seed >> 7;
    g_seed ^= g_seed << 17;
    return g_seed;
}
uint32_t freg() { return static_cast<uint32_t>(next_random() % 8); }  // small pool: aliasing happens
uint64_t random_double() {
    switch (next_random() % 3) {
    case 0: return std::bit_cast<uint64_t>(static_cast<double>(static_cast<int32_t>(next_random())) / 4096.0);
    case 1: return std::bit_cast<uint64_t>(static_cast<double>(std::bit_cast<float>(
                static_cast<uint32_t>(next_random() % 0x7F000000u) | (next_random() & 1 ? 0x80000000u : 0u))));
    default: return (next_random() & 0x3FFFFFFFFFFFFFFFull) | 0x3000000000000000ull;
    }
}

std::vector<uint32_t> table_words() {
    std::vector<uint32_t> w;
    for (int k = 0; k < 6; ++k) {
        const uint32_t t = freg(), a = freg(), b = freg(), c = freg();
        const int32_t d = static_cast<int32_t>(next_random() % 64) * 8;
        const uint32_t up = 20;  // update forms: rA = r20, never rT (FPR numbers are another file)
        for (uint32_t op : {48u, 49u, 50u, 51u, 52u, 53u, 54u, 55u}) w.push_back(d_form(op, t, up, d));
        for (uint32_t xo : {535u, 567u, 599u, 631u, 663u, 695u, 727u, 759u, 983u}) w.push_back(x_form(31, t, up, 21, xo));
        w.push_back(psq(56, t, 20, false, 0, d));
        w.push_back(psq(56, t, 20, true, 2, d));
        w.push_back(psq(57, t, 20, false, 3, d));
        w.push_back(psq(60, t, 20, false, 0, d));
        w.push_back(psq(60, t, 20, true, 4, d));
        w.push_back(psq(61, t, 20, false, 5, d));
        w.push_back(x_form(59, t, 0, b, 24));  // fres
        for (uint32_t xo5 : {18u, 20u, 21u}) w.push_back(a_form(59, t, a, b, 0, xo5));
        w.push_back(a_form(59, t, a, 0, c, 25));
        for (uint32_t xo5 : {28u, 29u, 30u}) w.push_back(a_form(59, t, a, b, c, xo5));
        for (uint32_t xo5 : {18u, 20u, 21u}) w.push_back(a_form(63, t, a, b, 0, xo5));
        w.push_back(a_form(63, t, a, 0, c, 25));
        for (uint32_t xo5 : {23u, 28u, 29u, 30u}) w.push_back(a_form(63, t, a, b, c, xo5));
        w.push_back(x_form(63, (t & 7) << 2, a, b, 0));  // fcmpu crf t&7
        for (uint32_t xo : {40u, 72u, 136u, 264u, 14u, 15u, 26u, 12u}) w.push_back(x_form(63, t, 0, b, xo));
        for (uint32_t xo : {528u, 560u, 592u, 624u}) w.push_back(x_form(4, t, a, b, xo));
        for (uint32_t xo : {40u, 72u, 136u, 264u, 24u, 26u}) w.push_back(x_form(4, t, 0, b, xo));
        w.push_back(x_form(4, (t & 7) << 2, a, b, 32));  // ps_cmpo0
        for (uint32_t xo5 : {18u, 20u, 21u}) w.push_back(a_form(4, t, a, b, 0, xo5));
        for (uint32_t xo5 : {12u, 13u, 25u}) w.push_back(a_form(4, t, a, 0, c, xo5));
        for (uint32_t xo5 : {10u, 11u, 14u, 15u, 23u, 28u, 29u, 30u, 31u}) w.push_back(a_form(4, t, a, b, c, xo5));
        w.push_back(d_form(32, 3, 20, d));  // lwz
        w.push_back(d_form(14, 5, 3, 7));   // addi
    }
    return w;
}

nwii::runtime::ExecutionImage& image(const std::vector<uint32_t>& words) {
    static nwii::runtime::ExecutionImage made = [&] {
        nwiiu::analyzer::RpxImage rpx;
        rpx.entry_point = kText;
        rpx.file_info = nwiiu::analyzer::RpxFileInfo{};
        rpx.file_info->core_stack_size = 0x1000;
        nwiiu::analyzer::Section text;
        text.name = ".text";
        text.type = nwiiu::analyzer::kShtProgbits;
        text.flags = nwiiu::analyzer::kShfAlloc | nwiiu::analyzer::kShfExec;
        text.address = kText;
        for (const uint32_t word : words) {
            for (const uint32_t w : {word, 0x60000000u})
                for (int shift = 24; shift >= 0; shift -= 8) text.data.push_back(static_cast<uint8_t>(w >> shift));
        }
        text.stored_size = static_cast<uint32_t>(text.data.size());
        text.decompressed_size = text.stored_size;
        rpx.sections.push_back(std::move(text));
        auto image = nwii::runtime::make_execution_image(rpx);
        image.memory.map(kData, kDataSize, {true, true, false});
        return image;
    }();
    return made;
}

struct Run {
    nwii::runtime::CPUContext cpu;
    std::array<uint32_t, kDataSize / 4> data{};
    bool faulted{};
};

Run run_one(nwii::runtime::ExecutionImage& img, uint32_t pc, const nwii::runtime::CPUContext& in,
            const std::array<uint32_t, kDataSize / 4>& data) {
    for (uint32_t i = 0; i < kDataSize / 4; ++i) img.memory.write32(kData + i * 4, data[i], 0);
    Run r;
    r.cpu = in;
    r.cpu.pc = pc;
    r.cpu.instruction_count = 100;
    nwii::runtime::Executor executor(img);
    const auto slice = executor.run_slice(r.cpu, 101);
    r.faulted = slice.terminal && slice.terminal->category == nwii::runtime::StopCategory::guest_fault;
    for (uint32_t i = 0; i < kDataSize / 4; ++i) r.data[i] = img.memory.read32(kData + i * 4, 0);
    return r;
}

void test_table() {
    const auto words = table_words();
    auto& img = image(words);
    size_t checked = 0, perturbed_lanes = 0;
    for (size_t i = 0; i < words.size(); ++i) {
        const uint32_t pc = kText + static_cast<uint32_t>(i) * 8;
        const auto effect = fpr_effect(words[i]);
        test::require(effect.use != kFprAll, "every word of the table is modelled");
        for (int rep = 0; rep < 6; ++rep) {
            nwii::runtime::CPUContext in{};
            for (auto& g : in.gpr) g = static_cast<uint32_t>(next_random());
            in.gpr[20] = kBase;
            in.gpr[21] = 0x40;
            for (auto& f : in.fpr)
                for (auto& lane : f) lane = random_double();
            for (auto& field : in.cr) field = static_cast<uint8_t>(next_random() & 0xF);
            in.gqr = {0, 0, 0x40004, 0x50005, 0x60006, 0x70007, 0x03040304, 0};
            std::array<uint32_t, kDataSize / 4> data{};
            for (auto& d : data)
                d = std::bit_cast<uint32_t>(static_cast<float>(static_cast<int32_t>(next_random() % 100000)) / 37.0f);
            const Run base = run_one(img, pc, in, data);
            test::require(!base.faulted && base.cpu.pc == pc + 4, "table word runs: " + std::to_string(i));
            nwii::runtime::CPUContext moved = in;
            for (uint32_t lane = 0; lane < 64; ++lane) {
                if (effect.use & (uint64_t{1} << lane)) continue;
                moved.fpr[lane & 31][lane >> 5] = random_double() ^ 0x0000000000000F00ull;
                ++perturbed_lanes;
            }
            const Run got = run_one(img, pc, moved, data);
            bool ok = !got.faulted && got.cpu.pc == base.cpu.pc && got.cpu.gpr == base.cpu.gpr &&
                      got.cpu.cr == base.cpu.cr && got.cpu.xer == base.cpu.xer && got.data == base.data;
            for (uint32_t lane = 0; lane < 64 && ok; ++lane) {
                const uint32_t r = lane & 31, l = lane >> 5;
                if (effect.def & (uint64_t{1} << lane)) ok = got.cpu.fpr[r][l] == base.cpu.fpr[r][l];
                else if (!(effect.use & (uint64_t{1} << lane))) ok = got.cpu.fpr[r][l] == moved.fpr[r][l];
                if (!ok)
                    std::fprintf(stderr, "word %08X lane f%u[%u]: got %016llX base %016llX moved-in %016llX\n", words[i], r,
                                 l, static_cast<unsigned long long>(got.cpu.fpr[r][l]),
                                 static_cast<unsigned long long>(base.cpu.fpr[r][l]),
                                 static_cast<unsigned long long>(moved.fpr[r][l]));
            }
            if (!ok) std::fprintf(stderr, "word %08X: result depends on an unlisted lane or misses a def\n", words[i]);
            test::require(ok, "use / def of " + std::to_string(i) + " agree with the interpreter");
            ++checked;
        }
    }
    std::printf("fpr_liveness_test: %zu words, %zu runs checked against the interpreter (%zu lanes re-randomised)\n",
                words.size(), checked, perturbed_lanes);
}

// ---------------------------------------------------------------- 4. generator
nwiiu::recomp::NativeBlockOptions options(bool fpr, bool live) {
    nwiiu::recomp::NativeBlockOptions o;
    o.batch_accounting = o.lean_pc = true;
    o.chain = o.lean_guard = o.fast_guard = o.pinned_args = true;
    o.fault_access = o.leaf_blocks = true;
    o.lean_pc2 = o.psq_gqr0 = true;
    o.lean_chain = true;
    o.fpr_local = fpr;
    o.fpr_live = live;
    return o;
}

void test_generator() {
    const uint32_t a = kText, b = kText + 0x100;
    const std::vector<uint32_t> wa{lfs(1, 0), lfs(2, 4), fadds(3, 1, 2), stfs(3, 8), branch(a + 16, b, false)};
    const std::vector<uint32_t> wb{lfs(1, 0), fadds(4, 2, 1), stfs(4, 0), lfs(3, 4), lfs(2, 8),
                                   branch(b + 20, 0x03000000, false)};
    auto with_target = [&](nwiiu::recomp::NativeBlockOptions o) {
        o.chain_targets.emplace(b, nwiiu::recomp::ChainTarget{static_cast<uint32_t>(wb.size()), "blk_b"});
        return o;
    };
    Cfg c;
    c.add(a, wa);
    c.add(b, wb);
    auto live = with_target(options(true, true));
    live.fpr_live_in = fpr_live_in(c.blocks);
    const uint64_t mask = live.fpr_live_in.at(b);
    test::require((mask & both(1)) == 0 && (mask & both(2)) == l0(2) && (mask & both(3)) == 0 && (mask & l1(9)),
                  "b: f2 ps0 live, f1 / f3 / f2 ps1 dead, untouched lanes live");
    const auto local_text = nwiiu::recomp::generate_native_block("blk_a", a, wa, {}, with_target(options(true, false)));
    auto off = with_target(options(true, false));
    off.fpr_live_in = live.fpr_live_in;  // masks present but the word off: no effect
    test::require(nwiiu::recomp::generate_native_block("blk_a", a, wa, {}, off) == local_text,
                  "--fpr-live off: the --fpr-local text byte for byte");
    const auto live_text = nwiiu::recomp::generate_native_block("blk_a", a, wa, {}, live);
    char expect[96];
    std::snprintf(expect, sizeof expect, "NWII_MUSTTAIL return blk_b_p(NWII_PIN_PASS_LIVE(0x%08Xu, 0x%08Xu));",
                  static_cast<uint32_t>(mask), static_cast<uint32_t>(mask >> 32));
    test::require(live_text.find(expect) != std::string::npos, std::string("live tail emitted: ") + expect);
    test::require(local_text.find("blk_b_p(NWII_PIN_PASS);") != std::string::npos, "the --fpr-local tail");
    std::string mapped = live_text;
    mapped.replace(mapped.find(expect), std::strlen(expect), "NWII_MUSTTAIL return blk_b_p(NWII_PIN_PASS);");
    test::require(mapped == local_text, "nothing else changes");
    // A successor with every lane live (or missing from the map) keeps NWII_PIN_PASS.
    auto all = live;
    all.fpr_live_in.erase(b);
    test::require(nwiiu::recomp::generate_native_block("blk_a", a, wa, {}, all) == local_text, "unknown live-in = full pass");
    // Integer blocks (not FPR-local) keep their text.
    const std::vector<uint32_t> integer{d_form(32, 3, 20, 8), d_form(14, 3, 3, 1), branch(a + 8, b, false)};
    test::require(nwiiu::recomp::generate_native_block("blk_a", a, integer, {}, live) ==
                      nwiiu::recomp::generate_native_block("blk_a", a, integer, {}, with_target(options(true, false))),
                  "integer blocks: --fpr-live changes nothing");
    bool refused = false;
    try {
        (void)nwiiu::recomp::generate_native_block("blk_a", a, wa, {}, with_target(options(false, true)));
    } catch (const std::invalid_argument&) {
        refused = true;
    }
    test::require(refused, "--fpr-live without --fpr-local is refused");
}
}  // namespace

int main() {
    test_table();
    test_effects();
    test_solver();
    test_generator();
    std::puts("fpr_liveness_test ok");
    return 0;
}
