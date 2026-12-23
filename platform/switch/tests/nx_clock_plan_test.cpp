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
    {   // nxboost: LoadBoost with a fake backend
        struct Fake {
            LoadBoost b; bool boosted = false; int calls = 0; bool ok = true;
            void tick(uint64_t t, bool load, uint64_t draws) {
                const int d = b.step(t, load, draws);
                if (d == 0) return;
                ++calls;
                if (ok) boosted = d > 0;
                b.applied(d, ok, t);
            }
        };
        Fake f; f.b.enabled = true;
        f.tick(0, false, 0); CHECK(f.boosted);                  // boot
        f.tick(1000, false, kBoostDrawsOff - 1); CHECK(f.boosted);
        f.tick(2000, false, kBoostDrawsOff); CHECK(!f.boosted);  // first title frames: off
        f.tick(3000, true, kBoostDrawsOff); CHECK(f.boosted);    // episode opens
        f.tick(4000, true, kBoostDrawsOff); CHECK(f.calls == 3); // no repeated calls
        f.tick(5000, false, kBoostDrawsOff); CHECK(!f.boosted);  // episode closes
        f.tick(10000, true, kBoostDrawsOff); CHECK(f.boosted);
        f.tick(10000 + kBoostMaxMs - 1, true, kBoostDrawsOff); CHECK(f.boosted);
        f.tick(10000 + kBoostMaxMs, true, kBoostDrawsOff); CHECK(!f.boosted && f.b.caps == 1);  // cap
        f.tick(10000 + kBoostMaxMs + 1000, true, kBoostDrawsOff); CHECK(!f.boosted);  // cooldown
        f.tick(10000 + kBoostMaxMs + kBoostCooldownMs, true, kBoostDrawsOff); CHECK(f.boosted);  // back
        f.b.suspend(); f.tick(200000, true, kBoostDrawsOff); CHECK(!f.boosted);  // applet focus lost / exit
        f.tick(200500, true, kBoostDrawsOff); CHECK(!f.boosted);
        f.b.resume(); f.tick(201000, true, kBoostDrawsOff); CHECK(f.boosted);
        // disabled: never calls
        Fake g; g.tick(0, true, 0); CHECK(g.calls == 0);
        // failing backend: gives up after kBoostMaxFails, then stays quiet
        Fake h; h.b.enabled = true; h.ok = false;
        for (int i = 0; i < 10; ++i) h.tick(1000 * i, true, 0);
        CHECK(h.calls == kBoostMaxFails && !h.b.enabled && !h.boosted);
    }
    if (g_failures == 0) std::printf("nx_clock_plan_test: PASS\n");
    return g_failures == 0 ? 0 : 1;
}
