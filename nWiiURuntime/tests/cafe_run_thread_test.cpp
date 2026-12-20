// OSRunThread on the default core threads (Cemu semantics): a fresh thread
// runs the entry, and so does one whose previous run ended (MORIBUND); a
// non-default thread is refused. Synthetic guest images only.
#undef NDEBUG
#include "runtime/cafe_abi.h"
#include "runtime/machine.h"
#include "test_support.h"

#include <array>
#include <cstdint>

namespace {
namespace abi = nwii::runtime::abi;
using nwii::runtime::ExecutionImage;
using nwii::runtime::Machine;

constexpr uint32_t kReturn = 0x02000000;
constexpr uint32_t kEntry = 0x02001000;
constexpr uint32_t kRunThread = 0xC0001000;
constexpr uint32_t kExitThread = 0xC0001004;

ExecutionImage make_image() {
    ExecutionImage image;
    image.stack_base = 0x4FF00000;
    image.stack_top = 0x50000000;
    std::array<uint8_t, 0x100> nops{};
    for (size_t i = 0; i < nops.size(); i += 4) nops[i] = 0x60;
    nops[nops.size() - 4] = 0x48;  // b .
    image.memory.map(kReturn, nops.size(), {true, false, true}, {nops.data(), nops.size()});
    const uint8_t blr[4] = {0x4E, 0x80, 0x00, 0x20};
    image.memory.map(kEntry, 0x100, {true, false, true}, {blr, sizeof(blr)});
    image.memory.map(0x4FFF0000, 0x10000, {true, true, false});
    image.imports.emplace(kRunThread, nwii::runtime::ImportTarget{"coreinit", "OSRunThread"});
    image.imports.emplace(kExitThread, nwii::runtime::ImportTarget{"coreinit", "OSExitThread"});
    return image;
}

uint32_t run_thread(Machine& machine, uint32_t thread) {
    auto& cpu = machine.main_context();
    cpu.running = true;
    cpu.pc = kRunThread;
    cpu.lr = kReturn;
    cpu.gpr[3] = thread;
    cpu.gpr[4] = kEntry;
    cpu.gpr[5] = 0;
    cpu.gpr[6] = 0;
    machine.run(1, 1);
    return cpu.gpr[3];
}

uint8_t state(ExecutionImage& image, uint32_t thread) {
    return image.memory.read8(thread + abi::kOsThreadStateOffset, 0);
}
}  // namespace

int main() {
    auto image = make_image();
    Machine machine(image);
    constexpr uint32_t core2 = abi::kDefaultThreadCore2;
    test::require(run_thread(machine, core2) == 1, "fresh default thread runs");
    for (int i = 0; i < 64 && state(image, core2) != abi::kThreadMoribund; ++i) {
        machine.run(256, 256);
    }
    test::require(state(image, core2) == abi::kThreadMoribund, "the job ran and ended");
    test::require(run_thread(machine, core2) == 1, "an ended default thread runs a new job");
    test::require(state(image, core2) == abi::kThreadReady, "and is ready again");
    for (int i = 0; i < 64 && state(image, core2) != abi::kThreadMoribund; ++i) {
        machine.run(256, 256);
    }
    test::require(state(image, core2) == abi::kThreadMoribund, "the second job ended too");
    test::require(run_thread(machine, abi::kMainThread) == 0, "the main thread is refused");
    return 0;
}
