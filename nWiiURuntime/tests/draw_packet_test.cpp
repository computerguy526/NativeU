// nxdrawpkt NWIIU_NX_DRAW_PACKET=1|verify (runtime/draw_packet.h), synthetic data:
//  - the packet table (claim, sweep at the cap) and CountedMap (the epochs of slot 2);
//  - sites: the guest publishes {recording, command index} per replayed command, 0 outside a replay, restored
//    after a nested call, a new recording gets a new id;
//  - slot 1 (shader): ShaderMemo handles against the uncached hash and a plain memo in a random model (notified
//    program writes, un-notified descriptor / fetch rewrites, invalidates, unknown generations, refused spans),
//    every draw compared with what the same memo returns without packets,
//    and one negative control per check of handle_hit (each must produce a stale result the model catches);
//  - slot 2 (textures): drawpkt::tex_slot against a renderer-shaped model of gpu_sampled_texture in lockstep
//    (fast and verify), and one negative control per rule (descriptor bytes, epoch, shared image, torn copy,
//    dim, refresh on hit);
//  - slot 3 (geometry): drawpkt::geom_slot against a model of prep_lookup (content key, blacklist, admission table,
//    records with span signatures, renderer reads the bytes captured at the command's generation epoch) in
//    lockstep, fast and verify; one negative control per rule (image, index generation, span generations, table
//    epoch, record serial, generation known for the command, torn inputs);
//  - slot 4 (pipeline): drawpkt::pipe_slot against an only-growing pipeline map, its key control, and the contract
//    control (a map that replaces a value breaks it).
#undef NDEBUG
#include "runtime/cafe_runtime.h"
#include "runtime/draw_packet.h"
#include "runtime/execution_image.h"
#include "runtime/gx2_draw_prep.h"
#include "runtime/gx2_runtime.h"
#include "runtime/write_gen.h"
#include "test_support.h"

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <deque>
#include <map>
#include <memory>
#include <random>
#include <set>
#include <unordered_map>
#include <span>
#include <string>
#include <vector>

