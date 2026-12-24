// nxa64s1: the direct-A64 function tier (runtime/fn_tier.h) against the interpreter.
//
// tools/wiiu_fn_tier_fixture.py writes a synthetic guest image (the P2b zoo of random native and helper forms,
// diamonds, counted loops, plus call shapes: leaf / non-leaf / import / indirect in and out of the set /
// recursion / direct call out of the set / callee returning elsewhere / rescheduling import / tail branch);
// tools/wiiu_a64_emit.py --flavour nx --macho translates the set; this test links the result and runs every
// entry from random states twice on the same Horizon-like arena (uncommitted granules fault):
//   reference: the Executor with the tier off (the interpreter; no recompiled blocks in this image),
//   tier:      the Executor with NWIIU_FN_TIER=hot,
// at several slice endpoints (the tier must stop exactly where blocks would), and compares the whole context,
// the stop, and two data windows. Then verify:1 must check entries with 0 mismatches. A build with a seeded
// emitter bug (NXA_MUTATE=norev) must differ (fn_tier_mutant_test).

#include "fixture.h"

#include "nwiiu/analyzer/rpx.h"
#include "runtime/execution_image.h"
#include "runtime/executor.h"
#include "runtime/fault_table.h"
#include "runtime/fn_tier.h"
#include "runtime/memory_commit.h"
#include "test_support.h"

#include <sys/mman.h>

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <set>
#include <span>
#include <utility>
#include <string>
#include <vector>

extern "C" const nwii::runtime::fn_tier::FnEntry nufn_table[];
extern "C" const uint64_t nufn_table_count;
extern "C" uint32_t nufn_enter(nwii::runtime::CPUContext*, void*);

