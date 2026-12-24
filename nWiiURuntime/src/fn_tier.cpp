// nxa64s1: runtime half of the direct-A64 function tier (runtime/fn_tier.h).

#include "runtime/fn_tier.h"

#include "runtime/executor.h"
#include "runtime/fault_table.h"
#include "runtime/fn_tier_layout.h"
#include "runtime/memory.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <memory>
#include <mutex>
#include <vector>

namespace nwii::runtime::fn_tier {
namespace {
#define NUFN_CHECK(field, name) \
    static_assert(offsetof(CPUContext, field) == NUFN_OFF_##name, "fn_tier_layout.h: " #name)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
NUFN_CHECK(gpr, gpr);
NUFN_CHECK(fpr, fpr);
NUFN_CHECK(cr, cr);
NUFN_CHECK(xer, xer);
NUFN_CHECK(lr, lr);
NUFN_CHECK(ctr, ctr);
NUFN_CHECK(pc, pc);
NUFN_CHECK(fpscr, fpscr);
NUFN_CHECK(gqr, gqr);
NUFN_CHECK(fn.crv, crv);
NUFN_CHECK(fn.crso, crso);
NUFN_CHECK(fn.budget, budget);
NUFN_CHECK(fn.base, base);
NUFN_CHECK(fn.saved_sp, saved_sp);
NUFN_CHECK(fn.stack_limit, stack_limit);
NUFN_CHECK(fn.raw, raw);
NUFN_CHECK(fn.reason, reason);
#pragma GCC diagnostic pop
#undef NUFN_CHECK

// ---------------------------------------------------------------- configuration
struct Config {
    Mode mode{Mode::off};
    uint32_t every{1};
    uint32_t stack_bytes{32 * 1024};
    bool parsed{};
};
Config g_config;
std::mutex g_config_mutex;

void parse_config() {
    if (g_config.parsed) return;
    g_config.parsed = true;
    const char* word = std::getenv("NWIIU_FN_TIER");
    if (word == nullptr || word[0] == '\0' || std::strcmp(word, "off") == 0 || std::strcmp(word, "0") == 0) {
        g_config.mode = Mode::off;
    } else if (std::strcmp(word, "hot") == 0 || std::strcmp(word, "1") == 0) {
        g_config.mode = Mode::hot;
    } else if (std::strncmp(word, "verify", 6) == 0) {
        g_config.mode = Mode::verify;
        if (word[6] == ':') {
            const long n = std::strtol(word + 7, nullptr, 10);
            g_config.every = n < 1 ? 1u : static_cast<uint32_t>(std::min<long>(n, 1 << 30));
        }
    } else {
        std::fprintf(stderr, "nwiiu: fn-tier: NWIIU_FN_TIER=%s not understood (off|hot|verify[:N]); off\n", word);
    }
    if (const char* kb = std::getenv("NWIIU_FN_STACK_KB"); kb != nullptr) {
        const long v = std::strtol(kb, nullptr, 10);
        if (v >= 4 && v <= 4096) g_config.stack_bytes = static_cast<uint32_t>(v) * 1024u;
    }
}

// ---------------------------------------------------------------- table
const FnEntry* g_table{};
size_t g_count{};
EnterFn g_enter{};

// Accepted entries by guest page (64 KiB pages, word slots), built once per memory.
struct Directory {
    std::vector<std::unique_ptr<std::array<const FnEntry*, 0x4000>>> pages =
        std::vector<std::unique_ptr<std::array<const FnEntry*, 0x4000>>>(0x10000);
    const GuestMemory* memory{};
    uint8_t* base{};
    size_t patches{};   // Executor::patch_count() at activation
    bool usable{};
};
std::atomic<Directory*> g_directory{nullptr};
std::mutex g_directory_mutex;
std::vector<std::unique_ptr<Directory>> g_directories;  // kept alive (tests reset)

uint32_t crc32_update(uint32_t crc, uint8_t byte) {
    static const std::array<uint32_t, 256> table = [] {
        std::array<uint32_t, 256> t{};
        for (uint32_t i = 0; i < 256; ++i) {
            uint32_t c = i;
            for (int k = 0; k < 8; ++k) c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
            t[i] = c;
        }
        return t;
    }();
    return table[(crc ^ byte) & 0xFF] ^ (crc >> 8);
}

// ---------------------------------------------------------------- statistics (per host thread, summed on read)
struct ThreadStats {
    Stats s;
    ThreadStats();
};
std::mutex g_stats_mutex;
std::vector<ThreadStats*> g_thread_stats;
Stats g_static;  // functions / accepted / crc_rejected
ThreadStats::ThreadStats() {
    std::lock_guard lock(g_stats_mutex);
    g_thread_stats.push_back(this);
}
thread_local ThreadStats t_stats;  // never destroyed before the process ends on the paths that read it

thread_local std::exception_ptr t_pending_exception;
thread_local uint32_t t_verify_counter = 0;

Directory* activate(Executor& executor) {
    GuestMemory& memory = executor.memory();
    const size_t patches = executor.patch_count();
    if (Directory* d = g_directory.load(std::memory_order_acquire);
        d != nullptr && d->memory == &memory && d->patches == patches)
        return d;
    std::lock_guard lock(g_directory_mutex);
    if (Directory* d = g_directory.load(std::memory_order_acquire);
        d != nullptr && d->memory == &memory && d->patches == patches)
        return d;
    {
        std::lock_guard config_lock(g_config_mutex);
        parse_config();
        if (g_config.mode == Mode::off) {   // the launcher said off after a pre-main registration: never again
            g_enabled = false;
            static Directory off;            // unusable, not cached (a test may switch the mode on later)
            return &off;
        }
    }
    auto made = std::make_unique<Directory>();
    made->memory = &memory;
    made->patches = patches;
    fault::ensure(memory);
    made->usable = fault::fault_mode() && memory.has_arena() && g_enter != nullptr;
    made->base = memory.pinned_attr() + GuestMemory::kPinnedAttrBytes;
    uint64_t accepted = 0, rejected = 0, patched_fns = 0;
    if (made->usable) {
        for (size_t i = 0; i < g_count; ++i) {
            const FnEntry& e = g_table[i];
            if ((e.pc & 3) != 0 || e.end <= e.pc) {
                ++rejected;
                continue;
            }
            uint32_t crc = 0xFFFFFFFFu;
            bool ok = true;
            try {
                for (uint32_t a = e.pc; a < e.end; ++a) crc = crc32_update(crc, memory.read8(a, a));
            } catch (...) {
                ok = false;
            }
            // nxa64imp: the emitter translated each REL24 / REL14 branch to its run-time target (an import call's
            // word encodes an unmapped link-time stub): fold the image's overrides in the range into the crc the
            // same way (tools/wiiu_a64_emit.py fn_crc), so a tier built without them is rejected
            const auto& overrides = executor.branch_overrides();
            for (auto it = overrides.lower_bound(e.pc); ok && it != overrides.end() && it->first < e.end; ++it) {
                const uint32_t words[2] = {it->first, it->second};
                for (const uint32_t w : words)
                    for (int sh = 24; sh >= 0; sh -= 8) crc = crc32_update(crc, static_cast<uint8_t>(w >> sh));
            }
            bool patched = false;
            for (uint32_t a = e.pc; a < e.end && !patched; a += 4) patched = executor.is_patched(a);
            patched_fns += patched ? 1 : 0;
            if (!ok || (crc ^ 0xFFFFFFFFu) != e.crc || patched) {
                ++rejected;
                continue;
            }
            auto& page = made->pages[e.pc >> 16];
            if (!page) page = std::make_unique<std::array<const FnEntry*, 0x4000>>();
            (*page)[(e.pc & 0xFFFF) >> 2] = &e;
            ++accepted;
        }
    }
    if (made->usable && rejected != 0) {
        // nxa64imp: a crc-rejected function is still called directly (bl nufn_*) by the other tier functions, so
        // one rejection (stale list, other overrides, a relocated word) means no tier at all
        made->usable = false;
        std::fprintf(stderr, "nwiiu: fn-tier: %llu listed functions do not match guest memory + branch overrides: "
                             "tier off\n", static_cast<unsigned long long>(rejected));
    }
    if (patched_fns != 0) {
        // The emitter leaves out every function holding a profile hook address ([hle_hooks]); a patch inside a
        // listed function means the list does not belong to this profile, and its callers would run straight
        // through it (direct tier calls): no tier at all.
        made->usable = false;
        std::fprintf(stderr, "nwiiu: fn-tier: %llu listed functions hold an installed patch: tier off\n",
                     static_cast<unsigned long long>(patched_fns));
    }
    g_static.functions = g_count;
    g_static.accepted = accepted;
    g_static.crc_rejected = rejected;
    std::fprintf(stderr,
                 "nwiiu: fn-tier: mode=%s functions=%zu accepted=%llu rejected=%llu (crc / patch)%s\n",
                 g_config.mode == Mode::verify ? "verify" : "hot", g_count,
                 static_cast<unsigned long long>(accepted), static_cast<unsigned long long>(rejected),
                 made->usable ? "" : " UNUSABLE (fault mode + arena needed, no patch inside)");
    Directory* raw = made.get();
    g_directories.push_back(std::move(made));
    g_directory.store(raw, std::memory_order_release);
    return raw;
}

const FnEntry* lookup(const Directory* d, uint32_t pc) {
    const auto& page = d->pages[pc >> 16];
    return page ? (*page)[(pc & 0xFFFF) >> 2] : nullptr;
}

// ---------------------------------------------------------------- CR
inline void field_to_compare(CPUContext& cpu, int f) {
    const uint8_t n = cpu.cr[static_cast<size_t>(f)] & 0xF;
    const uint8_t rel = n & 0xE;
    int64_t v;
    bool ok = true;
    switch (rel) {
    case 8: v = -1; break;
    case 4: v = 1; break;
    case 2: v = 0; break;
    case 10: v = static_cast<int64_t>(0x8000000000000000ull); break;  // LT + EQ
    case 6: v = static_cast<int64_t>(0x100000000ull); break;          // GT + EQ
    default: v = 0; ok = false; break;
    }
    cpu.fn.crv[f] = v;
    cpu.fn.crso[f] = ok ? static_cast<uint8_t>((n & 1) ? 2 : 1) : static_cast<uint8_t>(0x10 | n);
}

inline void field_from_compare(CPUContext& cpu, int f) {
    const uint8_t so = cpu.fn.crso[f];
    if (so & 0x10) {
        cpu.cr[static_cast<size_t>(f)] = so & 0xF;
        return;
    }
    const int64_t v = cpu.fn.crv[f];
    uint8_t n = 0;
    if (v < 0) n |= 8;
    if (v > 0) n |= 4;
    if (static_cast<uint32_t>(v) == 0) n |= 2;
    const uint32_t sobit = so == 0 ? (cpu.xer >> 31) : (so == 2 ? 1u : 0u);
    cpu.cr[static_cast<size_t>(f)] = static_cast<uint8_t>(n | sobit);
}

// ---------------------------------------------------------------- verify
struct Regs {
    std::array<uint32_t, 32> gpr;
    std::array<std::array<uint64_t, 2>, 32> fpr;
    std::array<uint8_t, 8> cr;
    uint32_t xer, lr, ctr, pc, fpscr;
    std::array<uint32_t, 8> gqr;
    uint64_t count;
};
Regs regs_of(const CPUContext& c) {
    return Regs{c.gpr, c.fpr, c.cr, c.xer, c.lr, c.ctr, c.pc, c.fpscr, c.gqr, c.instruction_count};
}
struct JournalByte {
    uint32_t address;
    uint32_t step;
    uint8_t old_value;
    uint8_t new_value;
};
enum class RefStop : uint8_t { cap, import, exception, unaligned };
struct Reference {
    std::vector<Regs> snaps;  // snaps[k] = state after k steps
    std::vector<JournalByte> journal;
    uint32_t steps{};
    RefStop stop{RefStop::cap};
};
thread_local Reference* t_reference = nullptr;

constexpr uint32_t kVerifyCap = 4096;

void run_reference(Executor& executor, const CPUContext& start, uint64_t endpoint, Reference& ref) {
    GuestMemory& memory = executor.memory();
    CPUContext r = start;
    ref.snaps.clear();
    ref.journal.clear();
    ref.snaps.push_back(regs_of(r));
    const uint64_t budget = endpoint - start.instruction_count;
    const uint32_t cap = static_cast<uint32_t>(std::min<uint64_t>(budget, kVerifyCap));
    ref.stop = RefStop::cap;
    uint32_t k = 0;
    for (; k < cap; ++k) {
        const uint32_t pc = r.pc;
        if ((pc & 3) != 0) {
            ref.stop = RefStop::unaligned;
            break;
        }
        if (executor.is_import(pc) || executor.is_patched(pc)) {
            ref.stop = RefStop::import;
            break;
        }
        const size_t first = ref.journal.size();
        try {
            const uint32_t word = memory.read32(pc, pc);
            const StoreExtent se = store_extent(word, r);
            for (uint32_t b = 0; b < se.bytes; ++b) {
                const uint32_t a = se.address + b;
                try {
                    ref.journal.push_back({a, k, memory.read8(a, pc), 0});
                } catch (...) {
                }
            }
            const uint64_t before = r.instruction_count;
            executor.step(r);
            r.instruction_count = before + 1;
        } catch (...) {
            // the step did not complete: its journal still holds the old bytes (undo restores them)
            for (size_t j = first; j < ref.journal.size(); ++j) ref.journal[j].new_value = ref.journal[j].old_value;
            ref.stop = RefStop::exception;
            break;
        }
        for (size_t j = first; j < ref.journal.size(); ++j) {
            try {
                ref.journal[j].new_value = memory.read8(ref.journal[j].address, pc);
            } catch (...) {
                ref.journal[j].new_value = ref.journal[j].old_value;
            }
        }
        ref.snaps.push_back(regs_of(r));
    }
    ref.steps = k;
    for (size_t j = ref.journal.size(); j-- > 0;) {
        try {
            memory.write8(ref.journal[j].address, ref.journal[j].old_value, 0);
        } catch (...) {
        }
    }
}

void compare(Executor& executor, const Reference& ref, const CPUContext& start, const CPUContext& after,
             uint32_t imports_called, uint32_t entry_pc) {
    Stats& s = t_stats.s;
    const uint64_t n1 = after.instruction_count - start.instruction_count;
    if (n1 > ref.steps || (ref.stop == RefStop::import && n1 == ref.steps && imports_called != 0) ||
        (imports_called != 0 && ref.stop != RefStop::import)) {
        ++s.verify_partial;
        return;
    }
    const Regs& want = ref.snaps[n1];
    const Regs got = regs_of(after);
    char what[160] = "";
    auto note = [&](const char* text) {
        if (what[0] == '\0') std::snprintf(what, sizeof what, "%s", text);
    };
    char buf[96];
    for (int i = 0; i < 32; ++i)
        if (want.gpr[i] != got.gpr[i]) {
            std::snprintf(buf, sizeof buf, "r%d want %08X got %08X", i, want.gpr[i], got.gpr[i]);
            note(buf);
        }
    for (int i = 0; i < 32; ++i)
        for (int l = 0; l < 2; ++l)
            if (want.fpr[i][l] != got.fpr[i][l]) {
                std::snprintf(buf, sizeof buf, "f%d.%d want %016llX got %016llX", i, l,
                              static_cast<unsigned long long>(want.fpr[i][l]),
                              static_cast<unsigned long long>(got.fpr[i][l]));
                note(buf);
            }
    for (int i = 0; i < 8; ++i)
        if (want.cr[i] != got.cr[i]) {
            std::snprintf(buf, sizeof buf, "cr%d want %X got %X", i, want.cr[i], got.cr[i]);
            note(buf);
        }
    if (want.xer != got.xer) note("xer");
    if (want.lr != got.lr) note("lr");
    if (want.ctr != got.ctr) note("ctr");
    if (want.pc != got.pc) {
        std::snprintf(buf, sizeof buf, "pc want %08X got %08X", want.pc, got.pc);
        note(buf);
    }
    if (want.fpscr != got.fpscr) note("fpscr");
    if (want.gqr != got.gqr) note("gqr");
    // memory: bytes the reference wrote before n1 hold its values, the rest of its bytes their old values
    GuestMemory& memory = executor.memory();
    std::vector<std::pair<uint32_t, uint8_t>> expect;
    expect.reserve(ref.journal.size());
    for (const JournalByte& j : ref.journal) {
        const uint8_t v = j.step < n1 ? j.new_value : j.old_value;
        auto it = std::find_if(expect.begin(), expect.end(), [&](const auto& e) { return e.first == j.address; });
        if (it == expect.end())
            expect.emplace_back(j.address, v);
        else if (j.step < n1)
            it->second = v;
    }
    for (const auto& [a, v] : expect) {
        uint8_t now = 0;
        try {
            now = memory.read8(a, 0);
        } catch (...) {
            continue;
        }
        if (now != v) {
            std::snprintf(buf, sizeof buf, "mem %08X want %02X got %02X", a, v, now);
            note(buf);
            break;
        }
    }
    ++s.verify_checked;
    if (what[0] != '\0') {
        const uint64_t bad = ++s.verify_mismatch;
        if (bad <= 20)
            std::fprintf(stderr, "nwiiu: FN-VERIFY mismatch fn=%08X entry_count=%llu instr=%llu exit_pc=%08X: %s\n",
                         entry_pc, static_cast<unsigned long long>(start.instruction_count),
                         static_cast<unsigned long long>(n1), after.pc, what);
    }
}

uint32_t reason_index(uint32_t r) { return r < kReasonCount ? r : kDiscard; }
}  // namespace

bool g_enabled = false;

void register_table(const FnEntry* entries, size_t count, EnterFn enter) {
    // May run before main (the NX image registers from a static initializer, before nx_platform's setenv of the
    // launcher words): the environment is read at the first entry attempt (activate), which also turns
    // g_enabled off again for NWIIU_FN_TIER=off.
    std::lock_guard lock(g_config_mutex);
    g_table = entries;
    g_count = count;
    g_enter = enter;
    g_enabled = count != 0 && enter != nullptr && (!g_config.parsed || g_config.mode != Mode::off);
}

Mode mode() {
    std::lock_guard lock(g_config_mutex);
    parse_config();
    return g_config.mode;
}
uint32_t verify_every() {
    std::lock_guard lock(g_config_mutex);
    parse_config();
    return g_config.every;
}

void set_mode_for_test(Mode mode, uint32_t every) {
    std::lock_guard lock(g_config_mutex);
    parse_config();
    g_config.mode = mode;
    g_config.every = every < 1 ? 1 : every;
    g_enabled = mode != Mode::off && g_count != 0 && g_enter != nullptr;
}

void set_stack_kb_for_test(uint32_t kb) {
    std::lock_guard lock(g_config_mutex);
    parse_config();
    g_config.stack_bytes = (kb == 0 ? 32u : kb) * 1024u;
}

void reset_for_test() {
    std::lock_guard lock(g_directory_mutex);
    g_directory.store(nullptr, std::memory_order_release);
}

void cr_to_compare(CPUContext& cpu) {
    for (int f = 0; f < 8; ++f) field_to_compare(cpu, f);
}
void cr_from_compare(CPUContext& cpu) {
    for (int f = 0; f < 8; ++f) field_from_compare(cpu, f);
}

bool try_enter(Executor& executor, CPUContext& cpu, uint64_t endpoint) {
    const uint32_t pc = cpu.pc;
    if ((pc & 3) != 0 || cpu.instruction_count >= endpoint) return false;
    Directory* d = activate(executor);
    if (!d->usable) return false;
    const FnEntry* e = lookup(d, pc);
    if (e == nullptr) return false;
    Stats& s = t_stats.s;
    if (executor.fn_tier_blocked()) {
        ++s.refused;
        return false;
    }
    const bool verify = g_config.mode == Mode::verify && (++t_verify_counter % g_config.every) == 0;
    CPUContext start;
    if (verify) {
        if (t_reference == nullptr) {
            t_reference = new Reference;  // per host thread, kept for the process
            t_reference->snaps.reserve(kVerifyCap + 1);
        }
        start = cpu;
        run_reference(executor, cpu, endpoint, *t_reference);
    }
    const uint64_t imports_before = s.imports + s.indirect;
    cpu.current_instruction.reset();
    cr_to_compare(cpu);
    cpu.fn.budget = static_cast<int64_t>(endpoint - cpu.instruction_count);
    cpu.fn.endpoint = endpoint;
    cpu.fn.base = d->base;
    cpu.fn.executor = &executor;
    cpu.fn.saved_sp = 0;
    cpu.fn.pending = 0;
    cpu.fn.reason = 0;
    const auto sp = reinterpret_cast<uintptr_t>(__builtin_frame_address(0));
    cpu.fn.stack_limit = sp - g_config.stack_bytes;
    const uint64_t count0 = cpu.instruction_count;
    const uint32_t reason = g_enter(&cpu, e->fn);
    cpu.instruction_count = endpoint - static_cast<uint64_t>(cpu.fn.budget);
    cr_from_compare(cpu);
    ++s.entries;
    ++s.reasons[reason_index(reason)];
    s.instructions += cpu.instruction_count - count0;
    if (t_pending_exception) {
        std::exception_ptr ex = t_pending_exception;
        t_pending_exception = nullptr;
        std::rethrow_exception(ex);
    }
    if (verify)
        compare(executor, *t_reference, start, cpu,
                static_cast<uint32_t>(s.imports + s.indirect - imports_before), pc);
    return true;
}

Stats stats() {
    Stats out = g_static;
    std::lock_guard lock(g_stats_mutex);
    for (const ThreadStats* t : g_thread_stats) {
        const Stats& s = t->s;
        out.entries += s.entries;
        out.instructions += s.instructions;
        out.refused += s.refused;
        for (size_t i = 0; i < kReasonCount; ++i) out.reasons[i] += s.reasons[i];
        out.helpers += s.helpers;
        out.imports += s.imports;
        out.indirect += s.indirect;
        out.nested += s.nested;
        out.verify_checked += s.verify_checked;
        out.verify_mismatch += s.verify_mismatch;
        out.verify_skipped += s.verify_skipped;
        out.verify_partial += s.verify_partial;
    }
    return out;
}

std::string beat_line() {
    if (!g_enabled) return {};
    const Stats s = stats();
    char line[512];
    std::snprintf(line, sizeof line,
                  "fn: mode=%s fns=%llu/%llu enter=%llu instr=%llu ret=%llu budget=%llu discard=%llu leave=%llu "
                  "fault=%llu raw=%llu stack=%llu helperx=%llu ext=%llu helpers=%llu imports=%llu indirect=%llu "
                  "nested=%llu refused=%llu",
                  g_config.mode == Mode::verify ? "verify" : "hot",
                  static_cast<unsigned long long>(s.accepted), static_cast<unsigned long long>(s.functions),
                  static_cast<unsigned long long>(s.entries), static_cast<unsigned long long>(s.instructions),
                  static_cast<unsigned long long>(s.reasons[kReturned]),
                  static_cast<unsigned long long>(s.reasons[kBudget]),
                  static_cast<unsigned long long>(s.reasons[kDiscard]),
                  static_cast<unsigned long long>(s.reasons[kLeave]),
                  static_cast<unsigned long long>(s.reasons[kFault]),
                  static_cast<unsigned long long>(s.reasons[kRaw]),
                  static_cast<unsigned long long>(s.reasons[kStack]),
                  static_cast<unsigned long long>(s.reasons[kHelper]),
                  static_cast<unsigned long long>(s.reasons[kExt]), static_cast<unsigned long long>(s.helpers),
                  static_cast<unsigned long long>(s.imports), static_cast<unsigned long long>(s.indirect),
                  static_cast<unsigned long long>(s.nested), static_cast<unsigned long long>(s.refused));
    std::string out = line;
    if (g_config.mode == Mode::verify) {
        std::snprintf(line, sizeof line, " | FN-VERIFY checked=%llu partial=%llu mismatches=%llu",
                      static_cast<unsigned long long>(s.verify_checked),
                      static_cast<unsigned long long>(s.verify_partial),
                      static_cast<unsigned long long>(s.verify_mismatch));
        out += line;
    }
    return out;
}

StoreExtent store_extent(uint32_t word, const CPUContext& cpu) {
    const uint32_t op = word >> 26;
    const uint32_t s = (word >> 21) & 31, a = (word >> 16) & 31, b = (word >> 11) & 31;
    const auto base = [&](uint32_t r) { return r == 0 ? 0u : cpu.gpr[r]; };
    const uint32_t d16 = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(word & 0xFFFF)));
    switch (op) {
    case 36: case 37: return {base(a) + d16, 4};       // stw(u)
    case 38: case 39: return {base(a) + d16, 1};       // stb(u)
    case 44: case 45: return {base(a) + d16, 2};       // sth(u)
    case 47: return {base(a) + d16, 4 * (32 - s)};     // stmw
    case 52: case 53: return {base(a) + d16, 4};       // stfs(u)
    case 54: case 55: return {base(a) + d16, 8};       // stfd(u)
    case 60: case 61: {                                // psq_st(u)
        const uint32_t d12 = static_cast<uint32_t>(static_cast<int32_t>((word & 0xFFF) << 20) >> 20);
        const bool w = (word >> 15) & 1;
        const uint32_t gqr = cpu.gqr[(word >> 12) & 7];
        const uint32_t type = gqr & 7;
        const uint32_t size = type == 4 || type == 6 ? 1 : type == 5 || type == 7 ? 2 : 4;
        return {base(a) + d12, size * (w ? 1u : 2u)};
    }
    case 4: {
        const uint32_t xo6 = (word >> 1) & 0x3F;
        if (xo6 == 7 || xo6 == 39) {                   // psq_stx / psq_stux
            const bool w = (word >> 10) & 1;
            const uint32_t gqr = cpu.gqr[(word >> 7) & 7];
            const uint32_t type = gqr & 7;
            const uint32_t size = type == 4 || type == 6 ? 1 : type == 5 || type == 7 ? 2 : 4;
            return {base(a) + cpu.gpr[b], size * (w ? 1u : 2u)};
        }
        if (((word >> 1) & 0x3FF) == 1014) return {(base(a) + cpu.gpr[b]) & ~31u, 32};  // dcbz_l
        return {};
    }
    case 31: {
        const uint32_t xo = (word >> 1) & 0x3FF;
        const uint32_t ea = base(a) + cpu.gpr[b];
        switch (xo) {
        case 151: case 183: case 662: case 150: case 663: case 695: case 983: return {ea, 4};
        case 215: case 247: return {ea, 1};
        case 407: case 439: case 918: return {ea, 2};
        case 727: case 759: return {ea, 8};
        case 725: return {base(a), b == 0 ? 32u : b};                    // stswi
        case 661: return {ea, cpu.xer & 0x7F};                           // stswx
        case 1014: return {ea & ~31u, 32};                               // dcbz
        default: return {};
        }
    }
    default: return {};
    }
}

}  // namespace nwii::runtime::fn_tier

