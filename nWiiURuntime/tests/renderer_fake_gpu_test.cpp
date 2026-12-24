// nxdrawpkt2: the renderer wiring (wiiu_renderer.h) on a fake SDL_GPU device (fake_sdl_gpu.h, the shape of the
// Switch deko3d shim). A real WiiURenderer (SDL dummy video / audio, software present renderer) runs the live
// render thread (NWIIU_RENDER_THREAD=1) on a GX2 command stream issued through the real Gx2Runtime HLE: two
// recorded display lists (sites; list A called twice per frame), with guest edits on a fixed schedule, each
// notified the way the title does (GX2Invalidate): vertex bytes, texture image content, the pixel program, then a
// list re-recorded with other state. (Display lists carry texture descriptors and index data by value, so a
// descriptor or index edit after recording is not seen by any mode.) Each edit must change the draws of the
// frame it lands in. Synthetic Latte programs (the latte_shader_test shapes) and synthetic surfaces only.
// The scenario runs in a child process per NWIIU_NX_DRAW_PACKET mode (off / 1 / verify; renderer words are read
// once per process). Every draw the fake device receives (pipeline serial, bound vertex / index content hashes,
// texture + sampler serials, uniform hashes, draw arguments) is folded into a digest. Pass: the same digest and
// draw count in all three modes, draws > 0, every slot hit in mode 1, `bad=0` for every slot in verify.
#include "fake_sdl_gpu.h"
#include "runtime/cafe_runtime.h"
#include "runtime/execution_image.h"
#include "runtime/executor.h"
#include "runtime/wiiu_renderer.h"
#include "test_support.h"

#include <array>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <initializer_list>
#include <iterator>
#include <regex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

using namespace nwii::runtime;