namespace {
using nwii::runtime::CPUContext;
using nwii::runtime::ExecutionImage;
using nwii::runtime::Executor;
using nwii::runtime::GuestMemory;
using nwii::runtime::HleAction;
namespace ft = nwii::runtime::fn_tier;

constexpr uint32_t kWinA = 0x10000000;
constexpr uint32_t kWinB = 0x20000000;
constexpr uint32_t kWinSize = 0x20000;
constexpr uint64_t kGranule = 0x10000;

uint8_t* g_arena = nullptr;
std::set<uint64_t> g_committed;
void on_created(void* base, uint64_t bytes) {
    g_arena = static_cast<uint8_t*>(base);
    test::require(::mprotect(g_arena + nwii::runtime::kArenaAttrBytes, bytes - nwii::runtime::kArenaAttrBytes,
                             PROT_NONE) == 0,
                  "protect the guest part");
}
bool on_commit(void* address, uint64_t bytes) {
    const auto off = static_cast<uint64_t>(static_cast<uint8_t*>(address) - g_arena);
    for (uint64_t g = off / kGranule; g <= (off + bytes - 1) / kGranule; ++g)
        if (g_committed.insert(g).second)
            test::require(::mprotect(g_arena + g * kGranule, kGranule, PROT_READ | PROT_WRITE) == 0, "commit");
    return true;
}

std::vector<uint8_t> read_file(const char* path) {
    std::ifstream in(path, std::ios::binary);
    test::require(static_cast<bool>(in), std::string("fixture text ") + path);
    return {std::istreambuf_iterator<char>(in), {}};
}

ExecutionImage& image() {
    static ExecutionImage made = [] {
        const auto text_bytes = read_file(NWIIU_FN_FIXTURE_TEXT);
        nwiiu::analyzer::RpxImage rpx;
        rpx.entry_point = kFixtureEntries[0];
        rpx.file_info = nwiiu::analyzer::RpxFileInfo{};
        rpx.file_info->core_stack_size = 0x10000;   // whole granules: committed == mapped
        nwiiu::analyzer::Section text;
        text.name = ".text";
        text.type = nwiiu::analyzer::kShtProgbits;
        text.flags = nwiiu::analyzer::kShfAlloc | nwiiu::analyzer::kShfExec;
        text.address = kFixtureT0;
        text.data = text_bytes;
        text.data.resize(((kFixtureT0 + text.data.size() + 0xFFFF) & ~0xFFFFu) - kFixtureT0);   // to the granule end
        text.stored_size = static_cast<uint32_t>(text.data.size());
        text.decompressed_size = text.stored_size;
        rpx.sections.push_back(std::move(text));
        auto image = nwii::runtime::make_execution_image(rpx);
        image.memory.map(kWinA, kWinSize, {true, true, false});
        image.memory.map(kWinB, kWinSize, {true, true, false});
        // small register values are bases too: low memory is committed on this arena (fastmem: unchecked
        // accesses there succeed where the interpreter faults), so make it guest memory for both
        image.memory.map(0x1000, 0xF000, {true, true, false});  // 0x10000+ and page 0 are the loader's
        for (const auto& imp : kFixtureImports) image.imports[imp.pc] = {"fnt", "import"};
        return image;
    }();
    return made;
}

uint64_t g_seed = 0x2545F4914F6CDD1Dull;
uint64_t rnd() {
    g_seed ^= g_seed << 13;
    g_seed ^= g_seed >> 7;
    g_seed ^= g_seed << 17;
    return g_seed;
}

// data windows: A, B, and low memory (all writable)
constexpr std::array<std::pair<uint32_t, uint32_t>, 3> kWindows{{{kWinA, kWinSize}, {kWinB, kWinSize},
                                                                 {0x0, 0x100000}}};
using Windows = std::array<std::vector<uint8_t>, 3>;

struct Result {
    CPUContext cpu;
    Windows mem;
    int category{};
    uint32_t stop_pc{};
    std::string reason;
};

void make_state(CPUContext& cpu, uint32_t entry, int variant) {
    cpu = CPUContext{};
    for (int i = 0; i < 32; ++i) {
        const uint64_t r = rnd();
        switch (r % 4) {
        case 0: cpu.gpr[i] = kWinA + static_cast<uint32_t>((r >> 8) % 0xF000); break;
        case 1: cpu.gpr[i] = static_cast<uint32_t>((r >> 8) % 0x800); break;
        case 2: cpu.gpr[i] = kWinA + 0x8000 + static_cast<uint32_t>((r >> 8) % 0x100); break;
        default: cpu.gpr[i] = static_cast<uint32_t>(r >> 16); break;
        }
    }
    cpu.gpr[1] = kWinA + 0x1C000;   // stack (recursion grows down 16 bytes a level)
    cpu.gpr[3] = static_cast<uint32_t>(rnd() % 40);   // recursion depth for the recursive shape
    for (auto& f : cpu.fpr)
        for (auto& lane : f) {
            const uint64_t r = rnd();
            lane = (variant & 1) && r % 7 == 0 ? 0x7FF8000000000000ull
                                               : std::bit_cast<uint64_t>(static_cast<double>(static_cast<int32_t>(r)) /
                                                                         static_cast<double>((r >> 40) | 1));
        }
    for (auto& field : cpu.cr) field = static_cast<uint8_t>(rnd() & 0xF);
    cpu.xer = static_cast<uint32_t>(rnd()) & 0xE0000000u;
    cpu.lr = kFixtureSentinel;
    cpu.ctr = static_cast<uint32_t>(rnd() % 9);
    cpu.pc = entry;
    cpu.instruction_count = 1000;
    if (variant & 2) cpu.gqr[0] = 0x00040004u;   // quantized GQR0: psq takes the helper arm
}

Windows windows() {
    Windows out;
    for (size_t k = 0; k < kWindows.size(); ++k) {
        out[k].resize(kWindows[k].second);
        image().memory.read_bytes(kWindows[k].first, std::span<uint8_t>(out[k]), 0);
    }
    return out;
}
void put_windows(const Windows& w) {
    for (size_t k = 0; k < kWindows.size(); ++k)
        image().memory.write_bytes(kWindows[k].first, std::span<const uint8_t>(w[k]), 0);
}

int g_yields = 0;
Result run(const CPUContext& start, uint64_t endpoint, ft::Mode mode) {
    ft::set_mode_for_test(mode, 1);
    Executor executor(image());
    for (const auto& imp : kFixtureImports) {
        if (imp.kind == 2) {
            executor.register_hle(imp.pc, [](CPUContext& c, GuestMemory&) {
                ++g_yields;
                c.pc = c.lr;
                return HleAction::reschedule;
            });
        } else if (imp.kind == 1) {
            executor.register_hle(imp.pc, [](CPUContext& c, GuestMemory&) {
                c.gpr[3] += 100;
                return HleAction::return_to_lr;
            });
        } else {
            const uint32_t salt = imp.pc;
            executor.register_hle(imp.pc, [salt](CPUContext& c, GuestMemory&) {
                c.gpr[3] = c.gpr[3] * 31u + salt;   // deterministic, depends on the arguments
                c.gpr[4] ^= salt;
                return HleAction::return_to_lr;
            });
        }
    }
    Result r;
    r.cpu = start;
    // up to three slices (a rescheduling import ends one; the next goes on from cpu.pc)
    for (int slice = 0; slice < 3; ++slice) {
        const auto s = executor.run_slice(r.cpu, endpoint);
        r.category = static_cast<int>(s.category);
        if (s.terminal) {
            r.stop_pc = s.terminal->pc;
            r.reason = s.terminal->reason;
            break;
        }
        if (s.category != nwii::runtime::SliceCategory::reschedule) break;
    }
    r.mem = windows();
    return r;
}

std::string diff(const Result& x, const Result& y) {
    char buf[160];
    for (int i = 0; i < 32; ++i)
        if (x.cpu.gpr[i] != y.cpu.gpr[i]) {
            std::snprintf(buf, sizeof buf, "r%d %08X vs %08X", i, x.cpu.gpr[i], y.cpu.gpr[i]);
            return buf;
        }
    for (int i = 0; i < 32; ++i)
        for (int l = 0; l < 2; ++l)
            if (x.cpu.fpr[i][l] != y.cpu.fpr[i][l]) {
                std::snprintf(buf, sizeof buf, "f%d.%d %016llX vs %016llX", i, l,
                              static_cast<unsigned long long>(x.cpu.fpr[i][l]),
                              static_cast<unsigned long long>(y.cpu.fpr[i][l]));
                return buf;
            }
    for (int i = 0; i < 8; ++i)
        if (x.cpu.cr[i] != y.cpu.cr[i]) {
            std::snprintf(buf, sizeof buf, "cr%d %X vs %X", i, x.cpu.cr[i], y.cpu.cr[i]);
            return buf;
        }
    if (x.cpu.xer != y.cpu.xer) return "xer";
    if (x.cpu.lr != y.cpu.lr) return "lr";
    if (x.cpu.ctr != y.cpu.ctr) return "ctr";
    if (x.cpu.pc != y.cpu.pc) {
        std::snprintf(buf, sizeof buf, "pc %08X vs %08X", x.cpu.pc, y.cpu.pc);
        return buf;
    }
    if (x.cpu.instruction_count != y.cpu.instruction_count) {
        std::snprintf(buf, sizeof buf, "count %llu vs %llu", static_cast<unsigned long long>(x.cpu.instruction_count),
                      static_cast<unsigned long long>(y.cpu.instruction_count));
        return buf;
    }
    if (x.cpu.fpscr != y.cpu.fpscr) return "fpscr";
    if (x.cpu.gqr != y.cpu.gqr) return "gqr";
    if (x.category != y.category) return "slice category";
    if (x.stop_pc != y.stop_pc) return "stop pc";
    for (size_t k = 0; k < kWindows.size(); ++k)
        for (size_t i = 0; i < x.mem[k].size(); ++i)
            if (x.mem[k][i] != y.mem[k][i]) {
                std::snprintf(buf, sizeof buf, "mem %08zX %02X vs %02X", kWindows[k].first + i, x.mem[k][i],
                              y.mem[k][i]);
                return buf;
            }
    return {};
}

void test_cr_roundtrip() {
    for (uint32_t n = 0; n < 16; ++n)
        for (uint32_t so = 0; so < 2; ++so) {
            CPUContext c;
            for (auto& f : c.cr) f = static_cast<uint8_t>(n);
            c.xer = so << 31;
            ft::cr_to_compare(c);
            for (auto& f : c.cr) f = 0;
            ft::cr_from_compare(c);
            for (auto f : c.cr) test::require(f == n, "CR nibble survives the compared form");
        }
    // a natively written field (crso 0) takes SO from XER
    CPUContext c;
    c.fn.crv[2] = -5;
    c.fn.crso[2] = 0;
    c.xer = 0x80000000u;
    ft::cr_from_compare(c);
    test::require(c.cr[2] == 9, "LT + SO from XER");
}

void test_store_extent() {
    CPUContext c;
    c.gpr[3] = 0x10000010;
    c.gpr[4] = 0x20;
    test::require(ft::store_extent((36u << 26) | (5u << 21) | (3u << 16) | 8u, c).address == 0x10000018, "stw ea");
    test::require(ft::store_extent((47u << 26) | (28u << 21) | (3u << 16), c).bytes == 16, "stmw r28 = 16 bytes");
    test::require(ft::store_extent((31u << 26) | (3u << 16) | (4u << 11) | (1014u << 1), c).bytes == 32, "dcbz");
    test::require(ft::store_extent((31u << 26) | (5u << 21) | (3u << 16) | (4u << 11) | (151u << 1), c).address ==
                      0x10000030,
                  "stwx ea");
    test::require(ft::store_extent((32u << 26) | (5u << 21) | (3u << 16), c).bytes == 0, "lwz stores nothing");
}

void test_differential(bool expect_mismatch) {
    size_t runs = 0, mismatches = 0, first_shown = 0, skipped = 0;
    const std::array<uint64_t, 5> quanta{1u << 20, 1, 3, 17, 60};
    const Windows initial = windows();
    for (size_t e = 0; e < std::size(kFixtureEntries); ++e) {
        for (int variant = 0; variant < 4; ++variant) {
            for (const uint64_t q : quanta) {
                CPUContext start;
                make_state(start, kFixtureEntries[e], variant);
                // random window contents, the same for both runs
                Windows w = initial;
                for (size_t k = 0; k < 2; ++k)
                    for (auto& v : w[k]) v = static_cast<uint8_t>(rnd());
                for (size_t i = 0; i < 0x1000; ++i) w[2][i] = static_cast<uint8_t>(rnd());
                put_windows(w);
                const Result ref = run(start, start.instruction_count + q, ft::Mode::off);
                put_windows(w);
                const Result got = run(start, start.instruction_count + q, ft::Mode::hot);
                ++runs;
                // the fault flavour does not check write permission (like the fault-access block tier): a store
                // into read-only text succeeds natively where the interpreter faults; not a tier property
                if (ref.reason.find("permission") != std::string::npos) {
                    ++skipped;
                    continue;
                }
                const std::string d = diff(ref, got);
                if (!d.empty()) {
                    ++mismatches;
                    if (!expect_mismatch && first_shown++ < (std::getenv("NWIIU_FNT_SHOW") ? 100000u : 12u))
                        std::fprintf(stderr, "MISMATCH fn=%08X variant=%d quantum=%llu: %s (ref stop '%s' pc %08X)\n",
                                     kFixtureEntries[e], variant, static_cast<unsigned long long>(q), d.c_str(),
                                     ref.reason.c_str(), ref.stop_pc);
                    if (std::getenv("NWIIU_FNT_DUMP") != nullptr) {
                        for (int i = 0; i < 32; ++i)
                            std::fprintf(stderr, "  r%-2d start %08X ref %08X tier %08X | f%-2d start %016llX ref %016llX tier %016llX\n", i,
                                         start.gpr[i], ref.cpu.gpr[i], got.cpu.gpr[i], i,
                                         static_cast<unsigned long long>(start.fpr[i][0]),
                                         static_cast<unsigned long long>(ref.cpu.fpr[i][0]),
                                         static_cast<unsigned long long>(got.cpu.fpr[i][0]));
                        std::fprintf(stderr, "  pc ref %08X tier %08X count ref %llu tier %llu lr %08X/%08X ctr %08X/%08X\n",
                                     ref.cpu.pc, got.cpu.pc,
                                     static_cast<unsigned long long>(ref.cpu.instruction_count),
                                     static_cast<unsigned long long>(got.cpu.instruction_count), ref.cpu.lr, got.cpu.lr,
                                     ref.cpu.ctr, got.cpu.ctr);
                    }
                }
            }
        }
    }
    put_windows(initial);
    const auto s = ft::stats();
    std::printf("fn_tier differential: runs=%zu mismatches=%zu skipped(permission)=%zu | %s\n", runs, mismatches, skipped,
                ft::beat_line().c_str());
    test::require(!kFixtureSynthetic || skipped * 20 < runs, "few permission skips");
    if (expect_mismatch) {
        test::require(mismatches > 0, "the seeded emitter bug must be seen");
        return;
    }
    test::require(mismatches == 0, "tier == interpreter on every entry, variant and quantum");
    test::require(s.entries > runs / 2, "the tier was entered");
    if (!kFixtureSynthetic) return;   // a real list: equality is the test; its exit mix is reported above
    test::require(s.reasons[ft::kReturned] > 0 && s.reasons[ft::kBudget] > 0 && s.reasons[ft::kLeave] > 0 &&
                      s.reasons[ft::kDiscard] > 0 && s.reasons[ft::kFault] > 0 && s.reasons[ft::kExt] > 0,
                  "every way out was taken (returned, budget, leave, discard, fault, ext)");
    test::require(s.imports > 0 && s.indirect > 0 && s.nested > 0 && s.helpers > 0,
                  "imports, indirect tier calls and helpers ran");
    test::require(g_yields > 0, "the rescheduling import ran");
}

void test_verify(bool expect_mismatch) {
    const auto before = ft::stats();
    for (size_t e = 0; e < std::size(kFixtureEntries); ++e) {
        CPUContext start;
        make_state(start, kFixtureEntries[e], 0);
        run(start, start.instruction_count + (1u << 20), ft::Mode::verify);
    }
    const auto after = ft::stats();
    std::printf("fn_tier verify: checked=%llu partial=%llu mismatches=%llu\n",
                static_cast<unsigned long long>(after.verify_checked - before.verify_checked),
                static_cast<unsigned long long>(after.verify_partial - before.verify_partial),
                static_cast<unsigned long long>(after.verify_mismatch - before.verify_mismatch));
    test::require(after.verify_checked - before.verify_checked > std::size(kFixtureEntries) / 2,
                  "verify:1 checked most entries");
    if (expect_mismatch) {
        test::require(after.verify_mismatch > before.verify_mismatch, "verify sees the seeded emitter bug");
        return;
    }
    test::require(after.verify_mismatch == before.verify_mismatch, "verify: 0 mismatches");
}
// An installed patch inside a listed function turns the whole tier off (its callers would call it directly).
[[maybe_unused]] void test_patched_function_turns_tier_off() {
    ft::set_mode_for_test(ft::Mode::hot, 1);
    Executor executor(image());
    executor.register_patch(kFixtureEntries[3] + 4, [](CPUContext& c, GuestMemory&) { c.pc += 4; });
    const auto before = ft::stats();
    CPUContext cpu;
    make_state(cpu, kFixtureEntries[0], 0);
    try {
        (void)executor.run_slice(cpu, cpu.instruction_count + 50);
    } catch (...) {
    }
    test::require(ft::stats().entries == before.entries, "no tier entry once a listed function is patched");
}
}  // namespace

int main() {
    ::setenv("NWIIU_GMEM_FAST", "1", 1);  // the Switch memory flavour
    nwii::runtime::ArenaCommitHooks hooks;
    hooks.commit = on_commit;
    hooks.created = on_created;
    hooks.policy = nwii::runtime::ArenaCommitPolicy::map;
    hooks.granule = kGranule;
    nwii::runtime::set_arena_commit_hooks(hooks);
    ft::register_table(nufn_table, nufn_table_count, &nufn_enter);
    image();
    if (std::getenv("NWIIU_FNT_SHOW") != nullptr)
        for (const uint64_t g : g_committed) std::fprintf(stderr, "committed granule %08llX\n",
                                                           static_cast<unsigned long long>(g * kGranule - nwii::runtime::kArenaAttrBytes));
    test_cr_roundtrip();
    test_store_extent();
#ifdef NWIIU_FN_EXPECT_MISMATCH
    test_differential(true);
    test_verify(true);
#else
    test_differential(false);
    test_verify(false);
    test_patched_function_turns_tier_off();
#endif
    std::puts("fn_tier_test ok");
    return 0;
}
