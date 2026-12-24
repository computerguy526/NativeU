// nxfprlive (2026-12-24): --fpr-live (chained tails write back only the FPR lanes live at the successor)
// against the interpreter.
//
// Random programs (fixed seeds at fixture time): 4-7 blocks of random FP work (scalar single / double
// arithmetic, fused forms, bit forms, frsp, fsel, compares, paired singles incl. sum / merge / madd,
// lfs / lfd / psq_l loads, stfs / stfd / psq_st stores) over f0-f9, so values are killed, reused and
// carried, joined by forward jumps, diamonds on input bits (andi. + beq), at most one loop (bdnz, CTR
// 1-3 from the inputs) and calls to a callee block that returns with blr. The last block leaves the
// program (b to an unmapped address: everything live, the run stops on the fetch fault).
// Each program is generated in three flavours with the hot-build options (pinned + fault + leaf +
// lean-chain + lean-pc2 + psq-gqr0 + fpr-local):
//   local   --fpr-local alone (every dirty lane written back at every exit);
//   live    + --fpr-live with the masks of fpr_liveness.h over the program's CFG;
//   mutant  (negative control, programs with a candidate) the live masks with one lane removed that is
//           live at a successor and written by one of its predecessors: must differ from the interpreter.
// Every block is registered as a pinned native and the executor chains them directly (one dispatch per
// chain until a blr / budget / bail). Inputs vary per seed: random finite FPRs, input bits for the
// diamonds, CTR, data; one variant in four quantizes GQR0 so a psq leaves at its helper arm (leaf bail
// with dirty lanes, the interpreter goes on). pc, count, GPRs, FPRs (both lanes), CR, XER, LR, CTR,
// memory and the fault must equal the interpreter's; only values that are a NaN on both sides may differ
// (which NaN two NaN operands give is compiler-defined, as in fpr_local_test).
//
// Regenerate the fixture: NWIIU_REGEN_FIXTURE=1 ./fpr_live_test, rebuild.
#include "nwiiu/analyzer/rpx.h"
#include "nwiiu/recomp/fpr_liveness.h"
#include "nwiiu/recomp/native_generator.h"
#include "runtime/execution_image.h"
#include "runtime/executor.h"
#include "runtime/fault_table.h"
#include "runtime/memory_commit.h"
#include "test_support.h"

#include <sys/mman.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <string>
#include <vector>

using nwii::runtime::CPUContext;
using nwii::runtime::Executor;
using nwii::runtime::GuestMemory;
using Block = void (*)(CPUContext&, GuestMemory&);
using Pinned = void (*)();

struct FvBlock {
    unsigned program;
    unsigned flavour;
    unsigned start;
    unsigned count;
    Block entry;
    Pinned pinned;
};
extern const FvBlock fv_blocks[];
extern const unsigned fv_blocks_size;