using nwii::runtime::CPUContext;
using nwii::runtime::Executor;
namespace ft = nwii::runtime::fn_tier;

extern "C" uint32_t nufn_helper_c(CPUContext* cpu, uint32_t word, uint32_t pc) {
    const uint32_t op = word >> 26;
    // branch forms, sc, traps and rfi never run here (the emitter does not hand them over; refuse anyway)
    if (op == 16 || op == 17 || op == 18 || op == 3 || (op == 19 && ((word >> 1) & 0x3FF) != 0 &&
                                                          (((word >> 1) & 0x3FF) == 16 || ((word >> 1) & 0x3FF) == 528 ||
                                                           ((word >> 1) & 0x3FF) == 50 || ((word >> 1) & 0x3FF) == 150)) ||
        (op == 31 && ((word >> 1) & 0x3FF) == 4))
        return 1;
    Executor& executor = *static_cast<Executor*>(cpu->fn.executor);
    ++ft::t_stats.s.helpers;
    ft::cr_from_compare(*cpu);
    // the step may throw half way (a guest fault after a partial update): keep the whole context to put back
    CPUContext saved = *cpu;
    const uint64_t count = cpu->instruction_count;
    cpu->pc = pc;
    try {
        executor.step(*cpu);
    } catch (...) {
        *cpu = saved;
        ft::cr_to_compare(*cpu);
        return 2;
    }
    cpu->instruction_count = count;
    if (cpu->pc != pc + 4) {  // not a plain instruction after all: undo is impossible, leave after it
        cpu->pc = pc + 4;
    }
    ft::cr_to_compare(*cpu);
    return 0;
}

