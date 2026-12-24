#pragma once

// nxcr (2026-12-24): text pieces of `nwiiu-recompile --cr-lazy` (the analysis
// is cr_liveness.h). Per block, given the CR fields live after it:
//
//   dead     A compare whose field is dead after it emits only its pc /
//            count bookkeeping. An integer record form whose cr0 is dead
//            emits its non-record form (Rc cleared; addic. -> addic; andi. /
//            andis. -> the plain AND).
//   produce  A compare / record form whose field is read only by the
//            block's closing bc, with that field dead after the bc, and with
//            only "pure" instructions in between (register-only integer ops
//            that cannot fault, bail or throw, and touch no CR field): it
//            emits its non-CR form plus `const bool nwii_crb = <bit>;`.
//   consume  That bc branches on the local: target' = bit == wanted ? target
//            : fall-through, BO' = BO | 0x10 (condition ignored; CTR handling
//            unchanged), BI' = 0. LR and the CTR decrement are as before.
//
// The pure-gap rule is what keeps the produce/consume pair exact: no leaf
// bail, fault arm, slice end or helper can observe the missing CR byte
// between the two. A dropped dead write is exact everywhere by definition.
// XER[SO] is never needed: a bc testing the SO bit of a field is not fused.

#include "nwiiu/recomp/cr_liveness.h"

#include <cstdint>
#include <iomanip>
#include <map>
#include <span>
#include <sstream>
#include <string>
#include <vector>

