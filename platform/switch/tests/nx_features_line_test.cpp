#include "nx/features_line.h"
#include <cstdio>
#include <map>
#include <string>

static int fails = 0;
static void req(bool c, const char* m) { if (!c) { std::fprintf(stderr, "FAIL: %s\n", m); ++fails; } }

int main() {
    std::map<std::string, std::string> env;
    auto get = [&](const char* k) -> const char* { auto it = env.find(k); return it == env.end() ? nullptr : it->second.c_str(); };
    std::string l = nwii::nx::features::line(get);
    req(l.rfind("features: | off: bpe", 0) == 0, "empty env: nothing on, bpe first in off");
    env = {{"NWIIU_HLE_BPE", "1"}, {"NWIIU_RENDER_THREAD_RING", "1024"}, {"NWIIU_NX_UNIFORM_HASH", "0"},
           {"NWIIU_REWRITES", "taskmgr_wait"}, {"NWIIU_SPLASH", "1"}};
    l = nwii::nx::features::line(get);
    req(l.find("features: bpe ring=1024 rewrites=taskmgr_wait splash |") == 0, "values shown when not 1, order kept");
    req(l.find(" uni_hash") != std::string::npos && l.find("uni_hash") > l.find("| off:"), "=0 counts as off");
    env["NWIIU_DL_RERECORD_ORPHAN"] = "1";
    l = nwii::nx::features::line(get);
    req(l.find(" dl_orphan splash |") != std::string::npos, "nxrerec word listed when on");
    env.erase("NWIIU_DL_RERECORD_ORPHAN");
    env["NWIIU_BENCH"] = "BPEA";
    l = nwii::nx::features::line(get);
    req(l.find(" splash bench=BPEA |") != std::string::npos, "bench alone keeps the splash on (passive logging)");
    req(l.find("bench=BPEA") != std::string::npos, "bench value shown");
    env["NWIIU_EXIT_SWAP"] = "0";
    req(nwii::nx::features::line(get).find(" splash bench=BPEA |") != std::string::npos, "EXIT_SWAP=0 does not force splash off");
    env["NWIIU_EXIT_SWAP"] = "4600";
    req(nwii::nx::features::line(get).find("splash(off:scripted)") != std::string::npos, "EXIT_SWAP>0 forces splash off");
    req(nwii::nx::features::codegen_suffix(nullptr).empty() && nwii::nx::features::codegen_suffix("").empty(),
        "no codegen words: nothing appended");
    req(nwii::nx::features::codegen_suffix("psq_gqr0") == " | codegen: psq_gqr0", "codegen words appended");
    if (!fails) std::printf("nx_features_line_test: ok\n");
    return fails ? 1 : 0;
}
