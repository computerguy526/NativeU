// nxm1 host tool: NativeU shader cache (tr/*.nwtr pipelines, st/*.nwst stages: SPIR-V from the USER's own
// harvest) -> deko3d GLSL (dk_glsl) -> uam -> DKSH, keyed by the cache key. The output stays on the USER's
// machine; it is never shipped. Usage:
//   nx_dksh_build <shader cache dir> <out dir> [uam path] [jobs]
// Writes <out>/<key>.<vert|frag>.glsl/.dksh and <out>/report.tsv (key, stage, glsl, uam, bytes, first error line).
#include "dk_glsl.h"
#include "runtime/latte_shader.h"
#include "runtime/shader_cache.h"

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <span>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

namespace fs = std::filesystem;
using nwii::nx::DkGlslStage;

namespace {
struct Job {
    std::string key;
    std::vector<uint32_t> spirv;
};

std::vector<uint8_t> read_all(const fs::path& path) {
    std::ifstream in(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

// Cache record = 40-byte header (magic, version, key lo/hi, payload size, fnv64; shader_cache.cpp wrap())
// + payload. The tool only reads, so a bad record is counted and left alone.
std::span<const uint8_t> payload_of(const std::vector<uint8_t>& file) {
    constexpr size_t kHeader = 40;
    if (file.size() < kHeader) return {};
    uint64_t size = 0;
    std::memcpy(&size, file.data() + 24, sizeof size);
    if (size != file.size() - kHeader) return {};
    return std::span<const uint8_t>(file).subspan(kHeader);
}

std::string first_line(const fs::path& path) {
    std::ifstream in(path);
    std::string line, keep;
    while (std::getline(in, line)) {
        if (line.find("error") != std::string::npos) return line.substr(0, 160);
        if (keep.empty()) keep = line.substr(0, 160);
    }
    return keep;
}
}  // namespace

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "usage: nx_dksh_build <cache dir> <out dir> [uam] [jobs]\n";
        return 2;
    }
    const fs::path cache = argv[1], out = argv[2];
    const std::string uam = argc > 3 ? argv[3] : "uam";
    const unsigned jobs = argc > 4 ? unsigned(std::atoi(argv[4])) : 4;
    fs::create_directories(out);

    std::vector<Job> work;
    size_t unreadable = 0;
    if (fs::exists(cache / "tr"))
        for (const auto& entry : fs::directory_iterator(cache / "tr")) {
            if (entry.path().extension() != ".nwtr") continue;
            nwii::runtime::LatteTranslation t;
            const auto bytes = read_all(entry.path());
            if (!nwii::runtime::shcache::deserialize_translation(payload_of(bytes), t)) { ++unreadable; continue; }
            const std::string key = entry.path().stem().string();
            if (!t.vertex_spirv.empty()) work.push_back({key + ".tr.vs", std::move(t.vertex_spirv)});
            if (!t.fragment_spirv.empty()) work.push_back({key + ".tr.ps", std::move(t.fragment_spirv)});
        }
    if (fs::exists(cache / "st"))
        for (const auto& entry : fs::directory_iterator(cache / "st")) {
            if (entry.path().extension() != ".nwst") continue;
            nwii::runtime::LatteStage s;
            const auto bytes = read_all(entry.path());
            if (!nwii::runtime::shcache::deserialize_stage(payload_of(bytes), s)) { ++unreadable; continue; }
            if (!s.spirv.empty()) work.push_back({entry.path().stem().string() + ".st", std::move(s.spirv)});
        }
    std::cerr << "nx_dksh_build: " << work.size() << " stages, " << unreadable << " unreadable records\n";

    std::mutex report_mutex;
    std::ofstream report(out / "report.tsv");
    report << "key\tstage\tglsl\tuam\tdksh_bytes\tnote\n";
    std::atomic<size_t> next{0}, glsl_ok{0}, uam_ok{0};
    std::atomic<uint64_t> dksh_bytes{0};
    auto worker = [&] {
        for (size_t i; (i = next.fetch_add(1)) < work.size();) {
            const Job& job = work[i];
            const auto conv = nwii::nx::spirv_to_deko_glsl(job.spirv);
            std::string uam_state = "-", note = conv.error;
            uint64_t bytes = 0;
            const char* stage = nwii::nx::uam_stage_name(conv.stage);
            if (conv.ok) {
                ++glsl_ok;
                const fs::path glsl = out / (job.key + "." + stage + ".glsl");
                const fs::path dksh = out / (job.key + "." + stage + ".dksh");
                const fs::path log = out / (job.key + "." + stage + ".uam.txt");
                std::ofstream(glsl) << conv.glsl;
                const std::string cmd = "'" + uam + "' -s " + stage + " -o '" + dksh.string() + "' '" +
                                        glsl.string() + "' > '" + log.string() + "' 2>&1";
                if (std::system(cmd.c_str()) == 0 && fs::exists(dksh)) {
                    ++uam_ok;
                    bytes = fs::file_size(dksh);
                    dksh_bytes += bytes;
                    uam_state = "ok";
                    fs::remove(log);
                } else {
                    uam_state = "fail";
                    note = first_line(log);
                }
            }
            std::lock_guard lock(report_mutex);
            report << job.key << '\t' << (stage ? stage : "?") << '\t' << (conv.ok ? "ok" : "fail") << '\t'
                   << uam_state << '\t' << bytes << '\t' << note << '\n';
        }
    };
    std::vector<std::thread> threads;
    for (unsigned t = 0; t < (jobs ? jobs : 1); ++t) threads.emplace_back(worker);
    for (auto& t : threads) t.join();
    std::printf("nx_dksh_build: stages=%zu glsl_ok=%zu uam_ok=%zu dksh_total=%.1f MB\n", work.size(),
                glsl_ok.load(), uam_ok.load(), dksh_bytes.load() / 1e6);
    return uam_ok == work.size() ? 0 : 1;
}
