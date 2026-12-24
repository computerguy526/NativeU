// nxa64s1: registers the direct-A64 function tier (tools/wiiu_a64_emit.py --flavour nx output, linked with
// -DNWIIU_NX_FN_TIER_S=<fn.S>) with the runtime before main. NWIIU_FN_TIER=off|hot|verify[:N] picks the mode at
// run time (default off: the tier is linked but never entered).
#include "runtime/fn_tier.h"

#include <cstdint>

extern "C" const nwii::runtime::fn_tier::FnEntry nufn_table[];
extern "C" const uint64_t nufn_table_count;
extern "C" uint32_t nufn_enter(nwii::runtime::CPUContext*, void*);

namespace {
const bool g_registered = [] {
    nwii::runtime::fn_tier::register_table(nufn_table, static_cast<size_t>(nufn_table_count), &nufn_enter);
    return true;
}();
}  // namespace