namespace {
constexpr uint32_t kText = 0x02400000;
constexpr uint32_t kProgramStride = 0x800;
constexpr unsigned kPrograms = 16;
constexpr unsigned kMutants = 6;
constexpr uint32_t kExit = 0x02500000;  // unmapped, in b range
constexpr uint32_t kData = 0x10000000;
constexpr uint32_t kDataSize = 0x1000;
constexpr uint32_t kBase = kData + 0x400;  // r20: loads at +0..0x3F8, stores at +0x400..0x7F8
constexpr uint64_t kGranule = 0x10000;
enum Flavour : unsigned { kLocal = 0, kLive = 1, kMutant = 2 };

// ---------------------------------------------------------------- encodings
uint32_t d_form(uint32_t op, uint32_t rt, uint32_t ra, int32_t d) {
    return (op << 26) | (rt << 21) | (ra << 16) | (static_cast<uint32_t>(d) & 0xFFFF);
}
uint32_t x_form(uint32_t op, uint32_t rt, uint32_t ra, uint32_t rb, uint32_t xo) {
    return (op << 26) | (rt << 21) | (ra << 16) | (rb << 11) | (xo << 1);
}
uint32_t a_form(uint32_t op, uint32_t t, uint32_t a, uint32_t b, uint32_t c, uint32_t xo5) {
    return (op << 26) | (t << 21) | (a << 16) | (b << 11) | (c << 6) | (xo5 << 1);
}
uint32_t psq(uint32_t op, uint32_t f, uint32_t ra, bool w, int32_t d) {
    return (op << 26) | (f << 21) | (ra << 16) | (w ? 1u << 15 : 0u) | (static_cast<uint32_t>(d) & 0xFFF);
}
uint32_t branch(uint32_t from, uint32_t to, bool link) {
    return (18u << 26) | ((to - from) & 0x03FFFFFCu) | (link ? 1u : 0u);
}
uint32_t bc(uint32_t from, uint32_t to, uint32_t bo, uint32_t bi) {
    return (16u << 26) | (bo << 21) | (bi << 16) | ((to - from) & 0xFFFCu);
}
constexpr uint32_t kBlr = 0x4E800020u;

// ---------------------------------------------------------------- programs
struct Rng {
    uint64_t s;
    uint64_t next() {
        s ^= s << 13;
        s ^= s >> 7;
        s ^= s << 17;
        return s;
    }
    uint32_t below(uint32_t n) { return static_cast<uint32_t>(next() % n); }
};

struct ProgBlock {
    uint32_t start{};
    std::vector<uint32_t> words;
};
struct Program {
    std::vector<ProgBlock> blocks;  // the callee (if any) last
};

uint32_t random_op(Rng& r) {
    const uint32_t t = r.below(10), a = r.below(10), b = r.below(10), c = r.below(10);
    const int32_t ld = static_cast<int32_t>(r.below(127)) * 8;       // 8-aligned, inside the load half
    const int32_t st = 0x400 + static_cast<int32_t>(r.below(127)) * 8;
    switch (r.below(30)) {
    case 0: case 1: return d_form(48, t, 20, ld);                      // lfs
    case 2: return d_form(50, t, 20, ld);                              // lfd
    case 3: return d_form(52, t, 20, st);                              // stfs
    case 4: return d_form(54, t, 20, st);                              // stfd
    case 5: return a_form(59, t, a, b, 0, 21);                         // fadds
    case 6: return a_form(59, t, a, b, 0, 20);                         // fsubs
    case 7: return a_form(59, t, a, 0, c, 25);                         // fmuls
    case 8: return a_form(59, t, a, b, c, 29);                         // fmadds
    case 9: return a_form(59, t, a, b, c, 30);                         // fnmsubs
    case 10: return a_form(63, t, a, b, 0, 21);                        // fadd
    case 11: return a_form(63, t, a, 0, c, 25);                        // fmul
    case 12: return a_form(63, t, a, b, c, 28);                        // fmsub
    case 13: return x_form(63, t, 0, b, 72);                           // fmr
    case 14: return x_form(63, t, 0, b, 40);                           // fneg
    case 15: return x_form(63, t, 0, b, 12);                           // frsp
    case 16: return a_form(63, t, a, b, c, 23);                        // fsel
    case 17: return x_form(63, (1 + r.below(7)) << 2, a, b, 0);        // fcmpu cr1-7
    case 18: return a_form(4, t, a, b, 0, 21);                         // ps_add
    case 19: return a_form(4, t, a, 0, c, 25);                         // ps_mul
    case 20: return a_form(4, t, a, b, c, 29);                         // ps_madd
    case 21: return a_form(4, t, a, b, c, 10);                         // ps_sum0
    case 22: return x_form(4, t, a, b, 528 + 32 * r.below(4));         // ps_merge00/01/10/11
    case 23: return x_form(4, t, 0, b, 72);                            // ps_mr
    case 24: return a_form(4, t, a, 0, c, 12);                         // ps_muls0
    case 25: case 26: return psq(56, t, 20, r.below(4) == 0, ld);      // psq_l (GQR0)
    case 27: return psq(60, t, 20, r.below(4) == 0, st);               // psq_st (GQR0)
    case 28: return a_form(59, t, a, b, 0, 18);                        // fdivs
    default: return d_form(14, 5, 5, 1);                               // addi r5, r5, 1
    }
}

Program make_program(unsigned index) {
    Rng r{0xA0761D6478BD642Full ^ (uint64_t{index + 1} * 0x9E3779B97F4A7C15ull)};
    const uint32_t base = kText + index * kProgramStride;
    const unsigned n = 4 + r.below(4);
    const bool has_callee = r.below(2) == 0;
    enum Kind { kFall, kJump, kDiamond, kLoop, kCall, kLast };
    std::vector<Kind> kind(n, kFall);
    std::vector<unsigned> target(n, 0);
    bool loop = false;
    for (unsigned i = 0; i + 1 < n; ++i) {
        const uint32_t pick = r.below(10);
        if (pick >= 3 && pick <= 4 && i + 2 < n) {
            kind[i] = kJump;
            target[i] = i + 2 + r.below(n - i - 2);
        } else if (pick >= 5 && pick <= 7 && i + 2 < n) {
            kind[i] = kDiamond;
            target[i] = i + 2 + r.below(n - i - 2);
        } else if (pick == 8 && !loop && i >= 1) {
            kind[i] = kLoop;
            target[i] = r.below(i + 1);
            loop = true;
        } else if (pick == 9 && has_callee) {
            kind[i] = kCall;
        }
    }
    kind[n - 1] = kLast;
    // Loop bodies must not hold another back edge (only one loop) nor a call (the callee could be
    // re-entered, fine, but keep CTR to the loop alone: no other bdnz exists).
    std::vector<std::vector<uint32_t>> bodies(n + (has_callee ? 1 : 0));
    for (auto& body : bodies) {
        const unsigned ops = 2 + r.below(6);
        for (unsigned k = 0; k < ops; ++k) body.push_back(random_op(r));
    }
    const auto tail_words = [&](unsigned i) -> unsigned {
        return kind[i] == kFall ? 0 : kind[i] == kDiamond ? 2 : 1;
    };
    Program p;
    uint32_t at = base;
    for (unsigned i = 0; i < n; ++i) {
        p.blocks.push_back({at, {}});
        at += static_cast<uint32_t>((bodies[i].size() + tail_words(i)) * 4);
    }
    const uint32_t callee = at;
    if (has_callee) p.blocks.push_back({callee, {}});
    for (unsigned i = 0; i < n; ++i) {
        auto& w = p.blocks[i].words;
        w = bodies[i];
        const uint32_t pc = p.blocks[i].start + static_cast<uint32_t>(w.size() * 4);
        switch (kind[i]) {
        case kFall: break;
        case kJump: w.push_back(branch(pc, p.blocks[target[i]].start, false)); break;
        case kDiamond:
            w.push_back((28u << 26) | (3u << 21) | (0u << 16) | (1u << r.below(16)));  // andi. r0, r3, bit
            w.push_back(bc(pc + 4, p.blocks[target[i]].start, 12, 2));             // beq
            break;
        case kLoop: w.push_back(bc(pc, p.blocks[target[i]].start, 16, 0)); break;  // bdnz
        case kCall: w.push_back(branch(pc, callee, true)); break;
        case kLast: w.push_back(branch(pc, kExit, false)); break;
        }
    }
    if (has_callee) {
        auto& w = p.blocks.back().words;
        w = bodies[n];
        w.push_back(kBlr);
    }
    test::require(at + (has_callee ? bodies[n].size() * 4 + 4 : 0) <= base + kProgramStride, "program fits its stride");
    return p;
}

std::map<uint32_t, nwiiu::recomp::FprCfgBlock> cfg_of(const Program& p) {
    std::map<uint32_t, nwiiu::recomp::FprCfgBlock> cfg;
    for (const auto& b : p.blocks) {
        nwiiu::recomp::FprCfgBlock node;
        node.words = b.words;
        node.edges = nwiiu::recomp::fpr_block_edges(b.start, b.words);
        cfg.emplace(b.start, std::move(node));
    }
    return cfg;
}

// The mutant: a lane live at some block T and written (dirty) by a predecessor S that chains into T
// directly. Removing it from T's live-in drops the write-back of a value T reads. To make the control
// observable on every path through T, T's first use of the lane must be a store (stfs / stfd / psq_st)
// with no earlier write in T: plain liveness also counts reads whose results die (no faint-variable
// analysis), and dropping such a lane changes nothing visible.
struct Mutation {
    bool found{false};
    uint32_t target{};
    uint32_t lane{};
};
bool is_store(uint32_t word) {
    const uint32_t op = word >> 26;
    return (op >= 52 && op <= 55) || op == 60 || op == 61;
}
uint64_t stored_first(const std::vector<uint32_t>& words) {
    uint64_t seen = 0, stored = 0;
    for (const uint32_t w : words) {
        const auto e = nwiiu::recomp::fpr_effect(w);
        if (is_store(w)) stored |= e.use & ~seen;
        seen |= e.use | e.def;
    }
    return stored;
}
Mutation find_mutation(const Program& p, const std::unordered_map<uint32_t, uint64_t>& live) {
    std::map<uint32_t, const ProgBlock*> by_start;
    for (const auto& b : p.blocks) by_start.emplace(b.start, &b);
    // Blocks reachable from the entry (a call reaches the callee and the return block).
    std::set<uint32_t> reached{p.blocks.front().start};
    std::vector<uint32_t> todo{p.blocks.front().start};
    while (!todo.empty()) {
        const ProgBlock& b = *by_start.at(todo.back());
        todo.pop_back();
        std::vector<uint32_t> next = nwiiu::recomp::fpr_block_edges(b.start, b.words).successors;
        const uint32_t last = b.words.back();
        if ((last >> 26) == 18 && (last & 1)) {
            next.push_back(p.blocks.back().start);
            next.push_back(b.start + static_cast<uint32_t>(b.words.size() * 4));
        }
        for (const uint32_t n : next)
            if (by_start.contains(n) && reached.insert(n).second) todo.push_back(n);
    }
    for (const auto& s : p.blocks) {
        if (!reached.contains(s.start)) continue;
        const auto edges = nwiiu::recomp::fpr_block_edges(s.start, s.words);
        if (edges.exits_all) continue;
        const uint64_t dirty = nwiiu::recomp::fpr_summary(s.words).def;
        for (const uint32_t t : edges.successors) {
            const auto it = live.find(t);
            if (it == live.end()) continue;
            const uint64_t cand = dirty & it->second & stored_first(by_start.at(t)->words);
            if (cand != 0) return {true, t, static_cast<uint32_t>(std::countr_zero(cand))};
        }
    }
    return {};
}

std::string flavour_tag(unsigned f) { return f == kLocal ? "loc" : f == kLive ? "live" : "mut"; }
std::string symbol(unsigned program, unsigned flavour, uint32_t start) {
    char text[48];
    std::snprintf(text, sizeof text, "fv_%s_%u_%08X", flavour_tag(flavour).c_str(), program, start);
    return text;
}

nwiiu::recomp::NativeBlockOptions options(unsigned flavour) {
    nwiiu::recomp::NativeBlockOptions o;
    o.batch_accounting = o.lean_pc = true;
    o.chain = o.lean_guard = o.fast_guard = o.pinned_args = true;
    o.fault_access = o.leaf_blocks = true;
    o.lean_pc2 = o.psq_gqr0 = true;
    o.lean_chain = true;
    o.fpr_local = true;
    o.fpr_live = flavour != kLocal;
    return o;
}

struct FixtureStats {
    unsigned mutants{0};
    unsigned live_tails{0};      // chained tails emitted with NWII_PIN_PASS_LIVE
    unsigned dropped_lanes{0};   // lanes a block writes that its live tails no longer write back (static)
};

std::string generate_fixture(FixtureStats& stats) {
    std::string text;
    std::string table = "\nusing FvEntry = void (*)(nwii::runtime::CPUContext&, nwii::runtime::GuestMemory&);\n"
                        "using FvPinned = void (*)();\n"
                        "struct FvBlock { unsigned program; unsigned flavour; unsigned start; unsigned count; FvEntry entry; "
                        "FvPinned pinned; };\nextern const FvBlock fv_blocks[] = {\n";
    unsigned rows = 0;
    for (unsigned pi = 0; pi < kPrograms; ++pi) {
        const Program p = make_program(pi);
        const auto live = nwiiu::recomp::fpr_live_in(cfg_of(p));
        const Mutation m = find_mutation(p, live);
        for (unsigned f = kLocal; f <= kMutant; ++f) {
            if (f == kMutant && (!m.found || stats.mutants >= kMutants)) continue;
            if (f == kMutant) ++stats.mutants;
            auto o = options(f);
            for (const auto& b : p.blocks)
                o.chain_targets.emplace(b.start, nwiiu::recomp::ChainTarget{static_cast<uint32_t>(b.words.size()),
                                                                             symbol(pi, f, b.start)});
            if (f != kLocal) o.fpr_live_in = live;
            if (f == kMutant) o.fpr_live_in[m.target] &= ~(uint64_t{1} << m.lane);
            text += "// program " + std::to_string(pi) + " " + flavour_tag(f) +
                    (f == kMutant ? " (lane " + std::to_string(m.lane) + " removed at " + symbol(pi, kLive, m.target) + ")"
                                  : std::string{}) + "\n";
            for (const auto& b : p.blocks) {
                const std::string name = symbol(pi, f, b.start);
                const std::string block = nwiiu::recomp::generate_native_block(name, b.start, b.words, {}, o);
                test::require(block.find("CPUContextViewF cpu{") != std::string::npos ||
                                  std::none_of(b.words.begin(), b.words.end(), nwiiu::recomp::ppc_touches_fpr),
                              "every FP block takes the FPR-local form: " + name);
                if (f == kLive) {
                    for (size_t at = 0; (at = block.find("NWII_PIN_PASS_LIVE(", at)) != std::string::npos; ++at) {
                        ++stats.live_tails;
                        const uint32_t m0 = static_cast<uint32_t>(std::strtoul(block.c_str() + at + 19, nullptr, 16));
                        const uint32_t m1 = static_cast<uint32_t>(std::strtoul(block.c_str() + at + 32, nullptr, 16));
                        const uint64_t mask = uint64_t{m0} | (uint64_t{m1} << 32);
                        stats.dropped_lanes += static_cast<unsigned>(
                            std::popcount(nwiiu::recomp::fpr_summary(b.words).def & ~mask));
                    }
                }
                text += block;
                table += "    {" + std::to_string(pi) + ", " + std::to_string(f) + ", " + std::to_string(b.start) + "u, " +
                         std::to_string(b.words.size()) + ", &" + name + ", reinterpret_cast<FvPinned>(&" + name + "_p)},\n";
                ++rows;
            }
        }
    }
    return text + table + "};\nextern const unsigned fv_blocks_size = " + std::to_string(rows) + ";\n";
}

std::string read_file(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) return {};
    return {std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
}

// ---------------------------------------------------------------- Horizon-like arena (as fpr_local_test)
uint8_t* g_arena = nullptr;
std::set<uint64_t> g_committed;
void on_created(void* base, uint64_t bytes) {
    g_arena = static_cast<uint8_t*>(base);
    g_committed.clear();
    test::require(::mprotect(g_arena + nwii::runtime::kArenaAttrBytes, bytes - nwii::runtime::kArenaAttrBytes,
                             PROT_NONE) == 0,
                  "protect the guest part");
}
bool on_commit(void* address, uint64_t bytes) {
    const auto off = static_cast<uint64_t>(static_cast<uint8_t*>(address) - g_arena);
    for (uint64_t g = off / kGranule; g <= (off + bytes - 1) / kGranule; ++g)
        if (g_committed.insert(g).second)
            test::require(::mprotect(g_arena + g * kGranule, kGranule, PROT_READ | PROT_WRITE) == 0, "commit");
    return true;
}

nwii::runtime::ExecutionImage& image() {
    static nwii::runtime::ExecutionImage made = [] {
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
        for (unsigned pi = 0; pi < kPrograms; ++pi)
            for (const auto& b : make_program(pi).blocks)
                std::copy(b.words.begin(), b.words.end(), words.begin() + (b.start - kText) / 4);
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

// ---------------------------------------------------------------- execution
struct Inputs {
    std::array<uint32_t, 32> gpr{};
    std::array<std::array<uint64_t, 2>, 32> fpr{};
    std::array<uint8_t, 8> cr{};
    uint32_t ctr{}, lr{}, gqr0{};
    std::array<uint32_t, kDataSize / 4> data{};
};
struct State {
    CPUContext cpu;
    std::array<uint32_t, kDataSize / 4> data{};
    bool faulted{};
    uint32_t fault_pc{};
    uint64_t dispatches{};
};

uint64_t g_seed = 0x5851F42D4C957F2Dull;
uint64_t next_random() {
    g_seed ^= g_seed << 13;
    g_seed ^= g_seed >> 7;
    g_seed ^= g_seed << 17;
    return g_seed;
}
uint64_t random_double() {
    switch (next_random() % 3) {
    case 0: return std::bit_cast<uint64_t>(static_cast<double>(static_cast<int32_t>(next_random())) / 4096.0);
    case 1: return std::bit_cast<uint64_t>(static_cast<double>(std::bit_cast<float>(
                static_cast<uint32_t>(next_random() % 0x7F000000u) | (next_random() & 1 ? 0x80000000u : 0u))));
    default: return (next_random() & 0x3FFFFFFFFFFFFFFFull) | 0x3000000000000000ull;
    }
}

Inputs make_inputs(int variant) {
    Inputs in;
    for (auto& g : in.gpr) g = static_cast<uint32_t>(next_random());
    in.gpr[20] = kBase;
    for (auto& f : in.fpr)
        for (auto& lane : f) lane = random_double();
    for (auto& field : in.cr) field = static_cast<uint8_t>(next_random() & 0xF);
    in.ctr = 1 + static_cast<uint32_t>(next_random() % 3);
    in.lr = 0x02FFFFF0u;
    in.gqr0 = variant == 3 ? 0x03040304u : 0;
    for (auto& d : in.data)
        d = std::bit_cast<uint32_t>(static_cast<float>(static_cast<int32_t>(next_random() % 200000) - 100000) / 37.0f);
    return in;
}

State run(const Inputs& in, unsigned program, int flavour) {
    GuestMemory& memory = image().memory;
    for (uint32_t i = 0; i < kDataSize / 4; ++i) memory.write32(kData + i * 4, in.data[i], 0);
    State s;
    s.cpu = CPUContext{};
    s.cpu.gpr = in.gpr;
    s.cpu.fpr = in.fpr;
    s.cpu.cr = in.cr;
    s.cpu.ctr = in.ctr;
    s.cpu.lr = in.lr;
    s.cpu.gqr = {in.gqr0, 0, 0x40004, 0x50005, 0x60006, 0x70007, 0, 0};
    s.cpu.pc = kText + program * kProgramStride;
    s.cpu.instruction_count = 5000;
    Executor executor(image());
    if (flavour >= 0) {
        executor.set_native_chain(2);
        executor.set_pinned_entry(true);
        nwii::runtime::set_block_chain(true);
        for (unsigned i = 0; i < fv_blocks_size; ++i) {
            const FvBlock& b = fv_blocks[i];
            if (b.program != program || b.flavour != static_cast<unsigned>(flavour)) continue;
            executor.register_native_pinned(b.start, b.count, b.entry, b.entry, b.pinned);
        }
    }
    const auto slice = executor.run_slice(s.cpu, s.cpu.instruction_count + 20000);
    if (flavour >= 0) nwii::runtime::set_block_chain(false);
    if (slice.terminal && slice.terminal->category == nwii::runtime::StopCategory::guest_fault) {
        s.faulted = true;
        s.fault_pc = slice.terminal->pc;
    }
    s.dispatches = executor.native_dispatch_count();
    for (uint32_t i = 0; i < kDataSize / 4; ++i) s.data[i] = memory.read32(kData + i * 4, 0);
    return s;
}

bool nan64(uint64_t v) { return (v & 0x7FF0000000000000ull) == 0x7FF0000000000000ull && (v & 0x000FFFFFFFFFFFFFull) != 0; }
bool nan32(uint32_t w) { return (w & 0x7F800000u) == 0x7F800000u && (w & 0x007FFFFFu) != 0; }
uint64_t g_nan_pairs = 0;

bool same(const State& got, const State& ref, bool verbose) {
    bool ok = got.faulted == ref.faulted && got.fault_pc == ref.fault_pc && got.cpu.pc == ref.cpu.pc &&
              got.cpu.instruction_count == ref.cpu.instruction_count && got.cpu.gpr == ref.cpu.gpr &&
              got.cpu.cr == ref.cpu.cr && got.cpu.xer == ref.cpu.xer && got.cpu.lr == ref.cpu.lr &&
              got.cpu.ctr == ref.cpu.ctr && got.cpu.gqr == ref.cpu.gqr;
    if (!ok && verbose)
        std::fprintf(stderr, "  pc %08X/%08X count %llu/%llu fault %d/%d\n", got.cpu.pc, ref.cpu.pc,
                     static_cast<unsigned long long>(got.cpu.instruction_count),
                     static_cast<unsigned long long>(ref.cpu.instruction_count), got.faulted, ref.faulted);
    uint64_t pairs = 0;
    for (int r = 0; r < 32; ++r)
        for (int l = 0; l < 2; ++l) {
            const uint64_t x = got.cpu.fpr[r][l], y = ref.cpu.fpr[r][l];
            if (x == y) continue;
            if (nan64(x) && nan64(y)) {
                ++pairs;
                continue;
            }
            if (verbose)
                std::fprintf(stderr, "  f%d[%d] %016llX/%016llX\n", r, l, static_cast<unsigned long long>(x),
                             static_cast<unsigned long long>(y));
            ok = false;
        }
    for (uint32_t i = 0; i < kDataSize / 4; ++i) {
        const uint32_t x = got.data[i], y = ref.data[i];
        if (x == y) continue;
        const uint32_t pair = i & ~1u;
        const uint64_t dx = (uint64_t{got.data[pair]} << 32) | got.data[pair + 1];
        const uint64_t dy = (uint64_t{ref.data[pair]} << 32) | ref.data[pair + 1];
        if ((nan32(x) && nan32(y)) || (nan64(dx) && nan64(dy))) {
            ++pairs;
            continue;
        }
        if (verbose) std::fprintf(stderr, "  data+%03X %08X/%08X\n", i * 4, x, y);
        ok = false;
    }
    if (ok) g_nan_pairs += pairs;
    return ok;
}

void test_generator(FixtureStats& stats) {
    const std::string generated = generate_fixture(stats);
    if (std::getenv("NWIIU_REGEN_FIXTURE") != nullptr) {
        std::ofstream(NWIIU_FPR_LIVE_FIXTURE_PATH, std::ios::binary) << generated;
        std::fprintf(stderr, "fixture written: rebuild and rerun\n");
        std::exit(0);
    }
    test::require(read_file(NWIIU_FPR_LIVE_FIXTURE_PATH) == generated,
                  "fpr-live fixture matches the generator output (NWIIU_REGEN_FIXTURE=1 to refresh)");
    test::require(stats.mutants >= 4, "enough programs with a mutation candidate");
    test::require(stats.live_tails > 0 && stats.dropped_lanes > 0, "the live flavour drops write-backs");
}

void test_execution(const FixtureStats& stats) {
    size_t runs = 0, chained_runs = 0, bail_runs = 0;
    uint64_t mutant_runs = 0, mutant_diffs = 0;
    for (unsigned pi = 0; pi < kPrograms; ++pi) {
        bool has_mutant = false;
        for (unsigned i = 0; i < fv_blocks_size; ++i)
            if (fv_blocks[i].program == pi && fv_blocks[i].flavour == kMutant) has_mutant = true;
        unsigned program_mutant_diffs = 0;
        for (int seed = 0; seed < 96; ++seed) {
            const int variant = seed % 4;
            const Inputs in = make_inputs(variant);
            const State ref = run(in, pi, -1);
            if (!(ref.faulted && ref.fault_pc == kExit))
                std::fprintf(stderr, "program %u seed %d: interpreter stop faulted %d fault pc %08X pc %08X count %llu\n", pi,
                             seed, ref.faulted, ref.fault_pc, ref.cpu.pc,
                             static_cast<unsigned long long>(ref.cpu.instruction_count));
            test::require(ref.faulted && ref.fault_pc == kExit, "the interpreter leaves through the exit");
            for (const unsigned f : {kLocal, kLive}) {
                const uint64_t before = nwii::runtime::fault::stats().bails;
                const State got = run(in, pi, static_cast<int>(f));
                const std::string where = "program " + std::to_string(pi) + " " + flavour_tag(f) + " seed " +
                                          std::to_string(seed);
                if (!same(got, ref, false)) {
                    std::fprintf(stderr, "%s differs from the interpreter:\n", where.c_str());
                    same(got, ref, true);
                }
                test::require(same(got, ref, false), where + " equals the interpreter");
                if (got.dispatches > 0 && got.dispatches * 3 < ref.cpu.instruction_count - 5000) ++chained_runs;
                if (nwii::runtime::fault::stats().bails > before) ++bail_runs;
                ++runs;
            }
            if (has_mutant) {
                const State got = run(in, pi, kMutant);
                ++mutant_runs;
                if (!same(got, ref, false)) {
                    ++mutant_diffs;
                    ++program_mutant_diffs;
                }
            }
        }
        if (has_mutant) {
            std::printf("fpr_live_test: program %u mutant differs in %u of 96 runs\n", pi, program_mutant_diffs);
            test::require(program_mutant_diffs > 0, "the mutant (a live lane dropped) differs from the interpreter: program " +
                                                        std::to_string(pi));
        }
    }
    std::printf("fpr_live_test: %u programs, %zu runs (local + live) equal the interpreter, %zu chained, %zu with leaf "
                "bails; %u live tails drop %u written lanes (static); mutants: %llu of %llu runs differ; NaN pairs %llu\n",
                kPrograms, runs, chained_runs, bail_runs, stats.live_tails, stats.dropped_lanes,
                static_cast<unsigned long long>(mutant_diffs), static_cast<unsigned long long>(mutant_runs),
                static_cast<unsigned long long>(g_nan_pairs));
    test::require(chained_runs > runs / 2, "most runs chain blocks directly");
    test::require(bail_runs > 0, "some runs bail with dirty lanes");
}
}  // namespace

int main() {
    ::setenv("NWIIU_GMEM_FAST", "1", 1);
    nwii::runtime::ArenaCommitHooks hooks;
    hooks.commit = on_commit;
    hooks.created = on_created;
    hooks.policy = nwii::runtime::ArenaCommitPolicy::touch;
    hooks.granule = kGranule;
    nwii::runtime::set_arena_commit_hooks(hooks);
    FixtureStats stats;
    test_generator(stats);
    test_execution(stats);
    std::puts("fpr_live_test ok");
    return 0;
}
