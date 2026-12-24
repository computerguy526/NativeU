// nxdrawpkt NWIIU_NX_DRAW_PACKET=1|verify (runtime/draw_packet.h), synthetic data:
//  - the packet table (claim, sweep at the cap) and CountedMap (the epochs of slot 2);
//  - sites: the guest publishes {recording, command index} per replayed command, 0 outside a replay, restored
//    after a nested call, a new recording gets a new id;
//  - slot 1 (shader): ShaderMemo handles against the uncached hash and a plain memo in a random model (notified
//    program writes, un-notified descriptor / fetch rewrites, invalidates, unknown generations, refused spans),
//    every draw compared with what the same memo returns without packets,
//    and one negative control per check of handle_hit (each must produce a stale result the model catches).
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
    std::printf("draw_packet_test: ok\n");
    return 0;
}
