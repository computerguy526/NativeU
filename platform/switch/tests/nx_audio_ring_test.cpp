// nxbest3: audout pump ring (nx/audio_ring.h): silence on underrun (no catch-up), drop on overflow, gain.
#undef NDEBUG
#include "nx/audio_ring.h"

#include <cstdio>
#include <cstdlib>
#include <vector>

static void require(bool c, const char* m) {
    if (!c) { std::fprintf(stderr, "FAIL: %s\n", m); std::exit(1); }
}

int main() {
    using nwii::nx::audio::Ring;
    Ring r(1000);
    require(r.capacity() == 1024 && r.queued() == 0, "capacity rounds up to a power of two");
    std::vector<int16_t> in(2 * 600);
    for (size_t i = 0; i < in.size(); ++i) in[i] = static_cast<int16_t>(i + 1);
    require(r.push(in.data(), 600) == 600 && r.queued() == 600, "push");
    std::vector<int16_t> out(2 * 1024, 7);
    require(r.pop_fill(out.data(), 1024) == 600, "pop returns the real frames");
    require(out[0] == 1 && out[1199] == 1200 && out[1200] == 0 && out[2047] == 0, "missing part is silence");
    require(r.underruns() == 1 && r.silent_frames() == 424 && r.queued() == 0, "underrun counted, ring empty");
    require(r.pop_fill(out.data(), 1024) == 0 && r.silent_frames() == 1448, "no data: a whole silent buffer, no wait");
    // after an underrun the next data plays at once: no catch-up of the silent time
    require(r.push(in.data(), 2) == 2 && r.pop_fill(out.data(), 2) == 2 && out[0] == 1, "fresh data plays next");
    std::vector<int16_t> big(2 * 2000, 5);
    require(r.push(big.data(), 2000) == 1024 && r.dropped() == 2000 - 1024, "overflow drops the newest input");
    // wrap-around keeps order
    Ring w(256);
    std::vector<int16_t> a(2 * 200), b(2 * 200);
    for (int i = 0; i < 400; ++i) { a[i] = static_cast<int16_t>(i); b[i] = static_cast<int16_t>(1000 + i); }
    w.push(a.data(), 200);
    std::vector<int16_t> o(2 * 200);
    w.pop_fill(o.data(), 150);
    w.push(b.data(), 200);
    w.pop_fill(o.data(), 200);
    require(o[0] == 300 && o[99] == 399 && o[100] == 1000 && o[399] == 1299, "order across the wrap");
    Ring g(256);
    int16_t s[2] = {1000, -1000};
    g.push(s, 1);
    int16_t q[2];
    g.pop_fill(q, 1, 0.5f);
    require(q[0] == 500 && q[1] == -500, "gain");
    g.push(s, 1);
    g.pop_fill(q, 1, 0.0f);
    require(q[0] == 0 && q[1] == 0, "mute");
    std::puts("nx_audio_ring_test OK");
    return 0;
}
