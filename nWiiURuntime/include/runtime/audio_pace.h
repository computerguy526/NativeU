// nxbest3 (2026-12-22): device-paced AX production (NWIIU_AUDIO_DEVICE_CLOCK=1), generic (Mac, Switch, any title).
//
// The AX frames (144 samples = 3 ms each; each one runs the guest's AX frame callbacks + the mix) used to be queued
// per swap either from the swap count (800 samples per vblank: too little when a frame is slow, too much when it
// is fast) or from elapsed wall time (NWIIU_AUDIO_WALL_CLOCK=1: up to 33 AX frames = 91 callbacks per swap once a
// frame takes 100 ms; on Switch hardware that alone cost ~11 ms of a 48 ms main-thread frame plus the mixing).
// Here the audio device is the clock, as in MK8 Deluxe (atk SoundThread fed by audren) and the "-nx" ports' fixed
// deadline pump: per swap, produce only what refills the device queue to the target, at most `cap` AX frames.
// When the game falls behind, the device plays silence for the missing part and that time is dropped: the next
// swap again fills only to the target. No catch-up storm, bounded cost per swap.
//   NWIIU_AUDIO_DEVICE_CLOCK=1        on (default off)
//   NWIIU_AUDIO_DEVICE_TARGET_MS=64   queue level to refill to (16..250)
//   NWIIU_AUDIO_DEVICE_CAP=8          AX frames per swap at most (1..64; 8 = 24 ms of audio)
// The guest's AX callbacks still run on the guest thread (the cooperative scheduler owns every guest thread); this
// paces how many are queued, the device thread itself (SDL on the Mac, the audout pump on the Switch) only plays.
#pragma once

#include <cstdint>
#include <cstdlib>

namespace nwii::runtime::audiopace {

inline constexpr uint32_t kAxFrameSamples = 144;  // per channel, 48 kHz

struct Config {
    bool on{false};
    uint32_t target_samples{64 * 48};
    uint32_t cap_frames{8};
};

inline Config parse(const char* on, const char* target_ms, const char* cap) {
    Config c;
    c.on = on != nullptr && on[0] == '1';
    if (target_ms != nullptr) {
        long ms = std::strtol(target_ms, nullptr, 10);
        ms = ms < 16 ? 16 : ms > 250 ? 250 : ms;
        c.target_samples = static_cast<uint32_t>(ms) * 48;
    }
    if (cap != nullptr) {
        long n = std::strtol(cap, nullptr, 10);
        c.cap_frames = static_cast<uint32_t>(n < 1 ? 1 : n > 64 ? 64 : n);
    }
    return c;
}

// AX frames to queue this swap, from the samples (per channel) the device still has queued.
inline uint32_t frames_to_queue(const Config& c, uint32_t queued_samples) {
    if (queued_samples >= c.target_samples) return 0;
    const uint32_t deficit = c.target_samples - queued_samples;
    const uint32_t frames = (deficit + kAxFrameSamples - 1) / kAxFrameSamples;
    return frames < c.cap_frames ? frames : c.cap_frames;
}

}  // namespace nwii::runtime::audiopace
