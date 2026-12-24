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
//    dim, refresh on hit).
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
#include <map>
#include <random>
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
    std::printf("draw_packet_test: ok\n");
    return 0;
}
