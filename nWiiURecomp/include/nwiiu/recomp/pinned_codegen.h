#pragma once

// pinregs (2026-12-22): text pieces of the --pinned-args block flavour
// (runtime/pinned_args.h describes the calling convention and the views).
// Kept apart from native_generator.cpp so the flavour stays a handful of
// `if (pin_abi)` branches there.

#include <cstdint>
#include <span>
#include <string>
#include <string_view>

namespace nwiiu::recomp::pinned {
// Symbol of the pinned-convention body of a block; the plain symbol stays the
// standard-convention entry.
inline std::string symbol(std::string_view plain) {
    return std::string(plain) + "_p";
}

// Instructions whose helpers index the GPR file with a run-time value (the
// pinned locals would have to live in memory) or are not forced inline over
// the views (paired-single quantized loads / stores). A block holding one is
// emitted in fallback form.
inline bool pin_safe(uint32_t word) {
    const uint32_t opcode = word >> 26;
    const uint32_t xo = (word >> 1) & 0x3FF;
    switch (opcode) {
    case 46: case 47:            // lmw, stmw
    case 56: case 57: case 60: case 61:  // psq_l, psq_lu, psq_st, psq_stu
        return false;
    case 4: {
        const uint32_t xo6 = (word >> 1) & 0x3F;
        return !(xo6 == 6 || xo6 == 7 || xo6 == 38 || xo6 == 39);  // psq_*x
    }
    case 31:
        // lswx, lswi, stswx, stswi
        return !(xo == 533 || xo == 597 || xo == 661 || xo == 725);
    default:
        return true;
    }
}

inline bool pin_safe(std::span<const uint32_t> words) {
    for (const uint32_t word : words)
        if (!pin_safe(word)) return false;
    return true;
}

// The plain body text, retargeted at the helpers built over the views.
inline std::string retarget(std::string body) {
    constexpr std::string_view from = "nwii::runtime::ppc::";
    constexpr std::string_view to = "nwii::runtime::pin::ppc::";
    for (size_t at = 0; (at = body.find(from, at)) != std::string::npos;
         at += to.size())
        body.replace(at, from.size(), to);
    return body;
}

inline std::string declaration(std::string_view plain) {
    return "extern \"C\" NWII_PIN_CC void " + symbol(plain) +
           "(NWII_PIN_TYPES);\n";
}

// Function head. Pinned form: `cpu` / `memory` are the views. Fallback form:
// they are the real objects and the arguments are spilled first.
// `mark` (nxcode): the --hot-order attribute text of the block
// (NWII_HOT_BLOCK / NWII_WARM_BLOCK + space, or empty); it goes on the
// pinned body, which is the code that runs in chains.
inline std::string head(std::string_view plain, bool pinned_form,
                        std::string_view mark = {}) {
    std::string text = "\nextern \"C\" " + std::string(mark) + "NWII_PIN_CC void " + symbol(plain) +
                       "(NWII_PIN_PARAMS) {\n";
    if (pinned_form) {
        text += "    nwii::runtime::pin::CPUContextView cpu{nwii_pin_cpu, nwii_pin_budget,\n"
                "        nwii_pin_g0, nwii_pin_g1, nwii_pin_g2, nwii_pin_g3, nwii_pin_g4};\n"
                "    nwii::runtime::pin::GuestMemoryView memory{nwii_pin_attr, nwii_pin_base};\n";
    } else {
        text += "    nwii::runtime::CPUContext& cpu = nwii_pin_cpu;\n"
                "    nwii::runtime::GuestMemory& memory = nwii::runtime::pin::memory_object();\n"
                "    nwii::runtime::pin::spill(cpu, nwii_pin_budget, nwii_pin_g0, nwii_pin_g1,\n"
                "                              nwii_pin_g2, nwii_pin_g3, nwii_pin_g4);\n";
    }
    return text + "    (void)memory;\n";
}

// Standard-convention entry kept under the plain symbol.
inline std::string entry(std::string_view plain) {
    return "\nextern \"C\" void " + std::string(plain) +
           "(nwii::runtime::CPUContext& cpu,\n"
           "                               nwii::runtime::GuestMemory& memory) {\n"
           "    nwii::runtime::pin::enter(&" + symbol(plain) + ", cpu, memory);\n"
           "}\n";
}
} // namespace nwiiu::recomp::pinned
