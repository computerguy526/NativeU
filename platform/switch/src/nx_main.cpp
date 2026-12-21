// nxm1: Switch (libnx) entry point of a NativeU title. Mirrors the generated runner (project_generator.cpp
// runner_source) with the SDL window replaced by the deko3d presenter. Paths on the SD card:
//   sdmc:/switch/nxport-yoshi/content/   the USER's own dump (code/ content/ meta/, update merged), never bundled
//   sdmc:/switch/nxport-yoshi/env.txt    optional NWIIU_* settings, K=V per line
//   sdmc:/switch/nxport-yoshi/save/      saves
//   sdmc:/nxport/                        log, stdout, self-captured frames
#include "nwiiu/analyzer/rpx.h"
#include "nwiiu/analyzer/target.h"
#include "nwiiu/recomp/runner_cli.h"
#include "runtime/machine.h"

#include "nx/nx_platform.h"
#include "nx/nx_present.h"

#include <switch.h>
#include <sys/stat.h>

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <map>
#include <string>
#include <vector>

void register_recompiled_blocks(nwii::runtime::Executor& executor);

// profile_target() / profile_hooks(), cut from the generated main.cpp at configure time.
#include "nx_profile.inc"

namespace {
using namespace nwii;
using Clock = std::chrono::steady_clock;

// POSIX-style absolute paths: libnx resolves "/..." on the default device (sdmc), and std::filesystem
// treats them as absolute (a "sdmc:/" prefix would read as a relative first component).
constexpr const char* kRoot = "/switch/nxport-yoshi";

// Receives GX2 events on the guest thread; presents every swap of the TV scan buffer.
class NxRenderer {
public:
    explicit NxRenderer(runtime::CafeRuntime& cafe) : gx2_(cafe.gx2()) {
        gx2_.attach_event_callback(this, &NxRenderer::on_event_thunk);
        t0_ = Clock::now();
    }
    uint64_t swaps() const { return swaps_.load(std::memory_order_relaxed); }

private:
    static void on_event_thunk(void* self, runtime::Gx2Event event, const runtime::Gx2State& state) {
        static_cast<NxRenderer*>(self)->on_event(event, state);
    }

    void on_event(runtime::Gx2Event event, const runtime::Gx2State& state) {
        if (event != runtime::Gx2Event::swap_scan_buffers) return;
        const uint64_t swap = swaps_.fetch_add(1, std::memory_order_relaxed) + 1;
        const auto& scan = state.tv_scan_buffer;
        bool have = false;
        if (scan.valid && scan.width != 0 && scan.height != 0) {
            pixels_.resize(size_t{scan.width} * scan.height * 4);
            have = gx2_.copy_scan_buffer(1, pixels_);
        }
        presenter_.present_rgba(have ? pixels_.data() : nullptr, have ? scan.width : 0, have ? scan.height : 0);
        if (swap == 1) {
            nx::log("nxm1: FIRST GX2 SWAP: tv scan valid=%d %ux%u fmt=0x%x addr=0x%08x copied=%d; deko3d presented slot",
                    scan.valid, scan.width, scan.height, scan.format, scan.address, have);
        }
        if (have && (swap == 1 || swap == 60 || swap == 300 || swap % 1200 == 0)) {
            char path[96];
            std::snprintf(path, sizeof path, "sdmc:/nxport/scan_%05llu.ppm", static_cast<unsigned long long>(swap));
            const bool ok = nx::write_ppm(path, pixels_.data(), scan.width, scan.height, 2);
            std::vector<uint8_t> back;
            const bool rb = presenter_.read_back(back);
            uint64_t sum = 0;
            for (size_t i = 0; i < pixels_.size(); i += 4) sum += pixels_[i] + pixels_[i + 1] + pixels_[i + 2];
            nx::log("nxm1: capture swap=%llu scan_ppm=%s mean=%.1f presented_readback=%s centre=%u,%u,%u",
                    static_cast<unsigned long long>(swap), ok ? "ok" : "fail",
                    pixels_.empty() ? 0.0 : double(sum) / double(pixels_.size() / 4 * 3), rb ? "ok" : "fail",
                    rb ? back[(360 * 1280 + 640) * 4] : 0, rb ? back[(360 * 1280 + 640) * 4 + 1] : 0,
                    rb ? back[(360 * 1280 + 640) * 4 + 2] : 0);
        }
        if (swap % 60 == 0) {
            const double s = std::chrono::duration<double>(Clock::now() - t0_).count();
            const auto w = nx::window_stats();
            const auto m = nx::memory_totals();
            nx::log("nxm1: swap=%llu t=%.1fs fps=%.1f mem used=%llu/%llu MiB window=%llu MiB",
                    static_cast<unsigned long long>(swap), s, s > 0 ? double(swap) / s : 0.0,
                    static_cast<unsigned long long>(m.used >> 20), static_cast<unsigned long long>(m.total >> 20),
                    static_cast<unsigned long long>(w.committed_bytes >> 20));
        }
    }

