#pragma once

// nustate (2026-12-21): save states for NativeU titles (debug feature, default
// off). Design + limits: work/research/nustate-2026-12-21.md (local).
//
//   NWIIU_STATE=1                 F10 saves a state (keep playing), F11 relaunches
//                                 the game into the latest state of this title
//   NWIIU_STATE_DIR=<dir>         where states go (default $NWIIU_USER_DIR/states,
//                                 else ./states)
//   NWIIU_STATE_LOAD=<file>|latest  boot straight into a state (agents, b1)
//   NWIIU_STATE_SAVE_AT=<swap>[,<swap>...]  scripted saves at those swap counts
//   NWIIU_STATE_EXIT_AFTER_SAVE=1 exit (status 0) once the last scripted save is written
//
// Safe point: the start of Machine::run on the calling (main) thread. The
// cooperative scheduler is idle there and every guest thread is a CPUContext
// record (a blocked HLE call is retried on wake, so no host frame is live).
// A save request ends the scheduler's budget right after the next swap, so a
// state is frame aligned. A state only loads into the build that wrote it.

#include <atomic>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "runtime/state_archive.h"

namespace nwii::runtime {
class Machine;
class GuestMemory;
struct CPUContext;
// memory.h and cpu_context.h are in the generated-shard header closure (a
// change there rebuilds every shard), so their state walkers live here.
// Guest memory: mappings + every touched non-zero 4 KiB page; a load maps
// missing ranges, writes the pages and zeroes touched pages absent from it.
void memory_state_io(GuestMemory& memory, state::Archive& ar);
// Every CPUContext field but native_executor (set before each native dispatch).
void state_io(state::Archive& ar, CPUContext& cpu);
}

namespace nwii::runtime::savestate {

inline constexpr char kMagic[8] = {'N', 'W', 'U', 'S', 'T', 'A', 'T', '1'};
inline constexpr uint32_t kFormatVersion = 1;

struct Header {
    uint32_t version{kFormatVersion};
    std::string build_id;
    uint64_t title_id{};
    uint64_t swap{};
    std::string created;  // local time, YYYY-MM-DD HH:MM:SS
    std::string note;
    std::vector<std::pair<std::string, std::string>> env;  // NWIIU_* at save time
    uint64_t payload_bytes{};
};

// Identity of the running executable: Mach-O LC_UUID on Apple, else
// "<size>-<mtime>" of /proc/self/exe. Overridable for tests.
std::string build_id();
void set_build_id_for_tests(std::string id);

// File encoding: magic, version, header, then the zstd payload.
std::vector<uint8_t> encode(const Header& header, const std::vector<uint8_t>& payload, int level = 3);
Header decode_header(const std::vector<uint8_t>& file);
// Header + decompressed payload; throws state::StateError on a bad file.
std::pair<Header, std::vector<uint8_t>> decode(const std::vector<uint8_t>& file);
// Empty when the state can be loaded by this build, else the reason.
std::optional<std::string> refusal(const Header& header, const std::string& my_build);

// Machine payload (tests use these directly).
std::vector<uint8_t> capture(Machine& machine);
void restore(Machine& machine, std::vector<uint8_t> payload);

// File level (main thread, at a run boundary).
std::filesystem::path state_dir();
std::optional<std::filesystem::path> latest_state(const std::filesystem::path& dir);
// Writes atomically (tmp + rename); returns the path.
std::filesystem::path save_file(Machine& machine, const std::filesystem::path& dir,
                                const std::string& note, bool background);
void load_file(Machine& machine, const std::filesystem::path& path);

// Runtime hooks.
bool enabled();
// A save is waiting for a swap (cheap test for the scheduler loop).
extern std::atomic<bool> g_armed;
inline bool armed() { return g_armed.load(std::memory_order_relaxed); }
void request_save(const char* why);
void request_relaunch_latest();
// Machine::run loop (guest thread): true = end this run() now (a save is
// waiting and a swap completed since it was requested).
bool should_stop(uint64_t swap_count);
// Machine::run entry on the calling thread.
void at_run_boundary(Machine& machine);
// Wait for background writes (exit paths, tests).
void flush_writes();
// Short status for the window title ("state saved ...", 4 s), else empty.
std::string status_text();

} // namespace nwii::runtime::savestate
