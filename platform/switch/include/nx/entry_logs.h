#pragma once
// best7x nxentrylog (hw37, 12-23): every hbmenu entry of one NRO writes the same sdmc:/nxport files, so the next entry's
// run truncated the previous entry's stderr / yoshi_log (the rerecord test's logs were lost when the profile entry ran).
// At start the previous run's files move to sdmc:/nxport/runs/<previous entry>/ (entry.txt names it; NWIIU_NX_ENTRY,
// "main" when unset), then this run's entry is written to entry.txt. The newest run stays in sdmc:/nxport/ (tools
// unchanged); every entry keeps its own last run. yoshi_boot.txt stays (append-only, split by run).
#include <cstddef>
#include <string>

namespace nwii::nx::entrylog {

constexpr const char* kFiles[] = {"stdout.txt", "stderr.txt", "yoshi_log.txt", "watchdog.txt", "bench.csv", "prof.tsv"};

// Entry name -> directory name: [A-Za-z0-9_-] kept, anything else '_', max 32 chars, "" -> "main".
inline std::string dir_name(const char* entry) {
    std::string out;
    if (entry != nullptr)
        for (const char* p = entry; *p && out.size() < 32; ++p) {
            const char c = *p;
            if (c == '\n' || c == '\r') break;
            const bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-';
            out.push_back(ok ? c : '_');
        }
    if (out.empty()) out = "main";
    return out;
}

}  // namespace nwii::nx::entrylog