extern "C" uint32_t nufn_ext_c(CPUContext* cpu, uint32_t target, uint32_t next_pc) {
    Executor& executor = *static_cast<Executor*>(cpu->fn.executor);
    ft::Stats& s = ft::t_stats.s;
    try {
        // a tier function (indirect call into the hot set): nested entry on the same context
        if (ft::Directory* d = ft::g_directory.load(std::memory_order_acquire); d != nullptr) {
            if (const ft::FnEntry* e = (target & 3) == 0 ? ft::lookup(d, target) : nullptr; e != nullptr) {
                ++s.indirect;
                ++s.nested;
                cpu->pc = target;
                const uint32_t reason = ft::g_enter(cpu, e->fn);
                if (reason == ft::kReturned && cpu->pc == next_pc) return 0;
                return 1;
            }
        }
        cpu->pc = target;
        if (cpu->fn.budget <= 0) {   // the call used the slice's last instruction: the executor stops before the
            cpu->fn.reason = ft::kBudget;   // import too (its loop tests the endpoint first)
            return 1;
        }
        cpu->instruction_count = cpu->fn.endpoint - static_cast<uint64_t>(cpu->fn.budget);
        ft::cr_from_compare(*cpu);
        const bool returned = executor.fn_import_call(*cpu);
        ft::cr_to_compare(*cpu);
        cpu->fn.budget = static_cast<int64_t>(cpu->fn.endpoint - cpu->instruction_count);
        if (returned) {
            ++s.imports;
            if (cpu->pc == next_pc) return 0;
            cpu->fn.reason = ft::kDiscard;
            return 1;
        }
        if (Executor::fn_peek_pending() != 0) {
            ++s.imports;
            cpu->fn.reason = ft::kExt;
            return 1;
        }
        // neither: the executor runs the callee (block tier / interpreter, or reports a missing import)
        cpu->pc = target;
        cpu->fn.reason = ft::kLeave;
        return 1;
    } catch (...) {
        ft::t_pending_exception = std::current_exception();
        cpu->fn.reason = ft::kExt;
        ft::cr_to_compare(*cpu);
        return 1;
    }
}
