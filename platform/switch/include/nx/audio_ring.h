#pragma once
// nxbest3 (2026-12-22): single-producer / single-consumer ring of stereo s16 frames between the runtime (producer:
// SDL_PutAudioStreamData on the render/guest side) and the audout pump thread (consumer). Pure, unit tested
// (tests/nx_audio_ring_test.cpp). The pump never waits for data: a short ring is played out with silence and the
// missing time is dropped (no catch-up later); a full ring drops the newest input (bounded latency).

#include <atomic>
#include <cstdint>
#include <cstring>
#include <vector>

namespace nwii::nx::audio {

class Ring {
public:
    explicit Ring(uint32_t frames) : data_(static_cast<size_t>(round_up(frames)) * 2, 0), mask_(round_up(frames) - 1) {}
    uint32_t capacity() const { return mask_ + 1; }
    uint32_t queued() const {
        return static_cast<uint32_t>(head_.load(std::memory_order_acquire) - tail_.load(std::memory_order_acquire));
    }
    // Producer: copies up to `frames` stereo frames, returns how many fit.
    uint32_t push(const int16_t* src, uint32_t frames) {
        const uint64_t head = head_.load(std::memory_order_relaxed);
        const uint64_t tail = tail_.load(std::memory_order_acquire);
        const uint32_t room = capacity() - static_cast<uint32_t>(head - tail);
        const uint32_t n = frames < room ? frames : room;
        for (uint32_t i = 0; i < n; ++i) {
            const size_t at = static_cast<size_t>((head + i) & mask_) * 2;
            data_[at] = src[i * 2];
            data_[at + 1] = src[i * 2 + 1];
        }
        head_.store(head + n, std::memory_order_release);
        dropped_ += frames - n;
        return n;
    }
    // Consumer: fills `frames` stereo frames, the part the ring cannot give with silence. `gain` scales (0..1).
    // Returns the real frames.
    uint32_t pop_fill(int16_t* out, uint32_t frames, float gain = 1.0f) {
        const uint64_t tail = tail_.load(std::memory_order_relaxed);
        const uint64_t head = head_.load(std::memory_order_acquire);
        const uint32_t have = static_cast<uint32_t>(head - tail);
        const uint32_t n = frames < have ? frames : have;
        for (uint32_t i = 0; i < n; ++i) {
            const size_t at = static_cast<size_t>((tail + i) & mask_) * 2;
            out[i * 2] = scale(data_[at], gain);
            out[i * 2 + 1] = scale(data_[at + 1], gain);
        }
        std::memset(out + static_cast<size_t>(n) * 2, 0, static_cast<size_t>(frames - n) * 4);
        tail_.store(tail + n, std::memory_order_release);
        if (n < frames) {
            ++underruns_;
            silent_frames_ += frames - n;
        }
        return n;
    }
    uint64_t underruns() const { return underruns_; }
    uint64_t silent_frames() const { return silent_frames_; }
    uint64_t dropped() const { return dropped_; }

private:
    static uint32_t round_up(uint32_t n) {
        uint32_t p = 256;
        while (p < n) p <<= 1;
        return p;
    }
    static int16_t scale(int16_t v, float gain) {
        if (gain >= 1.0f) return v;
        if (gain <= 0.0f) return 0;
        return static_cast<int16_t>(static_cast<float>(v) * gain);
    }
    std::vector<int16_t> data_;
    uint32_t mask_;
    std::atomic<uint64_t> head_{0}, tail_{0};
    uint64_t underruns_{}, silent_frames_{};  // consumer only
    uint64_t dropped_{};                      // producer only
};

}  // namespace nwii::nx::audio