namespace {
using namespace nwii::runtime;
using namespace nwii::runtime::drawprep;

// ---- table ------------------------------------------------------------------------------------------------------
struct P {
    int v{};
};

void table() {
    drawpkt::Table<P> t;
    bool fresh = false;
    test::require(t.find_or_claim(5, 1, fresh) == nullptr, "unconfigured = off");
    t.configure(16);
    test::require(t.capacity() == 16 && t.find_or_claim(0, 1, fresh) == nullptr, "key 0 is no site");
    for (uint64_t k = 1; k <= 16; ++k) {
        auto* e = t.find_or_claim(k << 24, 1, fresh);
        test::require(e != nullptr && fresh && e->p.v == 0, "claim");
        e->p.v = static_cast<int>(k);
    }
    auto* again = t.find_or_claim(3u << 24, 1, fresh);
    test::require(again != nullptr && !fresh && again->p.v == 3, "found again, payload kept");
    // full; a new key at swap 5 sweeps everything older than 2 swaps
    auto* e = t.find_or_claim(99, 5, fresh);
    test::require(e != nullptr && fresh && t.size() == 1 && t.sweeps() == 1, "sweep frees old entries");
    for (uint64_t k = 1; k < 16; ++k) t.find_or_claim(k << 24, 10, fresh);
    t.find_or_claim(99, 10, fresh);
    test::require(t.size() == 16, "full of recent entries");
    e = t.find_or_claim(1234, 10, fresh);
    test::require(e != nullptr && fresh && t.size() == 1 && t.sweeps() == 2, "nothing old: cleared");
    t.clear();
    test::require(t.size() == 0 && t.find_or_claim(1234, 11, fresh) != nullptr && fresh, "clear");

    drawpkt::Site a{7, 3, true}, b{7, 4, false}, c{8, 3, false}, none{0, 3, false};
    test::require(a.key() != b.key() && a.key() != c.key() && none.key() == 0 && a.key() != 0, "site keys");
    test::require(drawpkt::parse_mode("1") == drawpkt::Mode::fast &&
                      drawpkt::parse_mode("verify") == drawpkt::Mode::verify &&
                      drawpkt::parse_mode("profile") == drawpkt::Mode::off &&
                      drawpkt::parse_mode(nullptr) == drawpkt::Mode::off && drawpkt::parse_mode("0") == drawpkt::Mode::off,
                  "modes");
    drawpkt::Stats now, last;
    now.draws = 600, now.site = 300, now.shader.lookups = 300, now.shader.hit = 150, now.tex.bad = 2;
    const std::string line = drawpkt::report(now, last, 300, 300, 5, 4096, 0);
    test::require(line.find("pkt: swap=300 draws/f=2.0 site/f=1.0") == 0 && line.find("hit%=50.0") != std::string::npos &&
                      line.find("bad=2") != std::string::npos,
                  "report line");
}

void counted_map() {
    drawpkt::CountedMap<std::map<int, int>> m;
    m.emplace(1, 1);
    m.emplace(1, 2);
    m.try_emplace(2, 2);
    m.try_emplace(2, 3);
    m[3] = 3;
    m[3] = 4;
    m.insert({4, 4});
    m.insert({4, 5});
    test::require(m.inserts() == 4 && m.erases() == 0 && m.size() == 4 && m.at(1) == 1 && m.at(3) == 4, "inserts");
    m.erase(1);
    m.erase(m.find(2));
    test::require(m.erases() == 2 && m.inserts() == 4, "erases");
    const std::map<int, int>& base = m;  // still a std::map for code that takes one
    test::require(base.size() == 2, "is-a std::map");
    m.clear();
    test::require(m.erases() == 3 && m.inserts() == 5 && m.empty(), "clear counts both");
}

// ---- sites --------------------------------------------------------------------------------------------------------
enum : uint32_t { Begin, End, Call, PixelTexture, DrawEx, UniformReg };
constexpr std::array<const char*, 6> kNames{"GX2BeginDisplayListEx", "GX2EndDisplayList", "GX2CallDisplayList",
                                            "GX2SetPixelTexture", "GX2DrawEx", "GX2SetVertexUniformReg"};
constexpr uint32_t kReturn = 0x02000000, kData = 0x10000000, kList = 0x30000000;

struct Fixture {
    ExecutionImage image;
    std::unique_ptr<CafeRuntime> runtime;
    std::unique_ptr<Executor> executor;
    std::vector<drawpkt::Site> sites;
    Fixture() {
        const std::array<uint8_t, 4> branch{0x48, 0, 0, 0};
        image.memory.map(kReturn, 4, {true, false, true}, branch);
        image.memory.map(kData, 0x2000, {true, true, false});
        image.memory.map(kList, 0x8000, {true, true, false});
        for (uint32_t i = 0; i < kNames.size(); ++i)
            image.imports.emplace(0xC0000000 + i * 4, ImportTarget{"gx2", kNames[i]});
        runtime = std::make_unique<CafeRuntime>(image);
        executor = std::make_unique<Executor>(image);
        runtime->register_imports(*executor);
        runtime->gx2().attach_event_callback(this, [](void* context, Gx2Event event, const Gx2State&) {
            if (event == Gx2Event::draw) static_cast<Fixture*>(context)->sites.push_back(drawpkt::t_site);
        });
    }
    void issue(uint32_t id, std::initializer_list<uint32_t> args) {
        CPUContext cpu;
        cpu.pc = 0xC0000000 + id * 4;
        cpu.lr = kReturn;
        uint32_t i = 3;
        for (auto a : args) cpu.gpr[i++] = a;
        executor->run(cpu, 1);
        test::require(cpu.pc == kReturn, "fixture command returns");
    }
    void record(uint32_t list, std::initializer_list<uint32_t> body, uint32_t nested = kList) {
        issue(Begin, {list, 0x1000, 0});
        for (const uint32_t id : body) {
            if (id == UniformReg) issue(UniformReg, {0, 4, kData + 0x400});
            else if (id == DrawEx) issue(DrawEx, {4, 3, 0, 1});
            else if (id == Call) issue(Call, {nested, 0x1000});
            else issue(id, {kData, 0});
        }
        issue(End, {list});
    }
    void call(uint32_t list) { issue(Call, {list, 0x1000}); }
};

void sites() {
    Fixture f;
    f.record(kList, {UniformReg, DrawEx, UniformReg, DrawEx});
    f.call(kList);
    f.call(kList);
    test::require(f.sites.size() == 4, "4 draws");
    test::require(f.sites[0].rec_id != 0 && f.sites[0].index == 1 && f.sites[1].index == 3 &&
                      f.sites[0].rec_id == f.sites[1].rec_id,
                  "site = recording + command index");
    test::require(f.sites[2].key() == f.sites[0].key() && f.sites[3].key() == f.sites[1].key(), "same site per call");
    test::require(f.sites[3].stable, "second replay of an unchanged list took the memo skip");
    test::require(drawpkt::t_site.key() == 0, "no site outside a replay");
    f.issue(DrawEx, {4, 3, 0, 1});
    test::require(f.sites.back().key() == 0, "an immediate draw has no site");
    // re-recorded: a new identity
    const uint64_t old = f.sites[0].rec_id;
    f.record(kList, {UniformReg, DrawEx, UniformReg, DrawEx});
    f.call(kList);
    test::require(f.sites.back().rec_id != old && f.sites.back().rec_id != 0, "a new recording, a new id");
    // nested: the parent's site comes back after the child's draws
    const uint64_t child = f.sites.back().rec_id;
    f.sites.clear();
    f.record(kList + 0x2000, {DrawEx, Call, DrawEx});
    f.call(kList + 0x2000);
    test::require(f.sites.size() == 4, "parent 2 + child 2 draws");
    const uint64_t parent = f.sites[0].rec_id;
    test::require(parent != child && f.sites[0].index == 0 && f.sites[1].rec_id == child &&
                      f.sites[2].rec_id == child && f.sites[3].rec_id == parent && f.sites[3].index == 2,
                  "nested call restores the parent's site");
    test::require(drawpkt::t_site.key() == 0, "restored to none at the end");
}

void sites_off() {
    ::unsetenv("NWIIU_NX_DRAW_PACKET");
    Fixture f;
    f.record(kList, {DrawEx});
    f.call(kList);
    test::require(f.sites.size() == 1 && f.sites[0].key() == 0, "off: no site published");
    ::setenv("NWIIU_NX_DRAW_PACKET", "1", 1);
}

// ---- slot 1: ShaderMemo handles --------------------------------------------------------------------------------
struct Mem {
    std::vector<uint8_t> ram = std::vector<uint8_t>(1u << 20);
    uint32_t refuse_lo{}, refuse_hi{};  // a captured piece / a page not fast-readable
    void read_bytes(uint32_t a, std::span<uint8_t> out, uint32_t) const {
        std::copy_n(ram.begin() + a, out.size(), out.begin());
    }
    const uint8_t* live_span(uint32_t a, uint64_t n) const {
        if (n == 0 || a + n > ram.size() || (a < refuse_hi && a + n > refuse_lo)) return nullptr;
        return ram.data() + a;
    }
    uint32_t read32(uint32_t a, uint32_t) const {
        return (uint32_t{ram[a]} << 24) | (uint32_t{ram[a + 1]} << 16) | (uint32_t{ram[a + 2]} << 8) | ram[a + 3];
    }
    void write32(uint32_t a, uint32_t v) {
        ram[a] = uint8_t(v >> 24), ram[a + 1] = uint8_t(v >> 16), ram[a + 2] = uint8_t(v >> 8), ram[a + 3] = uint8_t(v);
    }
    const uint8_t* shader_bytes(uint32_t, uint64_t) const { return nullptr; }
};

struct Program {
    uint32_t desc, data, bytes;
    const ShaderLayout* layout;
};

struct Model {
    Mem mem;
    wgen::Map map;
    wgen::KindCounters counters, counters2;
    ShaderMemo memo, plain;  // plain = the same memo without packets (reference)
    std::mt19937 rng;
    std::vector<Program> programs;
    std::vector<ShaderTriple> sites;
    struct Packet {
        bool valid{};
        ShaderTriple t{};
        ShaderMemo::Handle h;
        uint64_t combined{};
    };
    std::vector<Packet> packets;
    uint64_t hits{}, misses{}, stale{}, refills{}, steps{}, exact{};
    explicit Model(uint32_t seed, uint32_t faults) : rng(seed) {
        memo.set_gen(&map, true, false, &counters);
        memo.set_bulk(true);
        plain.set_gen(&map, true, false, &counters2);
        plain.set_bulk(true);
        memo.set_handle_faults_for_test(faults);
        // 2 vs, 2 ps, 2 fs programs; data areas apart from descriptors
        const ShaderLayout* layouts[3] = {&vs_layout, &ps_layout, &fs_layout};
        for (uint32_t k = 0; k < 3; ++k)
            for (uint32_t i = 0; i < 2; ++i) {
                const uint32_t desc = 0x1000 + (k * 2 + i) * 0x200;
                const uint32_t data = 0x40000 + (k * 2 + i) * 0x8000;
                const uint32_t bytes = k == 2 ? 0x40 : 0x400 + 0x100 * i;
                programs.push_back({desc, data, bytes, layouts[k]});
                fill(programs.back());
            }
        sites = {{programs[0].desc, programs[2].desc, programs[4].desc},
                 {programs[0].desc, programs[3].desc, programs[4].desc},
                 {programs[1].desc, programs[2].desc, programs[5].desc}};
        packets.resize(sites.size());
    }
    void fill(const Program& p) {
        for (uint32_t i = 0; i < p.layout->regs_bytes; i += 4) mem.write32(p.desc + i, rng());
        mem.write32(p.desc + p.layout->size_offset, p.bytes);
        mem.write32(p.desc + p.layout->data_offset, p.data);
        for (uint32_t i = 0; i < p.bytes; i += 4) mem.write32(p.data + i, rng());
    }
    uint32_t pick(uint32_t n) { return static_cast<uint32_t>(rng() % n); }
    void act(bool allow_erase) {
        Program& p = programs[pick(static_cast<uint32_t>(programs.size()))];
        const bool fetch = p.layout == &fs_layout;
        switch (pick(16)) {  // 7 of 16 steps change nothing
        case 0:  // notified program write (vs / ps: DCFlush; fetch: bumped too, the byte memo needs none)
            mem.write32(p.data + 4 * pick(p.bytes / 4), rng());
            map.bump(p.data, p.bytes, wgen::kSrcDcFlush);
            break;
        case 1:  // un-notified descriptor register word
            if (p.layout->regs_bytes != 0) mem.write32(p.desc + 4 * pick(p.layout->regs_bytes / 4), rng());
            break;
        case 2:  // un-notified fetch program rewrite (GX2InitFetchShaderEx-style host writes)
            if (fetch) mem.write32(p.data + 4 * pick(p.bytes / 4), rng());
            break;
        case 3:
            if (!allow_erase) break;
            if (pick(2) == 0) {
                memo.invalidate_range(p.data, p.data + p.bytes);
                plain.invalidate_range(p.data, p.data + p.bytes);
            } else {
                memo.invalidate_all();
                plain.invalidate_all();
            }
            break;
        case 4: {  // a write captured after this command: generation not known for it
            map.bump(p.data, p.bytes, wgen::kSrcDcFlush);
            memo.set_gen_epoch(map.now() - 1);
            plain.set_gen_epoch(map.now() - 1);
            break;
        }
        case 5:
            memo.set_gen_epoch(map.now());
            plain.set_gen_epoch(map.now());
            break;
        case 6:  // a span refused over a program (captured piece / page not fast-readable), or not
            if (pick(2) == 0) mem.refuse_lo = p.data, mem.refuse_hi = p.data + 8;
            else mem.refuse_lo = mem.refuse_hi = 0;
            break;
        case 7: {  // descriptor re-pointed at a fresh program, no notification
            const uint32_t data = 0xA0000 + pick(8) * 0x2000;
            for (uint32_t i = 0; i < p.bytes; i += 4) mem.write32(data + i, rng());
            mem.write32(p.desc + p.layout->data_offset, data);
            p.data = data;
            break;
        }
        default:
            break;
        }
    }
    // One draw of site i through the packet; returns false on a stale result.
    bool draw(size_t i, uint64_t swap) {
        const ShaderTriple t = sites[i];
        Packet& pk = packets[i];
        uint64_t got;
        if (pk.valid && memo.handle_hit(mem, pk.h)) {
            got = pk.combined;
            ++hits;
        } else {
            ++misses;
            got = memo.resolve(mem, t, swap);
            uint64_t combined = 0;
            pk.valid = memo.make_handle(t, pk.h, combined);
            if (pk.valid) {
                test::require(combined == got, "a handle made right after resolve() names its hash");
                pk.combined = combined;
                ++refills;
            }
        }
        // The claim: a packet returns what today's memo returns. (The memo itself trusts the once-per-swap
        // fingerprint where a generation is unknown or a span is refused: that is today's contract, not the
        // packet's, so the reference is the plain memo and not the uncached hash.)
        const uint64_t ref = plain.resolve(mem, t, swap);
        exact += ref == shader_combined_hash(mem, t);
        return got == ref;
    }
    void run(uint32_t n, bool allow_erase) {
        for (uint32_t s = 0; s < n; ++s) {
            act(allow_erase);
            for (size_t i = 0; i < sites.size(); ++i)
                for (int r = 0; r < 2; ++r) stale += !draw(i, s / 8 + 1);
            ++steps;
        }
    }
};

void shader_handles() {
    uint64_t hits = 0, misses = 0, refills = 0;
    for (uint32_t seed = 1; seed <= 30; ++seed) {
        Model m(seed, 0);
        m.run(400, true);
        test::require(m.stale == 0, "packets never serve a stale shader hash");
        hits += m.hits, misses += m.misses, refills += m.refills;
    }
    std::printf("shader handles: hits=%llu misses=%llu refills=%llu\n", static_cast<unsigned long long>(hits),
                static_cast<unsigned long long>(misses), static_cast<unsigned long long>(refills));
    test::require(hits > 10000 && refills > 1000, "the model exercises both paths");

    // direct cases
    Model m(77, 0);
    const ShaderTriple t = m.sites[0];
    const uint64_t first = m.memo.resolve(m.mem, t, 1);
    ShaderMemo::Handle h;
    uint64_t combined = 0;
    test::require(m.memo.make_handle(t, h, combined) && combined == first, "handle after resolve");
    test::require(m.memo.handle_hit(m.mem, h), "unchanged = hit");
    m.mem.write32(t.vs + 0x10, 0xDEADBEEF);
    test::require(!m.memo.handle_hit(m.mem, h), "un-notified descriptor rewrite = miss");
    m.memo.resolve(m.mem, t, 1);  // inside the swap the memo trusts its fingerprint (today's rule): no relabel
    test::require(!m.memo.handle_hit(m.mem, h), "still a miss: the stored descriptor copy differs");
    m.memo.resolve(m.mem, t, 2);  // next swap: rehash + relabel
    test::require(!m.memo.handle_hit(m.mem, h), "the rehash relabels: old handle stale (epoch)");
    test::require(m.memo.make_handle(t, h, combined) && m.memo.handle_hit(m.mem, h), "new handle");
    m.mem.write32(m.programs[4].data, 0x12345678);
    test::require(!m.memo.handle_hit(m.mem, h), "fetch program bytes compared");
    m.memo.resolve(m.mem, t, 3);
    test::require(m.memo.make_handle(t, h, combined) && m.memo.handle_hit(m.mem, h), "refilled");
    m.map.bump(m.programs[2].data, 4, wgen::kSrcDcFlush);
    test::require(!m.memo.handle_hit(m.mem, h), "notified program write = miss");
    m.memo.resolve(m.mem, t, 4);
    test::require(m.memo.make_handle(t, h, combined), "labelled again");
    m.memo.set_gen_epoch(m.map.now());
    m.map.bump(0x80000, 4, wgen::kSrcDcFlush);  // unrelated write: the clock moves past this command
    test::require(m.memo.handle_hit(m.mem, h), "unrelated write: still a hit");
    ShaderMemo verify;
    verify.set_gen(&m.map, true, true, &m.counters);
    verify.set_bulk(true);
    verify.resolve(m.mem, t, 1);
    test::require(!verify.make_handle(t, h, combined), "no handles under NX_GEN_VERIFY");
    ShaderMemo nobulk;
    nobulk.set_gen(&m.map, true, false, &m.counters);
    nobulk.resolve(m.mem, t, 1);
    test::require(!nobulk.make_handle(t, h, combined), "no handles without NX_SHADER_BULK");
}

// Each check of handle_hit, skipped, must let a stale hash through in the model (the model can see it).
void shader_negative_controls() {
    const struct {
        uint32_t fault;
        const char* name;
        bool erase;
    } controls[] = {{ShaderMemo::kFaultEpoch, "epoch", false},
                    {ShaderMemo::kFaultGen, "generation", true},
                    {ShaderMemo::kFaultDesc, "descriptor bytes", true},
                    {ShaderMemo::kFaultFetch, "fetch bytes", true}};
    for (const auto& c : controls) {
        uint64_t stale = 0;
        for (uint32_t seed = 1; seed <= 12 && stale == 0; ++seed) {
            Model m(seed, c.fault);
            // the epoch control may not erase entries: a handle would point at freed memory
            m.run(400, c.erase);
            stale += m.stale;
        }
        std::printf("negative control %s: stale=%llu\n", c.name, static_cast<unsigned long long>(stale));
        test::require(stale > 0, "a skipped check is caught by the model");
    }
}
// ---- slot 2: texture slot model ----------------------------------------------------------------------------------
// A renderer-shaped model of gpu_sampled_texture's dependencies: colour targets / surface-cache entries (with a
// validity flag that flips without an insert) / depth targets by image, layered textures for dim != 1, an RT_MIP
// sampler, and the decoded-texture map with content refresh. Two rigs run the same events in lockstep: A through
// drawpkt::tex_slot, B through today's path. Every result (handle, uploaded version, source) must match.
struct MTex {
    int handle{};
    uint32_t version{};
    bool operator==(const MTex&) const = default;
};
enum class MSrc : uint8_t { none, stat, rt, depth, layered };
struct MValue {
    uint32_t image{}, format{};
};
using MKey = std::pair<uint32_t, uint32_t>;
using MEntry = drawpkt::TexEntry<MTex, MKey, MValue, MSrc>;
using MProbe = drawpkt::TexProbe<MTex, MKey, MValue, MSrc>;

struct Rig {
    std::vector<uint8_t> ram = std::vector<uint8_t>(1u << 16);
    drawpkt::CountedMap<std::map<uint32_t, int>> targets, depth;
    drawpkt::CountedMap<std::map<uint32_t, bool>> surf;  // value = gpu_valid
    drawpkt::CountedMap<std::map<MKey, MTex>> textures;
    std::map<uint32_t, uint32_t> content;  // image -> guest content version
    std::map<uint32_t, int> layered;
    std::map<uint32_t, bool> array_flag;
    int next_handle{1};
    uint32_t depth_image{}, swap_no{1};
    bool rt_mip{true}, refuse{}, refresh_on_hit{true};
    uint32_t torn_image{};  // != 0: the next slow lookup sees the image word rewritten (guest write in between)
    uint32_t torn_desc{};
    MSrc last{};
    uint64_t mismatches{};
    uint32_t be32(uint32_t a) const {
        return uint32_t{ram[a]} << 24 | uint32_t{ram[a + 1]} << 16 | uint32_t{ram[a + 2]} << 8 | ram[a + 3];
    }
    void w32(uint32_t a, uint32_t v) {
        ram[a] = uint8_t(v >> 24), ram[a + 1] = uint8_t(v >> 16), ram[a + 2] = uint8_t(v >> 8), ram[a + 3] = uint8_t(v);
    }
    // R interface
    const uint8_t* desc_bytes(uint32_t d) const { return refuse ? nullptr : ram.data() + d; }
    const uint8_t* sampler_bytes(uint32_t a) const { return ram.data() + a; }
    bool need_sampler(uint32_t a) const { return rt_mip && a != 0; }
    uint64_t tex_epoch() const { return targets.inserts() + depth.inserts() + surf.inserts() + textures.erases(); }
    uint32_t depth_image_now() const { return depth_image; }
    uint32_t image_of(const MValue& v) const { return v.image; }
    bool image_shared(uint32_t image) const {
        return targets.count(image) != 0 || surf.count(image) != 0 || depth.count(image) != 0;
    }
    uint64_t swap() const { return swap_no; }
    MSrc last_src() const { return last; }
    static bool same(const MTex& a, const MTex& b) { return a == b; }
    void mismatch(uint32_t, uint32_t, bool) { ++mismatches; }
    void refresh(MTex& t, uint32_t image) {
        const uint32_t v = content[image];
        if (t.version != v) t.version = v;  // re-upload in place
    }
    MTex slow(uint32_t d, uint32_t sampler, MProbe& probe) {
        if (torn_image != 0 && d == torn_desc) {  // the guest rewrites the descriptor while the lookup runs
            w32(d + 4, torn_image);
            torn_image = 0;
        }
        const uint32_t dim = be32(d);
        MValue v{be32(d + 4), be32(d + 8)};
        // dim != 1 takes the layered path only while a per-image flag says so (like the depth-array sources'
        // "written" state, which changes without any insert); otherwise it falls through to the plain path
        if (dim != 1 && array_flag[v.image]) {
            last = MSrc::layered;
            auto [it, fresh] = layered.try_emplace(v.image, next_handle);
            next_handle += fresh;
            return {it->second, content[v.image]};
        }
        if (const auto t = targets.find(v.image); t != targets.end()) {
            last = MSrc::rt;
            return {1000 + t->second, 0};
        }
        if (const auto t = surf.find(v.image); t != surf.end() && t->second) {
            last = MSrc::rt;
            return {2000, 0};
        }
        if (const auto t = depth.find(v.image); t != depth.end()) {
            last = MSrc::depth;
            return {3000 + t->second, 0};
        }
        if (need_sampler(sampler) && (ram[sampler] & 1) != 0) {
            if (const auto t = targets.find(v.image + 0x1000); t != targets.end()) {
                last = MSrc::rt;
                return {4000 + t->second, 0};
            }
        }
        last = MSrc::stat;
        const MKey key{v.image, v.format};
        if (const auto t = textures.find(key); t != textures.end()) {
            probe = {true, &t->second, key, v, MSrc::stat};
            refresh(t->second, v.image);
            return t->second;
        }
        auto& created = textures.emplace(key, MTex{next_handle++, content[v.image]}).first->second;
        return created;
    }
    MTex hit(MEntry& e) {
        e.stamp = swap_no;
        if (refresh_on_hit) refresh(*e.tex, e.value.image);
        last = e.src;
        return *e.tex;
    }
};
// R adapter (Rig names its depth accessor apart from the field)
struct RigSide {
    Rig& r;
    const uint8_t* desc_bytes(uint32_t d) const { return r.desc_bytes(d); }
    const uint8_t* sampler_bytes(uint32_t a) const { return r.sampler_bytes(a); }
    bool need_sampler(uint32_t a) const { return r.need_sampler(a); }
    uint64_t tex_epoch() const { return r.tex_epoch(); }
    uint32_t depth_image() const { return r.depth_image_now(); }
    uint32_t image_of(const MValue& v) const { return v.image; }
    bool image_shared(uint32_t i) const { return r.image_shared(i); }
    uint64_t swap() const { return r.swap(); }
    MSrc last_src() const { return r.last_src(); }
    static bool same(const MTex& a, const MTex& b) { return a == b; }
    void mismatch(uint32_t d, uint32_t s, bool t) { r.mismatch(d, s, t); }
    MTex slow(uint32_t d, uint32_t s, MProbe& p) { return r.slow(d, s, p); }
    MTex hit(MEntry& e) { return r.hit(e); }
};

struct TexModel {
    Rig a, b;  // a = packets, b = today's path
    std::mt19937 rng;
    std::vector<std::vector<MEntry>> packets;
    drawpkt::SlotStats st;
    uint32_t faults;
    bool verify;
    uint64_t stale{};
    static constexpr uint32_t kDescs = 6, kDesc0 = 0x100, kSampler0 = 0x2000;
    // images 0-2 may become targets / surface-cache entries / depth targets, 3-7 stay plain textures
    static constexpr uint32_t kImages[] = {0x10000, 0x20000, 0x30000, 0x40000, 0x50000, 0x60000, 0x70000, 0x80000};
    TexModel(uint32_t seed, uint32_t f, bool v, bool refresh = true) : rng(seed), faults(f), verify(v) {
        a.refresh_on_hit = refresh;
        for (uint32_t i = 0; i < kDescs; ++i) {
            const uint32_t d = kDesc0 + i * 0x100;
            both([&](Rig& r) {
                r.w32(d, 1);
                r.w32(d + 4, kImages[i + 2]);
                r.w32(d + 8, 0x1A);
                for (uint32_t o = 12; o < drawpkt::kTexDescBytes; o += 4) r.w32(d + o, i * 977 + o);
            });
        }
        packets.resize(4);
    }
    template <class F>
    void both(F&& f) {
        f(a);
        f(b);
    }
    uint32_t pick(uint32_t n) { return static_cast<uint32_t>(rng() % n); }
    void act() {  // every random draw happens here, outside both(): the rigs see the same event
        both([](Rig& r) { r.refuse = false; });
        const uint32_t d = kDesc0 + pick(kDescs) * 0x100;
        const uint32_t image = kImages[pick(8)];
        const uint32_t shared = kImages[pick(3)];
        const uint32_t x = static_cast<uint32_t>(rng());
        switch (pick(24)) {
        case 0: both([&](Rig& r) { r.w32(d + 4, image); }); break;               // descriptor re-pointed (no notify)
        case 1: both([&](Rig& r) { r.w32(d + 0x40, x); }); break;                // other descriptor word
        case 2: both([&](Rig& r) { r.w32(d, x % 3 == 0 ? 2 : 1); }); break;       // dim
        case 3: both([&](Rig& r) { ++r.content[image]; }); break;                 // notified content write
        case 4: both([&](Rig& r) { r.targets.try_emplace(shared, int(x % 7)); }); break;  // a render target appears
        case 5: both([&](Rig& r) { r.targets.erase(shared); }); break;
        case 6: both([&](Rig& r) { r.surf.try_emplace(shared, false); }); break;  // surface-cache entry, not valid
        case 7: both([&](Rig& r) { if (auto it = r.surf.find(shared); it != r.surf.end()) it->second = !it->second; }); break;
        case 8: both([&](Rig& r) { r.depth.try_emplace(shared, int(x % 5)); }); break;
        case 9: both([&](Rig& r) { r.depth.erase(shared); }); break;
        case 10: both([&](Rig& r) {  // texture evicted (budget sweep)
            for (auto it = r.textures.begin(); it != r.textures.end(); ++it)
                if (it->first.first == image) { r.textures.erase(it); break; }
        }); break;
        case 11: both([&](Rig& r) { r.ram[kSampler0 + (x % 4) * 16] ^= 1; }); break;  // sampler LOD bit
        case 12: both([&](Rig& r) { r.targets.try_emplace(shared + 0x1000, 1); }); break;  // a mip level target
        case 13: both([&](Rig& r) { r.depth_image = x % 2 ? shared : 0; }); break;
        case 14: both([&](Rig& r) { r.refuse = true; }); break;  // for this step only
        case 16: both([&](Rig& r) { ++r.swap_no; }); break;
        case 17: both([&](Rig& r) { r.surf.erase(shared); }); break;
        case 18: both([&](Rig& r) { r.array_flag[image] = !r.array_flag[image]; }); break;
        default: break;
        }
    }
    void draw() {
        for (uint32_t site = 0; site < packets.size(); ++site)
            for (uint32_t slot = 0; slot < 3; ++slot) {
                const uint32_t d = kDesc0 + ((site + slot) % kDescs) * 0x100;
                const uint32_t sampler = slot == 2 ? 0 : kSampler0 + ((site + slot) % 4) * 16;
                RigSide side{a};
                const MTex got =
                    drawpkt::tex_slot<RigSide, MEntry, MProbe>(side, packets[site], 32 + slot, d, sampler, st, verify, faults);
                MProbe ignore;
                const MTex ref = b.slow(d, sampler, ignore);
                stale += !(got == ref) || a.last != b.last;
            }
    }
    void run(uint32_t steps) {
        for (uint32_t i = 0; i < steps; ++i) {
            act();
            draw();
            draw();
        }
    }
};

void tex_slots() {
    drawpkt::SlotStats total;
    for (uint32_t seed = 1; seed <= 30; ++seed)
        for (const bool verify : {false, true}) {
            TexModel m(seed, 0, verify);
            m.run(400);
            test::require(m.stale == 0, "texture packets match today's path");
            test::require(m.st.bad == 0 && m.a.mismatches == 0, "verify finds nothing");
            total.lookups += m.st.lookups, total.hit += m.st.hit, total.miss_key += m.st.miss_key;
            total.miss_epoch += m.st.miss_epoch, total.uncache += m.st.uncache, total.checked += m.st.checked;
        }
    std::printf("tex slots: lookups=%llu hit=%llu miss_key=%llu miss_epoch=%llu uncache=%llu checked=%llu\n",
                static_cast<unsigned long long>(total.lookups), static_cast<unsigned long long>(total.hit),
                static_cast<unsigned long long>(total.miss_key), static_cast<unsigned long long>(total.miss_epoch),
                static_cast<unsigned long long>(total.uncache), static_cast<unsigned long long>(total.checked));
    test::require(total.hit > total.lookups / 3 && total.miss_epoch > 0 && total.miss_key > 0 && total.uncache > 0,
                  "the model exercises hits and every miss reason");
}

// A guest write between the "before" copy and the lookup's own read (live descriptor): not stored. The write
// timing is per rig, so this one is a fixed schedule instead of the lockstep model.
void tex_torn() {
    for (const uint32_t faults : {0u, uint32_t{drawpkt::kTexFaultTorn}}) {
        Rig r;
        RigSide side{r};
        std::vector<MEntry> packet;
        drawpkt::SlotStats st;
        const uint32_t d = 0x100;
        r.w32(d, 1);
        r.w32(d + 4, 0x10000);
        r.w32(d + 8, 0x1A);
        MProbe ignore;
        r.slow(d, 0, ignore);  // both textures exist (the found path is the only stored one)
        r.w32(d + 4, 0x20000);
        r.slow(d, 0, ignore);
        r.w32(d + 4, 0x10000);
        drawpkt::tex_slot<RigSide, MEntry, MProbe>(side, packet, 32, d, 0, st, false, faults);  // stored for 0x10000
        r.torn_image = 0x20000, r.torn_desc = d;
        packet[0].valid = false;  // force the next draw through the slow path
        drawpkt::tex_slot<RigSide, MEntry, MProbe>(side, packet, 32, d, 0, st, false, faults);  // reads 0x20000
        r.w32(d + 4, 0x10000);  // the guest writes the old bytes back
        const MTex got = drawpkt::tex_slot<RigSide, MEntry, MProbe>(side, packet, 32, d, 0, st, false, faults);
        const MTex want = r.slow(d, 0, ignore);
        std::printf("tex torn faults=%u: %s\n", faults, got == want ? "ok" : "stale");
        test::require((got == want) == (faults == 0), "torn copy: not stored (control: stale)");
    }
}

void tex_negative_controls() {
    const struct {
        uint32_t fault;
        bool refresh;
        const char* name;
    } controls[] = {{drawpkt::kTexFaultDesc, true, "descriptor bytes"},
                    {drawpkt::kTexFaultEpoch, true, "epoch"},
                    {drawpkt::kTexFaultShared, true, "image shared"},
                    {drawpkt::kTexFaultDim, true, "dim"},
                    {0, false, "no refresh on hit"}};
    for (const auto& c : controls) {
        uint64_t stale = 0, bad = 0;
        for (uint32_t seed = 1; seed <= 20 && stale == 0; ++seed) {
            TexModel m(seed, c.fault, false, c.refresh);
            m.run(400);
            stale += m.stale;
        }
        // the same fault in verify mode: counted as bad, never served (verify returns the fresh result)
        for (uint32_t seed = 1; seed <= 20 && bad == 0 && c.refresh; ++seed) {
            TexModel m(seed, c.fault, true);
            m.run(400);
            test::require(m.stale == 0, "verify serves the fresh result");
            bad += m.st.bad;
        }
        std::printf("tex negative control %s: stale=%llu verify_bad=%llu\n", c.name,
                    static_cast<unsigned long long>(stale), static_cast<unsigned long long>(bad));
        test::require(stale > 0, "a dropped rule is caught by the model");
        test::require(!c.refresh || bad > 0, "verify counts it");
    }
}
// ---- slot 3, geometry -----------------------------------------------------------------------------------------------
// A model of prep_lookup: key = hash(image words + index bytes), blacklist after 3 stales, admission on the second
// sighting, records built after the draw with one vertex span and its signature, table erasures (eviction) that keep
// the entry object alive (a stale pointer is then a wrong result the model sees, not a crash). The render thread
// reads `view` (the bytes captured at the command, generation epoch `epoch`); a late write after the capture moves
// the live generation without changing the view.
struct GRec {
    bool built{};
    uint64_t serial{};
    uint32_t addr{}, size{};
    uint64_t sig{};
};
struct GTEntry {
    uint64_t key{};
    uint64_t last_used{};
    bool dead{};
    GRec payload;
};
struct GLook {
    GTEntry* entry{};
    GRec* rec{};
    bool build{};
};
struct GSite {
    uint32_t index_addr{}, count{}, vb_addr{}, vb_size{}, desc{}, mode{};
};
struct GRig {
    static constexpr uint32_t kRam = 1u << 14, kPage = 256;
    std::vector<uint8_t> ram = std::vector<uint8_t>(kRam), view = std::vector<uint8_t>(kRam);
    std::vector<uint32_t> page_gen = std::vector<uint32_t>(kRam / kPage, 1);
    uint32_t clock{1}, epoch{1};
    std::deque<GTEntry> pool;
    std::unordered_map<uint64_t, GTEntry*> table;
    std::set<uint64_t> seen, blacklist;
    std::map<uint64_t, int> stale_counts;
    uint64_t erases{}, bl_epoch{}, serial{}, swap{1}, hits{};
    uint64_t torn_at{};  // != 0: the next slow lookup sees this descriptor word rewritten first (un-notified)
    void write(uint32_t a, uint32_t n, uint32_t seed, bool notified = true) {
        for (uint32_t i = 0; i < n; ++i) ram[a + i] = static_cast<uint8_t>(seed * 131 + i * 7);
        if (!notified) return;
        ++clock;
        for (uint32_t p = a / kPage; p <= (a + n - 1) / kPage; ++p) page_gen[p] = clock;
    }
    void capture() {
        view = ram;
        epoch = clock;
    }
    uint32_t range_gen(uint32_t a, uint32_t n) const {
        uint32_t g = 0;
        for (uint32_t p = a / kPage; p <= (a + n - 1) / kPage; ++p) g = std::max(g, page_gen[p]);
        return g;
    }
    uint32_t r32(uint32_t a) const { return uint32_t{view[a]} << 24 | uint32_t{view[a + 1]} << 16 | uint32_t{view[a + 2]} << 8 | view[a + 3]; }
    uint64_t hash(uint32_t a, uint32_t n) const {
        uint64_t h = 1469598103934665603ull;
        for (uint32_t i = 0; i < n; ++i) h = (h ^ view[a + i]) * 1099511628211ull;
        return h;
    }
    bool image(const GSite& s, std::vector<uint64_t>& out, drawpkt::GeomSpan& index) const {
        out.push_back(s.mode);
        out.push_back(s.count);
        out.push_back(uint64_t{s.vb_addr} << 32 | s.vb_size);
        out.push_back(s.desc);
        out.push_back(r32(s.desc + 4));
        out.push_back(r32(s.desc + 8));
        index = {s.index_addr, s.count * 2, 0};
        return true;
    }
    uint64_t key(const GSite& s) const {
        std::vector<uint64_t> w;
        drawpkt::GeomSpan idx;
        image(s, w, idx);
        uint64_t h = hash(idx.addr, idx.size);
        for (const uint64_t v : w) h = (h ^ v) * 0x100000001B3ull + (h >> 29);
        return h;
    }
    GLook slow(const GSite& s) {
        if (torn_at != 0) {
            write(static_cast<uint32_t>(torn_at), 4, 77, false);
            view = ram;  // the live descriptor read by the lookup itself
            torn_at = 0;
        }
        GLook out;
        const uint64_t k = key(s);
        if (blacklist.count(k) != 0) return out;
        GTEntry* e = nullptr;
        if (const auto it = table.find(k); it != table.end()) {
            e = it->second;
            e->last_used = swap;
            ++hits;
        } else if (!seen.insert(k).second) {
            pool.push_back({k, swap, false, {}});
            e = &pool.back();
            table[k] = e;
        } else {
            return out;
        }
        out.entry = e;
        if (e->payload.built) {
            if (hash(e->payload.addr, e->payload.size) == e->payload.sig) {
                out.rec = &e->payload;
            } else {
                if (++stale_counts[k] >= 3) {
                    blacklist.insert(k);
                    ++bl_epoch;
                }
                e->payload = {};
                out.build = true;
            }
        } else {
            out.build = true;
        }
        return out;
    }
    void after(const GSite& s, const GLook& l) {  // the build at the end of the draw
        if (l.build && l.entry != nullptr && !l.entry->payload.built)
            l.entry->payload = {true, ++serial, s.vb_addr, s.vb_size, hash(s.vb_addr, s.vb_size)};
    }
    void erase_key(uint64_t k) {
        if (const auto it = table.find(k); it != table.end()) {
            it->second->dead = true;  // object kept: a stale pointer stays readable
            table.erase(it);
            ++erases;
        }
    }
};
using GEntry = drawpkt::GeomEntry<GTEntry>;
struct GSide {
    GRig& r;
    const GSite& s;
    bool mode() const { return true; }
    bool image(std::vector<uint64_t>& out, drawpkt::GeomSpan& index) const { return r.image(s, out, index); }
    uint32_t range_gen(uint32_t a, uint32_t n) const { return r.range_gen(a, n); }
    uint32_t gen_epoch() const { return r.epoch; }
    uint64_t epoch() const { return r.erases + r.bl_epoch; }
    GLook slow(drawpkt::GeomProbe<GTEntry>& probe) {
        const GLook l = r.slow(s);
        if (l.rec != nullptr) {
            probe.ok = true;
            probe.entry = l.entry;
            probe.serial = l.rec->serial;
            probe.spans_ok = true;
            probe.spans.push_back({l.rec->addr, l.rec->size, 0});
        }
        return l;
    }
    static bool alive(const GEntry& e) { return e.entry->payload.built && e.entry->payload.serial == e.serial; }
    static GLook stored(const GEntry& e) { return {e.entry, &e.entry->payload, false}; }
    GLook hit(GEntry& e) {
        e.entry->last_used = r.swap;
        ++r.hits;
        return stored(e);
    }
    static bool same(const GLook& a, const GLook& b) { return a.entry == b.entry && a.rec == b.rec && a.build == b.build; }
    uint64_t mismatches{};
    void mismatch(const char*) { ++mismatches; }
};
// Results of the two rigs compared by value (the rigs own separate objects).
bool same_look(const GLook& a, const GLook& b) {
    const auto id = [](const GLook& l) {
        return std::tuple{l.entry ? l.entry->key : 0, l.entry ? l.entry->dead : false, l.rec != nullptr,
                          l.rec ? l.rec->serial : 0, l.rec ? l.rec->built : false, l.build};
    };
    return id(a) == id(b);
}
struct GeomModel {
    GRig a, b;  // a = packets, b = today's path
    std::mt19937 rng;
    std::vector<GSite> sites;
    std::vector<GEntry> packets;
    std::vector<uint64_t> scratch;
    drawpkt::SlotStats st;
    uint32_t faults;
    bool verify;
    uint64_t stale{}, bad_logged{};
    GeomModel(uint32_t seed, uint32_t f, bool v) : rng(seed), faults(f), verify(v) {
        // index buffers 0x0000-0x0FFF, vertex buffers 0x1000-0x2FFF, descriptors 0x3000-0x30FF
        for (uint32_t i = 0; i < 5; ++i)
            sites.push_back({i * 0x200, 32 + i * 8, 0x1000 + i * 0x300, 0x180, 0x3000 + (i % 3) * 0x20, 4});
        sites.push_back(sites[0]);  // two sites with the same content share a table entry
        both([&](GRig& r) {
            for (uint32_t a0 = 0; a0 < 0x3100; a0 += 0x80) r.write(a0, 0x80, a0);
            r.capture();
        });
        packets.resize(sites.size());
    }
    template <class F>
    void both(F&& f) {
        f(a);
        f(b);
    }
    uint32_t pick(uint32_t n) { return static_cast<uint32_t>(rng() % n); }
    void act() {
        const uint32_t i = pick(static_cast<uint32_t>(sites.size()));
        GSite& s = sites[i];
        const uint32_t x = static_cast<uint32_t>(rng());
        bool late = false;
        switch (pick(20)) {
        case 0: both([&](GRig& r) { r.write(s.index_addr + (x % 16) * 2, 2, x); }); break;   // index bytes
        case 1: both([&](GRig& r) { r.write(s.vb_addr + x % 0x100, 8, x); }); break;          // vertex bytes
        case 2: both([&](GRig& r) { r.write(s.desc + 4 + (x % 2) * 4, 4, x, false); }); break;  // descriptor (no notify)
        case 3: s.vb_addr = 0x1000 + (x % 6) * 0x300; break;                                  // attribute re-pointed
        case 4: s.count = 32 + (x % 4) * 8; break;
        case 5: both([&](GRig& r) {  // table eviction
            if (!r.table.empty()) {
                auto it = r.table.begin();
                std::advance(it, x % r.table.size());
                r.erase_key(it->first);
            }
        }); break;
        case 6: both([&](GRig& r) {  // a record dropped without an erase (PREP verify mismatch)
            if (!r.table.empty()) {
                auto it = r.table.begin();
                std::advance(it, x % r.table.size());
                it->second->payload = {};
            }
        }); break;
        case 7: late = true; break;  // a write after the capture (bytes seen by the render thread are older)
        case 8: both([](GRig& r) { ++r.swap; }); break;
        case 9: both([&](GRig& r) { r.write(s.vb_addr + x % 0x100, 8, x); r.write(s.vb_addr + x % 0x100, 8, x - 1); }); break;
        default: break;
        }
        both([](GRig& r) { r.capture(); });
        if (late) {
            const uint32_t which = pick(2);
            both([&](GRig& r) { r.write(which ? s.vb_addr + x % 0x100 : s.index_addr, 4, x ^ 0x55); });
        }
    }
    void draw() {
        for (size_t i = 0; i < sites.size(); ++i) {
            GSide side{a, sites[i]};
            const GLook got = drawpkt::geom_slot(side, packets[i], scratch, st, verify, faults);
            a.after(sites[i], got);
            const GLook ref = b.slow(sites[i]);
            b.after(sites[i], ref);
            stale += !same_look(got, ref);
            bad_logged += side.mismatches;
        }
    }
    void run(uint32_t steps) {
        for (uint32_t i = 0; i < steps; ++i) {
            act();
            draw();
            draw();
        }
    }
};

void geom_slots() {
    drawpkt::SlotStats total;
    for (uint32_t seed = 1; seed <= 30; ++seed)
        for (const bool verify : {false, true}) {
            GeomModel m(seed, 0, verify);
            m.run(400);
            test::require(m.stale == 0, "geometry packets match today's lookup");
            test::require(m.st.bad == 0 && m.bad_logged == 0, "verify finds nothing");
            test::require(m.a.hits == m.b.hits, "a packet hit counts as a table hit");
            total.lookups += m.st.lookups, total.hit += m.st.hit, total.miss_key += m.st.miss_key;
            total.miss_epoch += m.st.miss_epoch, total.miss_check += m.st.miss_check;
            total.uncache += m.st.uncache, total.checked += m.st.checked;
        }
    std::printf("geom slots: lookups=%llu hit=%llu miss_key=%llu miss_epoch=%llu miss_check=%llu uncache=%llu "
                "checked=%llu\n",
                static_cast<unsigned long long>(total.lookups), static_cast<unsigned long long>(total.hit),
                static_cast<unsigned long long>(total.miss_key), static_cast<unsigned long long>(total.miss_epoch),
                static_cast<unsigned long long>(total.miss_check), static_cast<unsigned long long>(total.uncache),
                static_cast<unsigned long long>(total.checked));
    test::require(total.hit > total.lookups / 4 && total.miss_key > 0 && total.miss_epoch > 0 &&
                      total.miss_check > 0 && total.uncache > 0,
                  "the model exercises hits and every miss reason");
}

// The descriptor rewritten while the slow lookup runs (live read): the stored image would name other bytes.
void geom_torn() {
    for (const uint32_t faults : {0u, uint32_t{drawpkt::kGeomFaultTorn}}) {
        GRig r;
        for (uint32_t a0 = 0; a0 < 0x3100; a0 += 0x80) r.write(a0, 0x80, a0);
        r.capture();
        GSite s{0x0, 32, 0x1000, 0x180, 0x3000, 4};
        GEntry e;
        std::vector<uint64_t> scratch;
        drawpkt::SlotStats st;
        const auto run = [&] {
            GSide side{r, s};
            const GLook l = drawpkt::geom_slot(side, e, scratch, st, false, faults);
            r.after(s, l);
            return l;
        };
        const uint32_t old_word = r.r32(0x3004);
        run();
        run();
        run();  // record built and current: stored
        // the record of the rewritten descriptor exists too
        r.write(0x3004, 4, 77, false);
        r.capture();
        run();
        run();
        run();
        r.ram[0x3004] = uint8_t(old_word >> 24), r.ram[0x3005] = uint8_t(old_word >> 16);
        r.ram[0x3006] = uint8_t(old_word >> 8), r.ram[0x3007] = uint8_t(old_word);
        r.capture();
        e.valid = false;  // next lookup goes slow, and the guest rewrites the descriptor during it
        r.torn_at = 0x3004;
        run();
        // the guest writes the old word back: the right record is the one of the old word
        r.ram[0x3004] = uint8_t(old_word >> 24), r.ram[0x3005] = uint8_t(old_word >> 16);
        r.ram[0x3006] = uint8_t(old_word >> 8), r.ram[0x3007] = uint8_t(old_word);
        r.capture();
        const GLook got = run();
        GRig ref = r;  // a copy evaluates today's path without disturbing r
        const GLook want_copy = ref.slow(s);
        const bool ok = got.rec != nullptr && want_copy.rec != nullptr && got.entry->key == want_copy.entry->key;
        std::printf("geom torn faults=%u: %s\n", faults, ok ? "ok" : "stale");
        test::require(ok == (faults == 0), "torn inputs: not stored (control: stale)");
    }
}

void geom_negative_controls() {
    const struct {
        uint32_t fault;
        const char* name;
    } controls[] = {{drawpkt::kGeomFaultImage, "image"},       {drawpkt::kGeomFaultIndex, "index generation"},
                    {drawpkt::kGeomFaultSpans, "span generations"}, {drawpkt::kGeomFaultEpoch, "table epoch"},
                    {drawpkt::kGeomFaultAlive, "record serial"}, {drawpkt::kGeomFaultKnown, "known generation"}};
    for (const auto& c : controls) {
        uint64_t stale = 0, bad = 0;
        for (uint32_t seed = 1; seed <= 20 && stale == 0; ++seed) {
            GeomModel m(seed, c.fault, false);
            m.run(400);
            stale += m.stale;
        }
        for (uint32_t seed = 1; seed <= 20 && bad == 0; ++seed) {
            GeomModel m(seed, c.fault, true);
            m.run(400);
            test::require(m.stale == 0, "verify serves the fresh result");
            bad += m.st.bad;
        }
        std::printf("geom negative control %s: stale=%llu verify_bad=%llu\n", c.name,
                    static_cast<unsigned long long>(stale), static_cast<unsigned long long>(bad));
        test::require(stale > 0, "a dropped rule is caught by the model");
        test::require(bad > 0, "verify counts it");
    }
}

// ---- slot 4, pipeline ---------------------------------------------------------------------------------------------
struct FakePipe {
    int id{};
};
using PKey = std::tuple<uint32_t, uint64_t, std::array<uint32_t, 2>>;
struct PipeMap {
    std::map<PKey, FakePipe*> map;
    std::deque<FakePipe> pool;
    bool replace{};  // contract control: a lookup that re-creates an existing key
    bool async_skip{};  // a key not in the map yet: build queued, null (a present key is always returned)
    uint64_t used{};
    FakePipe* lookup(const PKey& k) {
        auto it = map.find(k);
        if (it == map.end() && async_skip) return nullptr;
        if (it == map.end() || replace) {
            pool.push_back({static_cast<int>(pool.size()) + 1});
            if (it == map.end()) it = map.emplace(k, &pool.back()).first;
            else it->second = &pool.back();
        } else {
            ++used;
        }
        return it->second;
    }
};
uint64_t pipe_run(uint32_t seed, uint32_t faults, bool verify, bool replace, drawpkt::SlotStats& st) {
    std::mt19937 rng(seed);
    PipeMap a, b;
    std::vector<drawpkt::PipeEntry<PKey, FakePipe>> sites(6);
    std::vector<PKey> keys(6);
    uint64_t stale = 0;
    for (uint32_t step = 0; step < 600; ++step) {
        const uint32_t i = rng() % 6, x = rng();
        switch (rng() % 8) {
        case 0: std::get<0>(keys[i]) = x % 3; break;                  // shader
        case 1: std::get<1>(keys[i]) = x % 4; break;                  // raster key / formats
        case 2: std::get<2>(keys[i])[x % 2] = x % 3; break;           // MRT blend word
        case 3: a.replace = b.replace = replace && x % 4 == 0; break;  // (contract control only)
        case 4: a.async_skip = b.async_skip = x % 5 == 0; break;      // pending async compile: null, not kept
        default: break;
        }
        for (uint32_t s = 0; s < 6; ++s) {
            FakePipe* got = drawpkt::pipe_slot(
                sites[s], keys[s], st, verify, [&] { return a.lookup(keys[s]); }, [&] { ++a.used; }, [] {}, faults);
            FakePipe* ref = b.lookup(keys[s]);
            stale += (got == nullptr) != (ref == nullptr) || (got && got->id != ref->id);
        }
        test::require(replace || faults != 0 || a.used == b.used, "a hit notes the pipeline use, as a found lookup");
    }
    return stale;
}
void pipe_slots() {
    drawpkt::SlotStats st;
    for (uint32_t seed = 1; seed <= 30; ++seed)
        for (const bool verify : {false, true}) {
            drawpkt::SlotStats one;
            test::require(pipe_run(seed, 0, verify, false, one) == 0, "pipeline packets match the map lookup");
            test::require(one.bad == 0, "verify finds nothing");
            st.lookups += one.lookups, st.hit += one.hit, st.miss_key += one.miss_key, st.uncache += one.uncache;
        }
    std::printf("pipe slots: lookups=%llu hit=%llu miss_key=%llu uncache=%llu\n",
                static_cast<unsigned long long>(st.lookups), static_cast<unsigned long long>(st.hit),
                static_cast<unsigned long long>(st.miss_key), static_cast<unsigned long long>(st.uncache));
    test::require(st.hit > st.lookups / 3 && st.miss_key > 0 && st.uncache > 0, "hits and every miss reason");
    // negative control: key not compared
    uint64_t stale = 0, bad = 0;
    for (uint32_t seed = 1; seed <= 10; ++seed) {
        drawpkt::SlotStats one, two;
        stale += pipe_run(seed, drawpkt::kPipeFaultKey, false, false, one);
        test::require(pipe_run(seed, drawpkt::kPipeFaultKey, true, false, two) == 0, "verify serves the fresh result");
        bad += two.bad;
    }
    std::printf("pipe negative control key: stale=%llu verify_bad=%llu\n", static_cast<unsigned long long>(stale),
                static_cast<unsigned long long>(bad));
    test::require(stale > 0 && bad > 0, "key control caught, verify counts it");
    // contract control: the slot is only exact because the map never replaces a pipeline
    stale = 0;
    for (uint32_t seed = 1; seed <= 10; ++seed) {
        drawpkt::SlotStats one;
        stale += pipe_run(seed, 0, false, true, one);
    }
    std::printf("pipe contract control (map replaces values): stale=%llu\n", static_cast<unsigned long long>(stale));
    test::require(stale > 0, "a replacing map breaks the slot (why WiiUGpu's map is emplace-only)");
}
}  // namespace

int main() {
    ::setenv("NWIIU_NX_DL_MEMO", "1", 1);
    ::setenv("NWIIU_NX_DRAW_PACKET", "1", 1);
    table();
    counted_map();
    sites();
    sites_off();
    shader_handles();
    shader_negative_controls();
    tex_slots();
    tex_torn();
    tex_negative_controls();
    geom_slots();
    geom_torn();
    geom_negative_controls();
    pipe_slots();
    std::printf("draw_packet_test: ok\n");
    return 0;
}
