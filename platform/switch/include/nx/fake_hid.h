// nxinput: test-only synthetic HID source for the Switch NRO (NWIIU_NX_FAKE_HID). The shim ORs these bits into the
// libnx pad state right after padGetButtons, so the whole real input path (shim -> SDL gamepad -> pad thread ->
// bindings -> VPADRead -> game) runs exactly as with a physical pad. Ryujinx has no pad, so this is how the real path
// is proven there; on hardware leave it unset. Pure logic (no libnx), unit tested on the Mac (nx_hid_map_test).
//
// Value: comma-separated presses BUTTON:start_ms:period_ms:hold_ms (ms since the first pad poll; period 0 = once).
//   NWIIU_NX_FAKE_HID=A:20000:1200:120          A held 120 ms every 1.2 s from 20 s on
//   NWIIU_NX_FAKE_HID=A:20000:1200:120,PLUS:90000:0:200
// Buttons: A B X Y L R ZL ZR PLUS MINUS UP DOWN LEFT RIGHT LSTICK RSTICK (case-insensitive). Bad entries are skipped
// and counted in `rejected`.
#pragma once

#include "nx/hid_map.h"

#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace nwii::nx {

struct FakeHidPress {
    uint64_t bits{0};
    uint64_t start_ms{0}, period_ms{0}, hold_ms{0};
};

struct FakeHid {
    static constexpr int kMax = 16;
    FakeHidPress presses[kMax]{};
    int count{0}, rejected{0};

    static uint64_t button_bits(const char* name, size_t len) {
        static constexpr struct { const char* n; uint64_t b; } names[] = {
            {"a", hid_bit::A}, {"b", hid_bit::B}, {"x", hid_bit::X}, {"y", hid_bit::Y},
            {"l", hid_bit::L}, {"r", hid_bit::R}, {"zl", hid_bit::ZL}, {"zr", hid_bit::ZR},
            {"plus", hid_bit::Plus}, {"minus", hid_bit::Minus}, {"up", hid_bit::Up}, {"down", hid_bit::Down},
            {"left", hid_bit::Left}, {"right", hid_bit::Right}, {"lstick", hid_bit::StickL},
            {"rstick", hid_bit::StickR},
        };
        for (const auto& e : names) {
            if (std::strlen(e.n) != len) continue;
            bool eq = true;
            for (size_t i = 0; i < len && eq; ++i) {
                const char c = (name[i] >= 'A' && name[i] <= 'Z') ? char(name[i] - 'A' + 'a') : name[i];
                eq = c == e.n[i];
            }
            if (eq) return e.b;
        }
        return 0;
    }

    // Parses the whole value; returns the number of presses accepted.
    int parse(const char* v) {
        count = rejected = 0;
        if (v == nullptr) return 0;
        while (*v != '\0') {
            const char* end = v;
            while (*end != '\0' && *end != ',') ++end;
            const char* colon = v;
            while (colon < end && *colon != ':') ++colon;
            FakeHidPress p;
            p.bits = button_bits(v, size_t(colon - v));
            uint64_t nums[3]{};
            int got = 0;
            const char* s = colon;
            while (s < end && got < 3 && *s == ':') {
                char* after = nullptr;
                nums[got] = std::strtoull(s + 1, &after, 10);
                if (after == s + 1) break;
                ++got;
                s = after;
            }
            p.start_ms = nums[0];
            p.period_ms = nums[1];
            p.hold_ms = nums[2];
            const bool ok = p.bits != 0 && got == 3 && s == end && p.hold_ms > 0 &&
                            (p.period_ms == 0 || p.hold_ms < p.period_ms);
            if (ok && count < kMax) presses[count++] = p;
            else if (end != v) ++rejected;
            v = *end == ',' ? end + 1 : end;
        }
        return count;
    }

    // HID button bits held at `ms` (ms since the first pad poll).
    uint64_t buttons_at(uint64_t ms) const {
        uint64_t out = 0;
        for (int i = 0; i < count; ++i) {
            const FakeHidPress& p = presses[i];
            if (ms < p.start_ms) continue;
            const uint64_t t = ms - p.start_ms;
            const uint64_t phase = p.period_ms == 0 ? t : t % p.period_ms;
            if (phase < p.hold_ms) out |= p.bits;
        }
        return out;
    }
};

}  // namespace nwii::nx
