// nxbest4: one boot-log line naming every active speed/feature word, so a HW log proves what ran.
// Pure logic: the getter is injected (std::getenv on the device, a map in the test).
#pragma once
#include <cstring>
#include <string>

namespace nwii::nx::features {

struct Word { const char* label; const char* env; };

// Order = the line order. Labels are short; the value is printed when it is not plain "1".
inline constexpr Word kWords[] = {
    {"bpe", "NWIIU_HLE_BPE"},
    {"leaf_import", "NWIIU_LEAF_IMPORT"},
    {"hle_leaf", "NWIIU_HLE_LEAF"},
    {"refill", "NWIIU_RENDER_THREAD_REFILL"},
    {"ring", "NWIIU_RENDER_THREAD_RING"},
    {"uni_sparse", "NWIIU_NX_UNIFORM_SPARSE"},
    {"uni_hash", "NWIIU_NX_UNIFORM_HASH"},
    {"uni_cached", "NWIIU_NX_UNIFORM_CACHED"},
    {"resident_index", "NWIIU_NX_RESIDENT_INDEX"},
    {"draw_memo", "NWIIU_SHADER_DRAW_MEMO"},
    {"uni_bulk", "NWIIU_NX_UNIFORM_BULK"},
    {"load_boost", "NWIIU_NX_LOAD_BOOST"},
    {"load_block", "NWIIU_LOAD_BLOCK"},
    {"rewrites", "NWIIU_REWRITES"},
    {"pad_latch", "NWIIU_PAD_LATCH_FRAMES"},
    {"window", "NWIIU_NX_GUEST_WINDOW"},
    {"granule_kb", "NWIIU_NX_WINDOW_GRANULE_KB"},
    {"splash", "NWIIU_SPLASH"},
    {"target_fps", "NWIIU_NX_TARGET_FPS"},
    {"audio", "NWIIU_NX_AUDIO"},
    {"bench", "NWIIU_BENCH"},
};

// "features: bpe leaf_import ring=1024 ... | off: uni_hash ..." ; a word is on when set and not "0"/"".
// Splash is forced off by the shim under NWIIU_BENCH / NWIIU_EXIT_SWAP>0: shown as splash(off:bench).
template <class Get>
std::string line(Get get) {
    std::string on = "features:", off;
    const char* bench = get("NWIIU_BENCH");
    const char* exit_swap = get("NWIIU_EXIT_SWAP");
    const bool rig = (bench && *bench) || (exit_swap && *exit_swap && std::strcmp(exit_swap, "0") != 0);
    for (const Word& w : kWords) {
        const char* v = get(w.env);
        const bool set = v && *v && std::strcmp(v, "0") != 0;
        if (!set) { off += ' '; off += w.label; continue; }
        on += ' '; on += w.label;
        if (std::strcmp(w.label, "splash") == 0 && rig) { on += "(off:bench)"; continue; }
        if (std::strcmp(v, "1") != 0) { on += '='; on += v; }
    }
    return on + " | off:" + off;
}

}  // namespace nwii::nx::features