namespace {
constexpr uint32_t kReturn = 0x02000000, kData = 0x10000000, kList = 0x30000000, kStack = 0x40000000;
enum : uint32_t {
    Begin, End, Call, DrawIndexed, VShader, PShader, FShader, Attrib, PTexture, Sampler, ColorBuffer, Masks,
    Swap, DrawDone, Invalidate, kCount
};
constexpr std::array<const char*, kCount> kNames{
    "GX2BeginDisplayListEx", "GX2EndDisplayList", "GX2CallDisplayList", "GX2DrawIndexedEx",
    "GX2SetVertexShader", "GX2SetPixelShader", "GX2SetFetchShader", "GX2SetAttribBuffer", "GX2SetPixelTexture",
    "GX2SetPixelSampler", "GX2SetColorBuffer", "GX2SetTargetChannelMasks", "GX2SwapScanBuffers", "GX2DrawDone",
    "GX2Invalidate"};

// ---- synthetic Latte programs (little-endian words, as latte_shader_test builds them) ----
void put_word(std::vector<uint8_t>& b, size_t o, uint32_t v) {
    b[o] = uint8_t(v), b[o + 1] = uint8_t(v >> 8), b[o + 2] = uint8_t(v >> 16), b[o + 3] = uint8_t(v >> 24);
}
uint32_t cf_normal(uint32_t address, uint32_t opcode, uint32_t count, bool end = false) {
    return (opcode << 23) | ((count - 1) << 10) | (uint32_t{end} << 21) | 0x80000000u | address;
}
uint32_t cf_export(uint32_t gpr, uint32_t type, uint32_t base) { return base | (type << 13) | (gpr << 15); }
uint32_t cf_export_word(bool end) {
    return (0x28u << 23) | (1u << 28) | (uint32_t{end} << 21) | 0x80000000u | (1u << 3) | (2u << 6) | (3u << 9);
}
uint32_t alu_mov_word0(uint32_t source, uint32_t channel, bool last) {
    return source | (channel << 10) | (uint32_t{last} << 31);
}
uint32_t alu_mov_word1(uint32_t destination, uint32_t channel) {
    return (0x19u << 7) | (1u << 4) | (destination << 21) | (channel << 29);
}
std::vector<uint8_t> vertex_program() {
    std::vector<uint8_t> b(48);
    put_word(b, 0, 0);
    put_word(b, 4, cf_normal(0, 0x13, 1));
    put_word(b, 8, 4);
    put_word(b, 12, (8u << 26) | ((2u - 1) << 18) | 0x80000000u);
    put_word(b, 16, cf_export(0, 1, 60));
    put_word(b, 20, cf_export_word(false));
    put_word(b, 24, cf_export(1, 2, 0));
    put_word(b, 28, cf_export_word(true));
    put_word(b, 32, alu_mov_word0(1, 0, false));
    put_word(b, 36, alu_mov_word1(0, 0));
    put_word(b, 40, alu_mov_word0(1, 1, true));
    put_word(b, 44, alu_mov_word1(0, 1));
    return b;
}
std::vector<uint8_t> pixel_program() {
    std::vector<uint8_t> b(32);
    put_word(b, 0, 2);
    put_word(b, 4, cf_normal(2, 1, 1));
    put_word(b, 8, cf_export(0, 0, 0));
    put_word(b, 12, cf_export_word(true));
    put_word(b, 16, 0x10u);
    put_word(b, 20, 0xF00D1000u);
    put_word(b, 24, 0x10800000u);
    return b;
}
std::vector<uint8_t> fetch_program() {
    std::vector<uint8_t> b(32);
    put_word(b, 0, 2);
    put_word(b, 4, cf_normal(2, 3, 1));
    put_word(b, 8, 0);
    put_word(b, 12, cf_normal(0, 0x14, 1));
    put_word(b, 16, 0x1C00A001u);
    put_word(b, 20, 0x27961000u);
    put_word(b, 24, 0x000A0000u);
    return b;
}

// ---- guest layout ----
constexpr uint32_t kVs = kData + 0x3000, kPs = kData + 0x3600, kFs = kData + 0x3A00;
constexpr uint32_t kVsProg = kData + 0x6000, kPsProg = kData + 0x6400, kFsProg = kData + 0x6800;
constexpr uint32_t kColor = kData + 0x1000, kTexA = kData + 0x1200, kTexB = kData + 0x1400;
constexpr uint32_t kSamp = kData + 0x1600;
constexpr uint32_t kVb0 = kData + 0x10000, kVb1 = kData + 0x11000;  // own pages (generations are per 4 KiB)
constexpr uint32_t kIb0 = kData + 0x12000, kIb1 = kData + 0x13000;
constexpr uint32_t kImg = kData + 0x20000, kImgA = kData + 0x40000, kImgB = kData + 0x41000;

struct Scenario {
    ExecutionImage image;
    std::unique_ptr<CafeRuntime> runtime;
    std::unique_ptr<Executor> executor;
    Scenario() {
        const std::array<uint8_t, 4> branch{0x48, 0, 0, 0};
        image.memory.map(kReturn, 4, {true, false, true}, branch);
        image.memory.map(kData, 0x80000, {true, true, false});
        image.memory.map(kList, 0x8000, {true, true, false});
        image.memory.map(kStack, 0x10000, {true, true, false});
        for (uint32_t i = 0; i < kNames.size(); ++i)
            image.imports.emplace(0xC0000000 + i * 4, ImportTarget{"gx2", kNames[i]});
        runtime = std::make_unique<CafeRuntime>(image);
        executor = std::make_unique<Executor>(image);
        runtime->register_imports(*executor);
        auto& m = image.memory;
        const auto bytes = [&](uint32_t a, const std::vector<uint8_t>& b) { m.write_bytes(a, b, 0); };
        bytes(kVsProg, vertex_program());
        bytes(kPsProg, pixel_program());
        bytes(kFsProg, fetch_program());
        m.write32(kVs + 0xD0, 48, 0), m.write32(kVs + 0xD4, kVsProg, 0);
        // VS regs: semantic table (word 16 = count, 17.. = ids) naming every fetch semantic, so the fetch
        // shader's input is kept (latte_vertex_inputs)
        m.write32(kVs + 16 * 4, 32, 0);
        for (uint32_t i = 0; i < 32; ++i) m.write32(kVs + (17 + i) * 4, i, 0);
        m.write32(kPs + 0xA4, 32, 0), m.write32(kPs + 0xA8, kPsProg, 0);
        m.write32(kFs + 0x08, 32, 0), m.write32(kFs + 0x0C, kFsProg, 0);
        surface(kColor, 64, 64, kImg, 2);
        surface(kTexA, 16, 16, kImgA, 1);
        surface(kTexB, 16, 16, kImgB, 1);
        for (uint32_t i = 0; i < 16; ++i) m.write32(kSamp + i * 4, 0, 0);
        vertices(kVb0, 1);
        vertices(kVb1, 2);
        indices(kIb0, 0);
        indices(kIb1, 1);
        for (uint32_t i = 0; i < 16 * 16; ++i) m.write32(kImgA + i * 4, 0xFF0000FFu + i, 0), m.write32(kImgB + i * 4, 0x00FF00FFu + i, 0);
    }
    void surface(uint32_t a, uint32_t w, uint32_t h, uint32_t image_address, uint32_t use) {
        auto& m = image.memory;
        for (uint32_t o = 0; o < 0xA0; o += 4) m.write32(a + o, 0, 0);
        m.write32(a + 0x00, 1, 0);          // dim 2D
        m.write32(a + 0x04, w, 0);
        m.write32(a + 0x08, h, 0);
        m.write32(a + 0x0C, 1, 0);          // depth
        m.write32(a + 0x10, 1, 0);          // mips
        m.write32(a + 0x14, 0x1A, 0);       // RGBA8 unorm
        m.write32(a + 0x1C, use, 0);
        m.write32(a + 0x20, w * h * 4, 0);  // image size
        m.write32(a + 0x24, image_address, 0);
        m.write32(a + 0x30, 1, 0);          // linear aligned
        m.write32(a + 0x3C, w, 0);          // pitch
        m.write32(a + 0x84, 0x00010203, 0);  // component select
    }
    void vertices(uint32_t a, uint32_t seed) {
        for (uint32_t i = 0; i < 16; ++i)
            for (uint32_t c = 0; c < 4; ++c) {
                const float v = (c == 3) ? 1.0f : 0.1f * float(i % 4) * float(seed) - 0.5f + 0.01f * float(c);
                image.memory.write32(a + i * 16 + c * 4, std::bit_cast<uint32_t>(v), 0);
            }
    }
    void indices(uint32_t a, uint32_t shift) {
        for (uint32_t i = 0; i < 6; ++i) image.memory.write16(a + i * 2, static_cast<uint16_t>((i + shift) % 8), 0);
    }
    uint32_t issue(uint32_t id, std::initializer_list<uint32_t> args) {
        CPUContext cpu;
        cpu.pc = 0xC0000000 + id * 4;
        cpu.lr = kReturn;
        cpu.gpr[1] = kStack + 0x8000;
        uint32_t i = 3;
        for (auto a : args) cpu.gpr[i++] = a;
        executor->run(cpu, 1);
        if (cpu.pc != kReturn) {
            std::fprintf(stderr, "command %s did not return\n", kNames[id]);
            std::exit(3);
        }
        return cpu.gpr[3];
    }
    uint32_t record(uint32_t list, uint32_t tex, uint32_t vb, uint32_t ib) {
        issue(Begin, {list, 0x800, 0});
        issue(VShader, {kVs});
        issue(PShader, {kPs});
        issue(FShader, {kFs});
        issue(Masks, {0xF, 0, 0, 0, 0, 0, 0, 0});
        issue(PTexture, {tex, 0});
        issue(Sampler, {kSamp, 0});
        issue(Attrib, {0, 16 * 16, 16, vb});
        issue(DrawIndexed, {4, 6, 4, ib, 0, 1});
        return issue(End, {list});
    }
    // The guest side: record, then frames of two list calls each (sites), edits on a fixed schedule.
    void guest(int frames) {
        issue(ColorBuffer, {kColor, 0});
        uint32_t size_a = record(kList, kTexA, kVb0, kIb0);
        const uint32_t size_b = record(kList + 0x1000, kTexB, kVb1, kIb1);
        for (int f = 0; f < frames; ++f) {
            if (f == 40) {  // vertex bytes rewritten, notified (attribute buffer invalidate)
                vertices(kVb0, 3);
                issue(Invalidate, {0x41, kVb0, 0x100});
            }
            if (f == 80) {  // texture image content rewritten, notified (texture invalidate)
                for (uint32_t i = 0; i < 16 * 16; ++i) image.memory.write32(kImgB + i * 4, 0x0000FFFFu ^ i, 0);
                issue(Invalidate, {0x42, kImgB, 16 * 16 * 4});
            }
            if (f == 120) {  // pixel program rewritten, notified (shader invalidate)
                auto ps = pixel_program();
                put_word(ps, 16, 0x0Fu);
                image.memory.write_bytes(kPsProg, ps, 0);
                issue(Invalidate, {0x48, kPsProg, 32});
            }
            if (f == 160) size_a = record(kList, kTexB, kVb1, kIb0);  // list A re-recorded (new sites)
            issue(Call, {kList, size_a});
            issue(Call, {kList + 0x1000, size_b});
            issue(Call, {kList, size_a});
            issue(DrawDone, {});
            issue(Swap, {});
        }
        issue(DrawDone, {});
    }
};

int child() {
    // nxrecalloc: NWIIU_RFG_REC_ARENA=1|check forces the REC payload arenas on (no host threads here, so the
    // runtime word would be refused); recordings then take their payloads from core 0's arena.
    if (const char* a = std::getenv("NWIIU_RFG_REC_ARENA"))
        nwii::runtime::recarena::activate(std::string(a) == "check" ? 2 : 1);
    Scenario s;
    std::unique_ptr<WiiURenderer> renderer = std::make_unique<WiiURenderer>(s.image, *s.runtime);
    std::atomic<bool> done{false};
    std::thread guest([&] {
        s.guest(320);
        done = true;
    });
    while (!done.load()) s.runtime->gx2().main_service(2000);
    guest.join();
    for (int i = 0; i < 50; ++i) s.runtime->gx2().main_service(1000);
    const auto& log = fakegpu::log();
    // Each scheduled edit must be visible in the draws (else a stale packet result could not change the digest):
    // the frame before and the frame after an edit differ. 3 draws per frame (lists A, B, A).
    const auto frame = [&](size_t f) {
        uint64_t fh = 1469598103934665603ull;
        for (size_t i = 3 * f; i < 3 * f + 3 && i < log.draws.size(); ++i) fh = fakegpu::fnv(&log.draws[i], sizeof log.draws[i], fh);
        return fh;
    };
    bool edits = log.draws.size() == 3 * 320;
    for (const size_t at : {40, 80, 120, 160}) {
        const bool ok = frame(at - 1) != frame(at) && frame(at + 1) == frame(at);
        if (!ok) std::printf("edit at frame %zu: before=%016llx at=%016llx after=%016llx\n", at,
                             static_cast<unsigned long long>(frame(at - 1)), static_cast<unsigned long long>(frame(at)),
                             static_cast<unsigned long long>(frame(at + 1)));
        edits = edits && ok;
    }
    edits = edits && frame(10) == frame(11);  // and nothing else changes between frames
    std::printf("EDITS %s\n", edits ? "visible" : "NOT-VISIBLE");
    uint64_t h = 1469598103934665603ull;
    for (const auto& d : log.draws) h = fakegpu::fnv(&d, sizeof d, h);
    std::printf("RESULT draws=%zu digest=%016llx pipelines=%llu passes=%llu submits=%llu\n", log.draws.size(),
                static_cast<unsigned long long>(h), static_cast<unsigned long long>(log.pipelines_created),
                static_cast<unsigned long long>(log.render_passes), static_cast<unsigned long long>(log.submits));
    uint64_t arena_allocs = 0;
    for (size_t c = 0; c < nwii::runtime::recarena::kCores; ++c)
        arena_allocs += nwii::runtime::recarena::arena(c).stats.allocs.load();
    std::printf("ARENA allocs=%llu\n", static_cast<unsigned long long>(arena_allocs));
    std::fflush(stdout);
    renderer.reset();
    return 0;
}

std::string slurp(const std::string& path) {
    std::ifstream in(path);
    return {std::istreambuf_iterator<char>(in), {}};
}

struct Run {
    size_t draws{};
    std::string digest, err;
    uint64_t arena_allocs{};
};
Run run_mode(const std::string& self, const std::string& dir, const char* mode, const char* arena = nullptr) {
    if (mode) ::setenv("NWIIU_NX_DRAW_PACKET", mode, 1);
    else ::unsetenv("NWIIU_NX_DRAW_PACKET");
    if (arena) ::setenv("NWIIU_RFG_REC_ARENA", arena, 1);
    else ::unsetenv("NWIIU_RFG_REC_ARENA");
    const std::string tag = std::string(mode ? mode : "off") + (arena ? std::string("_arena") + arena : "");
    const std::string out = dir + "/rfg_" + tag + ".out", err = dir + "/rfg_" + tag + ".err";
    const std::string cmd = "'" + self + "' child > '" + out + "' 2> '" + err + "'";
    const int rc = std::system(cmd.c_str());
    Run r;
    r.err = slurp(err);
    const std::string o = slurp(out);
    std::smatch m;
    if (rc != 0 || !std::regex_search(o, m, std::regex("RESULT draws=(\\d+) digest=([0-9a-f]+)"))) {
        std::fprintf(stderr, "child mode=%s rc=%d\n--- stdout\n%s\n--- stderr (tail)\n%s\n", tag.c_str(), rc,
                     o.c_str(), r.err.size() > 4000 ? r.err.substr(r.err.size() - 4000).c_str() : r.err.c_str());
        test::require(false, "child run completes");
    }
    test::require(o.find("EDITS visible") != std::string::npos, "every scheduled edit changes the draws it should");
    r.draws = std::stoull(m[1]);
    r.digest = m[2];
    if (std::smatch a; std::regex_search(o, a, std::regex("ARENA allocs=(\\d+)"))) r.arena_allocs = std::stoull(a[1]);
    std::printf("mode=%s draws=%zu digest=%s arena_allocs=%llu\n", tag.c_str(), r.draws, r.digest.c_str(),
                static_cast<unsigned long long>(r.arena_allocs));
    return r;
}
// Last `pkt:` line: per slot hit/f and bad.
void check_pkt(const Run& r, bool verify) {
    const auto at = r.err.rfind("pkt: swap=");
    test::require(at != std::string::npos, "the pkt: line is printed");
    const std::string line = r.err.substr(at, r.err.find('\n', at) - at);
    std::printf("%s\n", line.c_str());
    for (const char* slot : {"shader", "tex", "geom", "pipe"}) {
        std::smatch m;
        const std::string pat = std::string(slot) + " look/f=[0-9.]+ hit/f=([0-9.]+) .*? bad=(\\d+)";
        test::require(std::regex_search(line, m, std::regex(pat)), std::string("slot section: ") + slot);
        test::require(std::stod(m[1]) > 0.0, std::string("slot hits: ") + slot);
        test::require(m[2] == "0", std::string("slot bad=0: ") + slot);
    }
    test::require(r.err.find("pkt-mismatch") == std::string::npos, "no pkt-mismatch line");
    (void)verify;
}
}  // namespace

