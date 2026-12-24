#pragma once

// nxcr (2026-12-24): CR-field liveness for `nwiiu-recompile --cr-lazy`.
//
// A guest compare writes one 4-bit CR field (a byte, cpu.cr[f]); a record
// form (add., rlwinm., andi. ...) writes cr0. GCC already branches on the
// compare result inside a block, but the byte store stays, and so does the
// result materialisation, because the context escapes. Most of those fields
// are dead once the block's branch has read them: every path rewrites them
// before any read. --cr-lazy drops such stores (native_generator.cpp).
//
// The analysis here is a backward may-live dataflow over the block CFG of the
// whole image, per field (8 bits):
//   - reads ("use"): bc / bclr / bcctr testing a CR bit, CR logical ops (they
//     also read the field they write: a one-bit write), mcrf (source), mfcr /
//     mfocrf (all), isel; anything unknown, sc and traps read every field;
//   - writes ("def", full field only): cmp / cmpl / cmpi / cmpli, integer
//     record forms (cr0), stwcx. (cr0), fcmpu / fcmpo / mcrfs / ps_cmp*, FP
//     record forms (cr1), mtcrf (its FXM fields), mcrf / mcrxr (target).
//     A write this decoder does not know is simply not a def: conservative.
//   - successors: direct branch / fall-through targets that start a known
//     block. Everything else (indirect bclr / bcctr, relocated branches,
//     imports, hook addresses, starts outside the analysed set, starts with
//     conflicting block ranges) counts as reading every field. A call `bl f`
//     has f as its successor; the return into the caller comes through f's
//     blr, which is all-live, so the caller's continuation is covered.
// Soundness does not depend on who runs a block (native code, the
// interpreter after a slice end or a leaf bail): liveness is a property of
// the guest program. A field the analysis calls dead is rewritten before any
// read on every path, so its stale value is never observed.
//
// Kept apart from fpr_liveness.h (nxfprlive) on purpose: separate base
// branches; the shape is the same.

#include <cstdint>
#include <deque>
#include <map>
#include <set>
#include <span>
#include <vector>

