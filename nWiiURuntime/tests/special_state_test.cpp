// yoshicolour: NWIIU_SPECIAL_STATE decision logic (runtime/special_state.h),
// synthetic inputs only (no game data).
#include "runtime/gx2_prep_draw.h"
#include "runtime/special_state.h"
#include "test_support.h"

#include <cstring>

namespace ss = nwii::runtime::specialstate;

namespace {
uint32_t bits(float f) {
    uint32_t u;
    std::memcpy(&u, &f, sizeof u);
    return u;
}
uint64_t key_of(bool word, uint16_t flags) {
    nwii::runtime::prepdraw::KeyBuilder k;
    k.word(0x50D0'0001ull);
    k.word(0x1234);
    if (uint64_t sw = 0; ss::prep_key_word(word, flags, sw)) k.word(sw);
    return k.digest().a;
}
}  // namespace

int main() {
    // Flag tracking: enable/disable per id, order independent, unknown ids ignored.
    uint16_t f = 0;
    f = ss::apply(f, 8, 1);
    test::require(ss::on(f, 8) && !ss::on(f, 0), "enable 8");
    f = ss::apply(f, 0, 1);
    test::require(ss::on(f, 0) && ss::on(f, 8), "enable 0 keeps 8");
    f = ss::apply(f, 8, 0);
    test::require(!ss::on(f, 8) && ss::on(f, 0), "disable 8 keeps 0");
    f = ss::apply(f, 8, 0);
    test::require(!ss::on(f, 8), "double disable stays off");
    test::require(ss::apply(f, 9, 1) == f && ss::apply(f, 0xFFFFFFFFu, 1) == f,
                  "unknown ids leave the flags");
    test::require(ss::apply(0, 2, 0x100) == 4, "any non-zero enable value turns the state on");
    f = ss::apply(f, 0, 0);
    test::require(f == 0, "all off");

    // Draw action: only state 8 with the word on is a clear.
    test::require(ss::draw_action(false, 1u << 8) == ss::DrawAction::normal, "word off: legacy draw");
    test::require(ss::draw_action(true, 1u << 8) == ss::DrawAction::clear_as_depth, "state 8: clear");
    test::require(ss::draw_action(true, (1u << 0) | (1u << 1) | (1u << 2)) == ss::DrawAction::normal,
                  "states 0/1/2: census only, draw unchanged");
    test::require(ss::draw_action(true, 0) == ss::DrawAction::normal, "no state: normal");

    // Clear value: pixel uniform register 0.
    std::array<uint32_t, 8> bank{bits(0.f), bits(0.25f), bits(1.f), bits(0.5f), bits(9.f)};
    const auto v = ss::clear_value(bank.data(), true);
    test::require(v[0] == 0.f && v[1] == 0.25f && v[2] == 1.f && v[3] == 0.5f, "value from reg 0");
    const auto z = ss::clear_value(bank.data(), false);
    test::require(z[0] == 0.f && z[1] == 0.f && z[2] == 0.f && z[3] == 0.f, "empty bank clears to 0");

    // Targets: a colour target at the depth base -> one clear plan, full surface.
    const std::vector<ss::TargetRef> targets{
        {0x10000000, 1280, 720, 0},  // scene
        {0x20000000, 320, 180, 0},   // the aliased post target
        {0x20000000, 320, 180, 2},   // an array slice view at the same base: not whole-surface
        {0x30000000, 160, 90, 0},
    };
    const auto picks = ss::clear_targets(0x20000000, targets);
    test::require(picks.size() == 1 && picks[0] == 1, "one clear plan for the aliased target");
    test::require(targets[picks[0]].width == 320 && targets[picks[0]].height == 180, "full size");
    test::require(ss::clear_targets(0x40000000, targets).empty(), "no colour target at base: no-op");
    test::require(ss::clear_targets(0, targets).empty(), "no depth bound: no-op");
    const std::vector<ss::TargetRef> twins{{0x20000000, 320, 180, 0}, {0x20000000, 640, 360, 0}};
    test::require(ss::clear_targets(0x20000000, twins).size() == 2, "every target at the base clears");

    // Missing target: created from the bound alias colour buffer only.
    test::require(ss::create_from_bound(0x20000000, 0x20000000, 0, 854, 480), "alias bound: create");
    test::require(!ss::create_from_bound(0x20000000, 0x30000000, 0, 854, 480), "other colour: no-op");
    test::require(!ss::create_from_bound(0x20000000, 0x20000000, 1, 854, 480), "slice view: no-op");
    test::require(!ss::create_from_bound(0, 0, 0, 854, 480), "nothing bound: no-op");
    test::require(!ss::create_from_bound(0x20000000, 0x20000000, 0, 0, 0), "empty surface: no-op");

    // Depth alias drop.
    const std::array<uint32_t, 2> colours{0x20000000, 0x30000000};
    test::require(ss::depth_aliases_color(true, 0x20000000, colours.data(), colours.size()),
                  "depth = colour image: dropped");
    test::require(!ss::depth_aliases_color(false, 0x20000000, colours.data(), colours.size()),
                  "word off: never dropped");
    test::require(!ss::depth_aliases_color(true, 0x50000000, colours.data(), colours.size()),
                  "separate depth: kept");
    test::require(!ss::depth_aliases_color(true, 0, colours.data(), colours.size()), "no depth");

    // PREP-DRAW key: word off = legacy key regardless of flags; word on = flags split keys.
    test::require(key_of(false, 0) == key_of(false, 1u << 0), "word off: key unchanged by flags");
    uint64_t sw = 0;
    test::require(!ss::prep_key_word(false, 1, sw), "word off: no key word");
    test::require(key_of(true, 0) != key_of(true, 1u << 0), "state toggled: different keys");
    test::require(key_of(true, 1u << 0) == key_of(true, 1u << 0), "same state: same key");

    // Census: per id, every 600 swaps, reset after a report.
    ss::Census c;
    c.add(1u << 0);
    c.add((1u << 0) | (1u << 8));
    c.add(0);
    test::require(c.lines(599).empty(), "no line inside the window");
    const auto lines = c.lines(600);
    test::require(lines.size() == 2, "two ids reported");
    test::require(lines[0] == "SPECIAL-STATE census swap=600 id=0 draws=2", "id 0 line");
    test::require(lines[1] == "SPECIAL-STATE census swap=600 id=8 draws=1", "id 8 line");
    test::require(c.lines(1200).empty(), "counts reset after the report");
    std::puts("special_state_test OK");
    return 0;
}