int main(int argc, char** argv) {
    ::setenv("SDL_VIDEODRIVER", "dummy", 1);
    ::setenv("SDL_AUDIODRIVER", "dummy", 1);
    ::setenv("NWIIU_RENDER_DRIVER", "software", 1);
    if (argc > 1 && std::string(argv[1]) == "child") return child();
    // the stack the packet slots need (bob15-like), the rest default
    for (const auto& [k, v] : std::initializer_list<std::pair<const char*, const char*>>{
             {"NWIIU_RENDER_THREAD", "1"}, {"NWIIU_NX_DL_MEMO", "1"}, {"NWIIU_SHADER_MEMO", "1"},
             {"NWIIU_NX_GEN", "1"}, {"NWIIU_NX_GEN_KINDS", "all,shader"}, {"NWIIU_NX_SHADER_BULK", "1"},
             {"NWIIU_VTX_RANGE", "1"}, {"NWIIU_VTX_CACHE", "1"}, {"NWIIU_VTX_CACHE_FAST", "1"},
             {"NWIIU_PREP_DRAW", "1"}, {"NWIIU_RASTER_STATE", "1"}, {"NWIIU_GPU_BATCH", "2"}, {"NWIIU_BATCH_FLUSH", "8"},
             {"NWIIU_SHADER_PREWARM", "0"}, {"NWIIU_GMEM_FAST", "1"}, {"NWIIU_PAD_THREAD", "0"}})
        ::setenv(k, v, 1);
    const char* tmp = std::getenv("TMPDIR");
    const std::string dir = tmp ? tmp : "/tmp";
    const Run off = run_mode(argv[0], dir, nullptr);
    const Run fast = run_mode(argv[0], dir, "1");
    const Run verify = run_mode(argv[0], dir, "verify");
    test::require(off.draws > 0, "the fake device received draws");
    test::require(fast.draws == off.draws && fast.digest == off.digest, "DRAW_PACKET=1: same draws as off");
    test::require(verify.draws == off.draws && verify.digest == off.digest, "DRAW_PACKET=verify: same draws as off");
    check_pkt(fast, false);
    check_pkt(verify, true);
    // nxrecalloc NWIIU_NX_GX2_REC_ARENA: the payload arenas change no draw (command order and content identical)
    const Run off_arena = run_mode(argv[0], dir, nullptr, "check");
    const Run fast_arena = run_mode(argv[0], dir, "1", "1");
    test::require(off.arena_allocs == 0 && fast.arena_allocs == 0, "arena off: no arena allocation");
    test::require(off_arena.arena_allocs > 0 && fast_arena.arena_allocs > 0, "arena on: payloads from the arena");
    test::require(off_arena.draws == off.draws && off_arena.digest == off.digest, "REC_ARENA=check: same draws");
    test::require(fast_arena.draws == off.draws && fast_arena.digest == off.digest,
                  "REC_ARENA=1 + DRAW_PACKET=1: same draws");
    std::printf("renderer_fake_gpu_test: ok\n");
    return 0;
}
