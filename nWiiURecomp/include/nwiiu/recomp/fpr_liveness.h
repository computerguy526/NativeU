#pragma once

// nxfprlive (2026-12-24): FPR lane liveness across translated blocks, for
// `nwiiu-recompile --fpr-live` (needs --fpr-local).
//
// A --fpr-local block keeps the FPRs it touches in locals and writes every
// dirty lane back at every exit. With --fpr-live a chained direct tail call
// into a known successor writes back only the dirty lanes that are live at
// the successor's entry: a lane that every path from there overwrites before
// any read is dead, and its value never reaches the context. GCC then also
// drops the computation of a value that is dead inside the block.
//
// Lanes: bit r = ps0 of fr r, bit 32 + r = ps1 of fr r.
//
// Conservative points (everything live, kFprAll):
//   - calls (bl / bcl): the callee may read any FPR;
//   - bclr / bcctr (returns, indirect calls and jumps, switch tables);
//   - a successor that is not a known chain target (imports / HLE entry
//     points, hook addresses, code outside the translated set);
//   - blocks with a relocated branch (the loader's target is not the word's);
//   - sc, tw, twi and every FPR-touching word the table below does not know.
// Exits that leave the chained code (the guard-fail fall-out to the
// dispatcher, the catch arms, the leaf bail, indirect tails) flush every
// dirty lane, unchanged from --fpr-local, so the context is exact at every
// point the executor, a fault handler or a savestate can look at it, except
// for lanes that were already dead in some predecessor (no guest code reads
// them before overwriting them).
//
// The table mirrors the generator's decode (native_generator.cpp) and the
// interpreter's semantics (runtime/ppc_semantics_inl.h); fpr_liveness_test
// checks it against the interpreter by perturbation.

#include "nwiiu/analyzer/ppc_instruction.h"

#include <cstdint>
#include <map>
#include <set>
#include <span>
#include <unordered_map>
#include <vector>