namespace nwiiu::recomp::crlive {
inline constexpr uint8_t kAll = 0xFF;

struct Effect {
    uint8_t use{0};
    uint8_t def{0};
};

inline constexpr uint8_t field(uint32_t f) { return static_cast<uint8_t>(1u << (f & 7)); }

// X-form integer ops of opcode 31 whose Rc=1 form sets cr0 from rA (10-bit xo).
inline bool rc_x_form_ra(uint32_t xo10) {
    switch (xo10) {
    case 28: case 60: case 124: case 284: case 316: case 412: case 444: case 476:  // logical
    case 24: case 536: case 792: case 824:                                        // shifts
    case 26: case 922: case 954:                                                  // cntlzw extsh extsb
        return true;
    default:
        return false;
    }
}
// XO-form integer ops of opcode 31 whose Rc=1 form sets cr0 from rT (9-bit xo,
// the OE bit is ignored: OE forms set cr0 too).
inline bool rc_xo_form_rt(uint32_t xo9) {
    switch (xo9) {
    case 266: case 10: case 138: case 234: case 202:   // add addc adde addme addze
    case 40: case 8: case 136: case 232: case 200:     // subf subfc subfe subfme subfze
    case 104: case 235: case 75: case 11:              // neg mullw mulhw mulhwu
    case 491: case 459:                                // divw divwu
        return true;
    default:
        return false;
    }
}

// Register a record form sets cr0 from (the value written there), or -1 when
// the word is not an integer record form this pass knows.
inline int record_dest(uint32_t w) {
    const uint32_t op = w >> 26;
    const uint32_t rt = (w >> 21) & 31, ra = (w >> 16) & 31;
    switch (op) {
    case 13: return static_cast<int>(rt);                      // addic.
    case 28: case 29: return static_cast<int>(ra);             // andi. andis.
    case 20: case 21: case 23: return (w & 1) ? static_cast<int>(ra) : -1;
    case 31:
        if (!(w & 1)) return -1;
        if (rc_x_form_ra((w >> 1) & 0x3FF)) return static_cast<int>(ra);
        if (rc_xo_form_rt((w >> 1) & 0x1FF)) return static_cast<int>(rt);
        return -1;
    default:
        return -1;
    }
}

inline Effect effect(uint32_t w) {
    const uint32_t op = w >> 26;
    const uint32_t xo10 = (w >> 1) & 0x3FF;
    const uint32_t bf = (w >> 23) & 7;
    const bool rc = (w & 1) != 0;
    Effect e;
    switch (op) {
    case 10: case 11:  // cmpli cmpi
        e.def = field(bf);
        return e;
    case 13: case 28: case 29:  // addic. andi. andis.
        e.def = field(0);
        return e;
    case 20: case 21: case 23:
        if (rc) e.def = field(0);
        return e;
    case 16: {
        const uint32_t bo = (w >> 21) & 31, bi = (w >> 16) & 31;
        if (!(bo & 0x10)) e.use = field(bi / 4);
        return e;
    }
    case 19: {
        const uint32_t bo = (w >> 21) & 31, bi = (w >> 16) & 31;
        switch (xo10) {
        case 16: case 528:  // bclr bcctr
            if (!(bo & 0x10)) e.use = field(bi / 4);
            return e;
        case 0:  // mcrf
            e.use = field((w >> 18) & 7);
            e.def = field(bf);
            return e;
        case 33: case 129: case 193: case 225: case 257: case 289: case 417: case 449:
            // CR logical: one-bit write = read-modify-write of the target field.
            e.use = static_cast<uint8_t>(field(((w >> 21) & 31) / 4) | field(((w >> 16) & 31) / 4) |
                                         field(((w >> 11) & 31) / 4));
            return e;
        case 150:  // isync
            return e;
        default:  // rfi and anything unknown
            e.use = kAll;
            return e;
        }
    }
    case 31:
        switch (xo10) {
        case 0: case 32:  // cmp cmpl
            e.def = field(bf);
            return e;
        case 19:  // mfcr / mfocrf
            e.use = kAll;
            return e;
        case 144: {  // mtcrf / mtocrf: whole fields named by FXM
            const uint32_t fxm = (w >> 12) & 0xFF;
            for (uint32_t f = 0; f < 8; ++f)
                if (fxm & (0x80u >> f)) e.def |= field(f);
            return e;
        }
        case 512:  // mcrxr
            e.def = field(bf);
            return e;
        case 150:  // stwcx.
            e.def = field(0);
            return e;
        case 4:  // tw: a trap may enter a handler
            e.use = kAll;
            return e;
        default:
            break;
        }
        if ((xo10 & 0x1F) == 15) {  // isel (not on Espresso; harmless)
            e.use = field(((w >> 6) & 31) / 4);
            return e;
        }
        if (record_dest(w) >= 0) e.def = field(0);
        return e;
    case 59: case 63:
        if (op == 63 && (xo10 == 0 || xo10 == 32 || xo10 == 64)) {  // fcmpu fcmpo mcrfs
            e.def = field(bf);
            return e;
        }
        if (rc) e.def = field(1);
        return e;
    case 4:
        if (xo10 == 0 || xo10 == 32 || xo10 == 64 || xo10 == 96) e.def = field(bf);  // ps_cmp*
        return e;
    case 3: case 17:  // twi, sc
    case 0: case 1: case 2: case 5: case 6: case 9: case 22: case 30: case 58: case 62:
        e.use = kAll;
        return e;
    default:
        return e;
    }
}

// Live fields before an instruction, given those live after it.
inline uint8_t before(uint32_t w, uint8_t after) {
    const Effect e = effect(w);
    return static_cast<uint8_t>((after & ~e.def) | e.use);
}

// Live fields after each instruction of a block, given the block's live-out.
inline std::vector<uint8_t> live_after(std::span<const uint32_t> words, uint8_t live_out) {
    std::vector<uint8_t> after(words.size());
    uint8_t live = live_out;
    for (size_t i = words.size(); i-- > 0;) {
        after[i] = live;
        live = before(words[i], live);
    }
    return after;
}

inline uint8_t live_in(std::span<const uint32_t> words, uint8_t live_out) {
    uint8_t live = live_out;
    for (size_t i = words.size(); i-- > 0;) live = before(words[i], live);
    return live;
}

// Static successors of a block for the analysis. `opaque` = some successor is
// unknown (indirect / relocated): the block's live-out is every field.
struct Successors {
    std::vector<uint32_t> targets;
    bool opaque{false};
};

inline Successors successors(uint32_t start, std::span<const uint32_t> words,
                             const std::map<uint32_t, uint32_t>& overrides) {
    Successors s;
    if (words.empty()) {
        s.opaque = true;
        return s;
    }
    const uint32_t last_address = start + static_cast<uint32_t>((words.size() - 1) * 4);
    const uint32_t w = words.back();
    const uint32_t op = w >> 26;
    const uint32_t fall = last_address + 4;
    auto target = [&](uint32_t displacement_bits, uint32_t sign_bit) {
        int64_t d = displacement_bits;
        if (d & sign_bit) d -= static_cast<int64_t>(sign_bit) << 1;
        return static_cast<uint32_t>((w & 2) ? d : static_cast<int64_t>(last_address) + d);
    };
    if (op == 18) {
        if (overrides.contains(last_address)) s.opaque = true;
        else s.targets.push_back(target(w & 0x03FFFFFC, 0x02000000));
    } else if (op == 16) {
        if (overrides.contains(last_address)) s.opaque = true;
        else s.targets.push_back(target(w & 0xFFFC, 0x8000));
        s.targets.push_back(fall);
    } else if (op == 19 && (((w >> 1) & 0x3FF) == 16 || ((w >> 1) & 0x3FF) == 528)) {
        s.opaque = true;
    } else {
        s.targets.push_back(fall);
    }
    return s;
}

struct Block {
    std::vector<uint32_t> words;
    std::map<uint32_t, uint32_t> overrides;
};

// Live-out mask per block start. `opaque_starts`: addresses whose code is not
// the guest's (imports, hook addresses): entering them reads every field.
// Starts not in `blocks` are unknown and read every field too.
inline std::map<uint32_t, uint8_t> solve(const std::map<uint32_t, Block>& blocks,
                                         const std::set<uint32_t>& opaque_starts) {
    std::map<uint32_t, uint8_t> in, out;
    std::map<uint32_t, std::vector<uint32_t>> preds;
    std::map<uint32_t, Successors> succ;
    for (const auto& [start, block] : blocks) {
        auto s = successors(start, block.words, block.overrides);
        for (const uint32_t t : s.targets) {
            if (!blocks.contains(t) || opaque_starts.contains(t)) s.opaque = true;
            else preds[t].push_back(start);
        }
        succ.emplace(start, std::move(s));
        in[start] = 0;
        out[start] = 0;
    }
    std::deque<uint32_t> work;
    std::set<uint32_t> queued;
    for (auto it = blocks.rbegin(); it != blocks.rend(); ++it) {
        work.push_back(it->first);
        queued.insert(it->first);
    }
    while (!work.empty()) {
        const uint32_t b = work.front();
        work.pop_front();
        queued.erase(b);
        const auto& s = succ.at(b);
        uint8_t o = s.opaque ? kAll : 0;
        if (!s.opaque)
            for (const uint32_t t : s.targets) o |= in.at(t);
        out[b] = o;
        const uint8_t i = opaque_starts.contains(b) ? kAll : live_in(blocks.at(b).words, o);
        if (i != in[b]) {
            in[b] = i;
            const auto p = preds.find(b);
            if (p != preds.end())
                for (const uint32_t q : p->second)
                    if (queued.insert(q).second) work.push_back(q);
        }
    }
    return out;
}
} // namespace nwiiu::recomp::crlive
