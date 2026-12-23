// nxbest3: role priorities, guest priority word, boot table (nx/thread_plan.h).
#undef NDEBUG
#include "nx/thread_plan.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

static void require(bool c, const char* m) {
    if (!c) { std::fprintf(stderr, "FAIL: %s\n", m); std::exit(1); }
}

int main() {
    using namespace nwii::nx::threadplan;
    require(priorities_on(nullptr) && priorities_on("1") && !priorities_on("0"), "NWIIU_NX_PRIO default on, 0 off");
    require(role_priority(Kind::guest, true) == 0x3B && role_priority(Kind::render, true) == 0x2C &&
                role_priority(Kind::worker, true) == 0x3B && role_priority(Kind::loader, true) == 0x3C &&
                role_priority(Kind::audio, true) == 0x2B && role_priority(Kind::profiler, true) == 0x1E,
            "role priorities: guest 0x3B at boot, render 0x2C, workers 0x3B, loader 0x3C, audio 0x2B, profiler 0x1E");
    require(role_priority(Kind::audio, true) < role_priority(Kind::render, true) &&
                role_priority(Kind::render, true) < role_priority(Kind::worker, true),
            "audio above render above workers (lower number = higher priority)");
    require(role_priority(Kind::guest, false) == -1 && role_priority(Kind::render, false) == -1 &&
                role_priority(Kind::loader, false) == kLoader,
            "NWIIU_NX_PRIO=0: nothing changes but the loader step");
    require(guest_play_priority(nullptr, true) == 0x2C && guest_play_priority("", true) == 0x2C, "guest -> 0x2C by default");
    require(guest_play_priority("0", true) == -1 && guest_play_priority("off", true) == -1, "0/off keeps the guest at 0x3B");
    require(guest_play_priority("0x3A", true) == 0x3A && guest_play_priority("58", true) == 58, "hex and decimal values");
    require(guest_play_priority("0x10", true) == 0x2C && guest_play_priority("x", true) == 0x2C, "out of range -> default");
    require(guest_play_priority(nullptr, false) == -1, "priorities off: guest untouched");

    Table<4> t;
    t.put({7, Kind::guest, 0, 1, 0x3B, 0});
    t.put({9, Kind::worker, 2, 6, 0x3B, 0});
    t.put({7, Kind::guest, 0, 1, 0x2C, 0});
    for (uint64_t i = 10; i < 20; ++i) t.put({i, Kind::worker, 2, 6, 0x3B, 0});
    require(t.count == 4, "table bounded, same tid updated in place");
    std::vector<std::string> lines;
    t.format([&](const char* l) { lines.emplace_back(l); });
    require(lines.size() == 4 && lines[0].find("tid=7 role=guest core=0 mask=0x1 prio=0x2C") != std::string::npos,
            "table line carries the latest values");
    std::puts("nx_thread_plan_test OK");
    return 0;
}
