#pragma once
// pmnx3 NWIIU_MOVIE_SKIP (default off): shorten a title's .mp4 movie by hiding the middle of the file from the guest.
// Where the platform has no video decoder (Switch: the H.264 HLE yields black frames) and sound is muted, the movie is pure
// waste and its guest audio decode gates the title (Color Splash: ~5 G guest instructions over ~3900 frames). The game
// keeps driving demux, timing and end of movie: reads that start at or past the cut (and before the trailing index
// bytes, where moov sits in a non-faststart file) report end of file, a read that straddles the cut is shortened.
// Value: "1" = default cut, otherwise the cut in KiB of the file (0 = off). Generic: no title name.
#include <algorithm>
#include <cstdint>
#include <cstdlib>

namespace nwii::runtime::movie_skip {

inline constexpr uint64_t kDefaultCutKiB = 1024;     // ~4 s of a 2 Mbit/s movie
inline constexpr uint64_t kTailKeep = 256 * 1024;    // trailing bytes kept readable (moov / index)

// Parse the env value; returns the cut in bytes, 0 = off.
inline uint64_t parse_cut_bytes(const char* value) {
    if (value == nullptr || value[0] == '\0') return 0;
    char* end = nullptr;
    const unsigned long long n = std::strtoull(value, &end, 10);
    if (end == value || *end != '\0') return 0;
    if (n == 0) return 0;
    if (n == 1) return kDefaultCutKiB * 1024;
    return static_cast<uint64_t>(n) * 1024;
}

inline uint64_t cut_bytes() {
    static const uint64_t v = parse_cut_bytes(std::getenv("NWIIU_MOVIE_SKIP"));
    return v;
}

// How many of `want` bytes at `position` of a `file_size`-byte movie the guest may read. Files too small for a hidden
// middle are untouched.
inline uint64_t allowed_bytes(uint64_t cut, uint64_t file_size, uint64_t position, uint64_t want) {
    if (cut == 0 || file_size <= cut + kTailKeep) return want;
    const uint64_t tail = file_size - kTailKeep;
    if (position >= tail || position + want <= cut) return want;
    if (position >= cut) return 0;
    return std::min<uint64_t>(want, cut - position);
}

}  // namespace nwii::runtime::movie_skip