namespace nwiiu::recomp {

inline constexpr uint64_t kFprAll = ~uint64_t{0};

struct FprEffect {
    uint64_t use{0};  // lanes read (before the instruction's own write)
    uint64_t def{0};  // lanes always written when the instruction completes
};

namespace fprlive_detail {
constexpr uint64_t l0(uint32_t r) { return uint64_t{1} << r; }
constexpr uint64_t l1(uint32_t r) { return uint64_t{1} << (32 + r); }
constexpr uint64_t both(uint32_t r) { return l0(r) | l1(r); }
}  // namespace fprlive_detail

inline FprEffect fpr_effect(uint32_t word) {
    using namespace fprlive_detail;
    const uint32_t op = word >> 26;
    const uint32_t t = (word >> 21) & 31, a = (word >> 16) & 31, b = (word >> 11) & 31, c = (word >> 6) & 31;
    const uint32_t xo10 = (word >> 1) & 0x3FF, xo5 = (word >> 1) & 31;
    const FprEffect all{kFprAll, 0};
    switch (op) {
    case 3:   // twi
    case 17:  // sc
        return all;
    case 48: case 49:  // lfs, lfsu: set_single
        return {0, both(t)};
    case 50: case 51:  // lfd, lfdu
        return {0, l0(t)};
    case 52: case 53: case 54: case 55:  // stfs, stfsu, stfd, stfdu
        return {l0(t), 0};
    case 56: case 57:  // psq_l, psq_lu (W: ps1 = 1.0, still written)
        return {0, both(t)};
    case 60: case 61:  // psq_st, psq_stu (W reads ps0 only; both is conservative)
        return {both(t), 0};
    case 31:
        switch (xo10) {
        case 4: return all;  // tw
        case 535: case 567: return {0, both(t)};              // lfsx, lfsux
        case 599: case 631: return {0, l0(t)};                // lfdx, lfdux
        case 663: case 695: case 727: case 759: case 983:     // stfsx, stfsux, stfdx, stfdux, stfiwx
            return {l0(t), 0};
        default:
            return {};
        }
    case 59:
        if (xo10 == 24) return {l0(b), both(t)};  // fres
        switch (xo5) {
        case 18: case 20: case 21: return {l0(a) | l0(b), both(t)};          // fdivs fsubs fadds
        case 25: return {l0(a) | l0(c), both(t)};                            // fmuls
        case 28: case 29: case 30: return {l0(a) | l0(b) | l0(c), both(t)};  // fmsubs fmadds fnmsubs
        default: return all;
        }
    case 63:
        switch (xo5) {
        case 18: case 20: case 21: return {l0(a) | l0(b), l0(t)};                     // fdiv fsub fadd
        case 25: return {l0(a) | l0(c), l0(t)};                                       // fmul
        case 23: case 28: case 29: case 30: return {l0(a) | l0(b) | l0(c), l0(t)};    // fsel fmsub fmadd fnmsub
        default: break;
        }
        switch (xo10) {
        case 0: return {l0(a) | l0(b), 0};                            // fcmpu
        case 40: case 72: case 136: case 264: return {l0(b), l0(t)};  // fneg fmr fnabs fabs
        case 14: case 15: case 26: return {l0(b), l0(t)};             // fctiw fctiwz frsqrte
        case 12: return {l0(b), both(t)};                             // frsp: set_single
        default: return all;
        }
    case 4:
        switch (xo10) {
        case 528: return {l0(a) | l0(b), both(t)};  // ps_merge00
        case 560: return {l0(a) | l1(b), both(t)};  // ps_merge01
        case 592: return {l1(a) | l0(b), both(t)};  // ps_merge10
        case 624: return {l1(a) | l1(b), both(t)};  // ps_merge11
        case 40: case 72: case 136: case 264: return {both(b), both(t)};  // ps_neg ps_mr ps_nabs ps_abs
        case 32: return {l0(a) | l0(b), 0};         // ps_cmpo0
        case 24: case 26: return {both(b), both(t)};  // ps_res ps_rsqrte
        default: break;
        }
        switch (xo5) {
        case 18: case 20: case 21: return {both(a) | both(b), both(t)};  // ps_div ps_sub ps_add
        case 12: return {both(a) | l0(c), both(t)};                      // ps_muls0
        case 13: return {both(a) | l1(c), both(t)};                      // ps_muls1
        case 25: return {both(a) | both(c), both(t)};                    // ps_mul
        case 10: return {l0(a) | l1(b) | l1(c), both(t)};                // ps_sum0
        case 11: return {l0(c) | l0(a) | l1(b), both(t)};                // ps_sum1
        case 14: return {both(a) | l0(c) | both(b), both(t)};            // ps_madds0
        case 15: return {both(a) | l1(c) | both(b), both(t)};            // ps_madds1
        case 23: case 28: case 29: case 30: case 31:                     // ps_sel ps_msub ps_madd ps_nmsub ps_nmadd
            return {both(a) | both(b) | both(c), both(t)};
        default: return all;  // psq_lx / psq_stx / dcbz_l / compares we do not model
        }
    default:
        return {};
    }
}

// Upward-exposed uses and defs of a straight-line word sequence:
// live_in = use | (live_out & ~def).
struct FprSummary {
    uint64_t use{0};
    uint64_t def{0};
};

inline FprSummary fpr_summary(std::span<const uint32_t> words) {
    FprSummary s;
    for (const uint32_t word : words) {
        const FprEffect e = fpr_effect(word);
        s.use |= e.use & ~s.def;
        s.def |= e.def;
    }
    return s;
}

inline uint64_t fpr_block_live_in(std::span<const uint32_t> words, uint64_t live_out) {
    const FprSummary s = fpr_summary(words);
    return s.use | (live_out & ~s.def);
}

// The static successors of a block for the liveness: `exits_all` = some exit
// counts as a use of every lane (call, indirect branch, relocated branch,
// branch before the last word).
struct FprEdges {
    std::vector<uint32_t> successors;
    bool exits_all{false};
};

inline FprEdges fpr_block_edges(uint32_t start, std::span<const uint32_t> words,
                                const std::map<uint32_t, uint32_t>& branch_overrides = {}) {
    FprEdges edges;
    if (words.empty()) {
        edges.exits_all = true;
        return edges;
    }
    const uint32_t end = start + static_cast<uint32_t>(words.size() * 4);
    for (auto it = branch_overrides.lower_bound(start); it != branch_overrides.end() && it->first < end; ++it) {
        edges.exits_all = true;
        return edges;
    }
    const auto is_branch = [](analyzer::PpcInstruction in) {
        return in.opcode() == 16 || in.opcode() == 18 || in.opcode() == 17 ||
               (in.opcode() == 19 && (in.extended_opcode() == 16 || in.extended_opcode() == 528 ||
                                      in.extended_opcode() == 50));
    };
    for (size_t i = 0; i + 1 < words.size(); ++i)
        if (is_branch(analyzer::PpcInstruction{words[i]})) {
            edges.exits_all = true;
            return edges;
        }
    const uint32_t last_address = end - 4;
    const analyzer::PpcInstruction last{words.back()};
    if (last.opcode() == 18) {
        if (last.link()) edges.exits_all = true;
        else edges.successors.push_back(last.branch_target(last_address));
    } else if (last.opcode() == 16) {
        if (last.link()) edges.exits_all = true;
        else {
            edges.successors.push_back(last.branch_target(last_address));
            edges.successors.push_back(end);
        }
    } else if (last.opcode() == 19 && (last.extended_opcode() == 16 || last.extended_opcode() == 528 ||
                                       last.extended_opcode() == 50)) {
        edges.exits_all = true;
    } else if (last.opcode() == 17) {
        edges.exits_all = true;
    } else {
        edges.successors.push_back(end);
    }
    return edges;
}

struct FprCfgBlock {
    std::vector<uint32_t> words;
    FprEdges edges;
};

// Live-in lanes of every block (least fixpoint of the backward dataflow).
// A successor missing from `blocks` counts as kFprAll.
inline std::unordered_map<uint32_t, uint64_t> fpr_live_in(const std::map<uint32_t, FprCfgBlock>& blocks) {
    struct Node {
        FprSummary summary;
        bool out_all{false};
        std::vector<uint32_t> succ;   // indices
        std::vector<uint32_t> pred;   // indices
        uint64_t live_in{0};
    };
    std::vector<Node> nodes(blocks.size());
    std::vector<uint32_t> starts;
    starts.reserve(blocks.size());
    std::unordered_map<uint32_t, uint32_t> index;
    index.reserve(blocks.size() * 2);
    for (const auto& [start, block] : blocks) {
        index.emplace(start, static_cast<uint32_t>(starts.size()));
        starts.push_back(start);
    }
    for (uint32_t i = 0; i < starts.size(); ++i) {
        const FprCfgBlock& block = blocks.at(starts[i]);
        Node& n = nodes[i];
        n.summary = fpr_summary(block.words);
        n.out_all = block.edges.exits_all;
        for (const uint32_t s : block.edges.successors) {
            const auto it = index.find(s);
            if (it == index.end()) {
                n.out_all = true;
                continue;
            }
            n.succ.push_back(it->second);
            nodes[it->second].pred.push_back(i);
        }
    }
    std::vector<uint32_t> work;
    std::vector<uint8_t> queued(nodes.size(), 1);
    work.reserve(nodes.size());
    for (uint32_t i = static_cast<uint32_t>(nodes.size()); i-- > 0;) work.push_back(i);
    while (!work.empty()) {
        const uint32_t i = work.back();
        work.pop_back();
        queued[i] = 0;
        Node& n = nodes[i];
        uint64_t out = n.out_all ? kFprAll : 0;
        for (const uint32_t s : n.succ) out |= nodes[s].live_in;
        const uint64_t in = n.summary.use | (out & ~n.summary.def);
        if (in == n.live_in) continue;
        n.live_in = in;
        for (const uint32_t p : n.pred)
            if (!queued[p]) {
                queued[p] = 1;
                work.push_back(p);
            }
    }
    std::unordered_map<uint32_t, uint64_t> result;
    result.reserve(nodes.size() * 2);
    for (uint32_t i = 0; i < starts.size(); ++i) result.emplace(starts[i], nodes[i].live_in);
    return result;
}

}  // namespace nwiiu::recomp