namespace nwiiu::recomp::crcode {
enum class Mode : uint8_t { keep, dead, produce, consume };

inline std::string hex(uint32_t value) {
    std::ostringstream o;
    o << "0x" << std::uppercase << std::hex << std::setfill('0') << std::setw(8) << value;
    return o.str();
}

inline bool is_compare(uint32_t w) {
    const uint32_t op = w >> 26, xo10 = (w >> 1) & 0x3FF;
    return op == 10 || op == 11 || (op == 31 && (xo10 == 0 || xo10 == 32));
}

// fcmpu: a CR field from two doubles, nothing else (FPSCR is not modelled).
inline bool is_fcmpu(uint32_t w) { return (w >> 26) == 63 && ((w >> 1) & 0x3FF) == 0; }

// Register-only integer instruction that cannot throw, fault or bail and
// neither reads nor writes a CR field (the gap between produce and consume).
inline bool pure(uint32_t w) {
    const uint32_t op = w >> 26, xo10 = (w >> 1) & 0x3FF;
    const bool rc = (w & 1) != 0;
    switch (op) {
    case 7: case 8: case 12: case 14: case 15: case 24: case 25: case 26: case 27:
        return true;  // mulli subfic addic addi addis ori oris xori xoris
    case 20: case 21: case 23:
        return !rc;
    case 31:
        if (rc) return false;
        if (crlive::rc_x_form_ra(xo10)) return true;
        switch (xo10) {  // no OE forms (xo10 >= 512 there)
        case 266: case 10: case 138: case 234: case 202: case 40: case 8: case 136:
        case 232: case 200: case 104: case 235: case 75: case 11:
            return true;
        case 339: case 467: {  // mfspr / mtspr LR or CTR only
            const uint32_t spr = ((w >> 16) & 31) | (((w >> 11) & 31) << 5);
            return spr == 8 || spr == 9;
        }
        default:
            return false;
        }
    default:
        return false;
    }
}

// The word emitted in place of a record form whose cr0 write is dropped;
// 0 for andi. / andis. (no non-record form: inline AND).
inline uint32_t non_record(uint32_t w) {
    const uint32_t op = w >> 26;
    if (op == 13) return (w & 0x03FFFFFFu) | (12u << 26);
    if (op == 28 || op == 29) return 0;
    return w & ~1u;
}

// C++ expression of CR bit `bit` (0 LT, 1 GT, 2 EQ) of what `w` writes,
// evaluated right after `w` (record forms: from their destination register).
inline std::string bit_expr(uint32_t w, uint32_t bit) {
    const uint32_t op = w >> 26, xo10 = (w >> 1) & 0x3FF;
    const uint32_t ra = (w >> 16) & 31, rb = (w >> 11) & 31;
    std::string lhs, rhs;
    if (op == 11) {
        lhs = "static_cast<int32_t>(cpu.gpr[" + std::to_string(ra) + "])";
        rhs = "static_cast<int32_t>(" + std::to_string(static_cast<int16_t>(w & 0xFFFF)) + ")";
    } else if (op == 10) {
        lhs = "static_cast<uint32_t>(cpu.gpr[" + std::to_string(ra) + "])";
        rhs = std::to_string(w & 0xFFFF) + "u";
    } else if (op == 31 && (xo10 == 0 || xo10 == 32)) {
        const char* type = xo10 == 0 ? "int32_t" : "uint32_t";
        lhs = std::string("static_cast<") + type + ">(cpu.gpr[" + std::to_string(ra) + "])";
        rhs = std::string("static_cast<") + type + ">(cpu.gpr[" + std::to_string(rb) + "])";
    } else if (is_fcmpu(w)) {
        // C comparisons are false on NaN = fcmpu's "!unordered && ...".
        lhs = "nwii::runtime::ppc::raw_double(cpu, " + std::to_string(ra) + ")";
        rhs = "nwii::runtime::ppc::raw_double(cpu, " + std::to_string(rb) + ")";
    } else {
        lhs = "static_cast<int32_t>(cpu.gpr[" + std::to_string(crlive::record_dest(w)) + "])";
        rhs = "0";
    }
    const char* rel = bit == 0 ? " < " : bit == 1 ? " > " : " == ";
    return lhs + rel + rhs;
}

struct Plan {
    std::vector<Mode> mode;
    std::string expr;  // produce: the bit expression (true = branch taken)
    size_t dead{0}, fused{0};
};

// `words`: the block; `live_out`: CR fields live after it; `overrides`: the
// block's relocated branches (a relocated bc is not fused).
inline Plan plan(uint32_t start, std::span<const uint32_t> words, uint8_t live_out,
                 const std::map<uint32_t, uint32_t>& overrides) {
    Plan p;
    p.mode.assign(words.size(), Mode::keep);
    if (words.empty()) return p;
    const auto after = crlive::live_after(words, live_out);
    // Fusion first: closing bc, its field's last writer, pure gap.
    const size_t last = words.size() - 1;
    const uint32_t b = words[last];
    const uint32_t bo = (b >> 21) & 31, bi = (b >> 16) & 31;
    // Only a (not relocated) bc: a bclr / bcctr block's live-out is every field
    // (its taken side is opaque), so it could never qualify.
    const bool closing = (b >> 26) == 16 && !overrides.contains(start + static_cast<uint32_t>(last * 4));
    if (closing && !(bo & 0x10) && bi % 4 != 3 &&
        !(live_out & crlive::field(bi / 4))) {
        for (size_t i = last; i-- > 0;) {
            const uint32_t w = words[i];
            const auto e = crlive::effect(w);
            if (e.def & crlive::field(bi / 4)) {
                const bool ok = is_compare(w) || is_fcmpu(w) ? ((w >> 23) & 7) == bi / 4
                                                             : bi / 4 == 0 && crlive::record_dest(w) >= 0;
                if (ok) {
                    p.mode[i] = Mode::produce;
                    p.mode[last] = Mode::consume;
                    const std::string bit = bit_expr(w, bi % 4);
                    p.expr = (bo & 0x08) ? "(" + bit + ")" : "!(" + bit + ")";
                    ++p.fused;
                }
                break;
            }
            if (!pure(w)) break;
        }
    }
    for (size_t i = 0; i < words.size(); ++i) {
        if (p.mode[i] != Mode::keep) continue;
        const uint32_t w = words[i];
        if (is_compare(w)) {
            if (!(after[i] & crlive::field((w >> 23) & 7))) { p.mode[i] = Mode::dead; ++p.dead; }
        } else if (crlive::record_dest(w) >= 0 && !(after[i] & crlive::field(0))) {
            p.mode[i] = Mode::dead;
            ++p.dead;
        }
    }
    return p;
}

// Head of an instruction text as native_generator's emit_instruction writes
// it (comment + pc literal under --batch-accounting, else the count).
inline std::string head(uint32_t address, uint32_t word, bool batch) {
    return "    // " + hex(address) + ": " + hex(word) + "\n" +
           (batch ? "    cpu.pc = " + hex(address) + ";\n" : std::string("    ++cpu.instruction_count;\n"));
}

// Text of a compare whose CR write is dropped, or of andi. / andis. without cr0.
inline std::string without_cr(uint32_t address, uint32_t word, bool batch) {
    std::string text = head(address, word, batch);
    const uint32_t op = word >> 26;
    if (op == 28 || op == 29) {
        const uint32_t imm = op == 29 ? (word & 0xFFFF) << 16 : (word & 0xFFFF);
        text += "    cpu.gpr[" + std::to_string((word >> 16) & 31) + "] = cpu.gpr[" +
                std::to_string((word >> 21) & 31) + "] & " + std::to_string(imm) + ";\n";
    }
    return text + "    cpu.pc += 4;\n";
}

inline std::string produce_line(const Plan& p) {
    return "    const bool nwii_crb = " + p.expr + ";\n";
}

// The closing bc over the local (see the file comment).
inline std::string consume(uint32_t address, uint32_t word, bool batch) {
    const uint32_t bo = ((word >> 21) & 31) | 0x10;
    const uint32_t target = (word & 2) ? static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(word & 0xFFFC)))
                                       : address + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(word & 0xFFFC)));
    return head(address, word, batch) + "    nwii::runtime::ppc::bc(cpu, nwii_crb ? " + hex(target) + " : " +
           hex(address + 4) + ", " + std::to_string(bo) + ", 0, " + ((word & 1) ? "true" : "false") + ");\n";
}
} // namespace nwiiu::recomp::crcode