    runtime::Gx2Runtime& gx2_;
    nx::Presenter presenter_;
    std::vector<uint8_t> pixels_;
    std::atomic<uint64_t> swaps_{0};
    Clock::time_point t0_;
};

std::atomic<int> g_exit_code{0};

void run_title(void*) {
    try {
        nwiiu::recomp::RunnerOptions options;
        options.input = std::string(kRoot) + "/content/code/pj023.rpx";
        if (const char* rpx = std::getenv("NWIIU_NX_RPX")) options.input = rpx;
        options.title_root = std::filesystem::path(options.input).parent_path().parent_path();
        options.save_root = std::string(kRoot) + "/save";
        options.max_instructions = ~uint64_t{0};
        const uint64_t exit_swap = std::getenv("NWIIU_EXIT_SWAP") ? std::strtoull(std::getenv("NWIIU_EXIT_SWAP"), nullptr, 10) : 0;

        nx::log("nxm1: loading %s", options.input.c_str());
        auto rpx = nwiiu::analyzer::load_rpx(options.input, profile_target());
        nx::log("nxm1: rpx loaded; making execution image");
        auto image = runtime::make_execution_image(rpx);
        runtime::Machine machine(image, options.title_root, options.save_root, options.shared_font, profile_hooks());
        register_recompiled_blocks(machine.executor());
        auto m = nx::memory_totals();
        nx::log("nxm1: machine ready, %llu blocks registered path; mem used=%llu/%llu MiB",
                0ull, static_cast<unsigned long long>(m.used >> 20), static_cast<unsigned long long>(m.total >> 20));
        NxRenderer display(machine.cafe_runtime());

        runtime::ExecutionStop stop;
        uint64_t executed = 0;
        auto last_beat = Clock::now();
        while (appletMainLoop()) {
            stop = machine.run(1'000'000, runtime::kSchedulerQuantum);
            executed += stop.instruction_count;
            if (Clock::now() - last_beat > std::chrono::seconds(5)) {
                last_beat = Clock::now();
                m = nx::memory_totals();
                nx::log("nxm1: beat instr=%llu swaps=%llu native=%llu fallback=%llu used=%llu MiB",
                        static_cast<unsigned long long>(executed), static_cast<unsigned long long>(display.swaps()),
                        static_cast<unsigned long long>(machine.executor().native_dispatch_count()),
                        static_cast<unsigned long long>(machine.executor().native_fallback_count()),
                        static_cast<unsigned long long>(m.used >> 20));
            }
            if (stop.category != runtime::StopCategory::instruction_budget) break;
            if (exit_swap != 0 && display.swaps() >= exit_swap) {
                nx::log("nxm1: NWIIU_EXIT_SWAP %llu reached", static_cast<unsigned long long>(exit_swap));
                break;
            }
        }
        stop.instruction_count = executed;
        nx::log("nxm1: stop: %s", nwiiu::recomp::format_stop(stop).c_str());
        g_exit_code = 0;
    } catch (const std::exception& error) {
        nx::log("nxm1: ERROR %s", error.what());
        g_exit_code = 2;
    }
}
}  // namespace

int main(int, char**) {
    mkdir("sdmc:/nxport", 0777);
    std::freopen("sdmc:/nxport/stdout.txt", "w", stdout);
    std::freopen("sdmc:/nxport/stderr.txt", "w", stderr);
    nx::log_open("sdmc:/nxport/yoshi_log.txt");
    const int env = nx::load_env_file("/switch/nxport-yoshi/env.txt");
    const auto m = nx::memory_totals();
    nx::log("nxm1: NativeU on Horizon, build " __DATE__ " " __TIME__ "; env lines=%d; mem total=%llu MiB used=%llu MiB "
            "alias=%llu MiB sysres=%llu KiB",
            env, static_cast<unsigned long long>(m.total >> 20), static_cast<unsigned long long>(m.used >> 20),
            static_cast<unsigned long long>(m.alias_region >> 20),
            static_cast<unsigned long long>(m.system_resource >> 10));
    // The guest runs on its own thread with a large stack: recompiled code nests host calls deeply.
    Thread thread;
    const size_t stack = size_t{16} << 20;
    Result rc = threadCreate(&thread, run_title, nullptr, nullptr, stack, 0x2C, -2);
    if (R_SUCCEEDED(rc)) rc = threadStart(&thread);
    if (R_FAILED(rc)) {
        nx::log("nxm1: threadCreate failed 0x%x", rc);
        return 1;
    }
    threadWaitForExit(&thread);
    threadClose(&thread);
    nx::log("nxm1: NXDONE exit=%d", g_exit_code.load());
    nx::log_close();
    return g_exit_code.load();
}
