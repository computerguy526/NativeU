// nxslow: CPU clock words (nx/clock_plan.h): stock rates only, boost-mode on/off by draws.
#include "nx/clock_plan.h"

#include <cstdio>

static int g_failures = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); ++g_failures; } } while (0)

using namespace nwii::nx::clockplan;

int main() {
    CHECK(parse_cpu_mhz(nullptr) == 0);
    CHECK(parse_cpu_mhz("") == 0);
    CHECK(parse_cpu_mhz("1785") == 1785000000u);
    CHECK(parse_cpu_mhz("1020") == 1020000000u);
    CHECK(parse_cpu_mhz("2295") == 0);   // overclock: refused
    CHECK(parse_cpu_mhz("1785x") == 0);
    CHECK(parse_cpu_mhz("abc") == 0);
    CHECK(parse_cpu_mhz("1000") == 0);
    CHECK(flag_on("1") && !flag_on("0") && !flag_on("") && !flag_on(nullptr));
    {
        BoostLoad b;
        CHECK(b.step(0) == 0);  // not requested
        b.requested = true;
        CHECK(b.step(0) == +1);
        CHECK(b.step(10) == 0);
        CHECK(b.step(kBoostDrawsOff - 1) == 0);
        CHECK(b.step(kBoostDrawsOff) == -1);
        CHECK(b.step(kBoostDrawsOff + 5) == 0);
        CHECK(b.finished && !b.active);
    }
    {
        BoostLoad b;
        b.requested = true;
        CHECK(b.step(kBoostDrawsOff + 1) == 0);  // already drawing: never turned on
        CHECK(b.finished && !b.active);
    }
    if (g_failures == 0) std::printf("nx_clock_plan_test: PASS\n");
    return g_failures == 0 ? 0 : 1;
}
