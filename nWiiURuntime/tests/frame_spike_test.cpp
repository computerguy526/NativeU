// yoshismooth: frame spike log tags + summary (synthetic samples).
#include "runtime/frame_spike.h"
#include "test_support.h"

namespace fs = nwii::runtime::framespike;

int main() {
    test::require(fs::parse_enabled("1") && !fs::parse_enabled("0") && !fs::parse_enabled(nullptr) && !fs::parse_enabled(""),
                  "enable parse");
    test::require(fs::parse_ms(nullptr, 20) == 20 && fs::parse_ms("33", 20) == 33 && fs::parse_ms("x", 20) == 20 &&
                      fs::parse_ms("0", 20) == 20,
                  "threshold parse");
    fs::Sample a, b;
    test::require(fs::tags(a, b) == "none", "no change = unexplained");
    b.async_skipped = 3; b.pipelines = 1; b.tex_late = 2; b.holds = 1;
    test::require(fs::tags(a, b) == "async_skip,pipe_new,tex_late,held", "tags in fixed order");
    fs::Sample c = b; c.tex_adopt_ns += 3'000'000; c.audio_underruns = 1; c.live_pipeline = 1;
    test::require(fs::tags(b, c) == "pipe_in_frame,tex_upload,audio", "upload cost and audio");

    fs::Log off;
    test::require(off.step(1, 100.0, a).empty(), "off logs nothing");
    fs::Log log(true, 20);
    test::require(log.step(1, 100.0, a).empty(), "first sample only primes");
    test::require(log.step(2, 16.7, a).empty(), "fast frame silent");
    const std::string s = log.step(3, 45.0, b);
    test::require(s.find("SPIKE swap=3 ms=45.0 cause=async_skip") == 0, "spike line");
    std::string last;
    for (uint64_t i = 4; i < 4 + fs::kSummarySwaps; ++i) {
        const std::string r = log.step(i, 16.0, b);
        if (!r.empty()) last = r;
    }
    test::require(last.find("SPIKE-SUMMARY") != std::string::npos && last.find("spikes=1 ") != std::string::npos &&
                      last.find("async_skip=1") != std::string::npos,
                  "summary after the window: " + last);
    // breakdown: render-thread bound, guest-wait bound, guest bound, idle
    fs::Sample p0, q;
    q.rt_busy_ns = 30'000'000; q.guest_wait_ns = 5'000'000;
    test::require(std::string(fs::dominant(33.4, p0, q)) == "rt", "rt dominant");
    q = p0; q.rt_busy_ns = 5'000'000; q.guest_wait_ns = 20'000'000;
    test::require(std::string(fs::dominant(33.4, p0, q)) == "gwait", "gwait dominant");
    q = p0; q.rt_busy_ns = 4'000'000; q.guest_wait_ns = 2'000'000;
    test::require(std::string(fs::dominant(33.4, p0, q)) == "guest", "guest dominant");
    q = p0; q.pace_ns = 25'000'000;
    test::require(std::string(fs::dominant(33.4, p0, q)) == "idle", "mostly sleeping = idle");
    fs::Log l2(true, 20);
    l2.step(1, 16.0, p0);
    q = p0; q.rt_busy_ns = 30'000'000; q.cmds = 7;
    const std::string s2 = l2.step(2, 33.4, q);
    test::require(s2.find("rt=30.0") != std::string::npos && s2.find("cmds=7") != std::string::npos &&
                      s2.find("dom=rt") != std::string::npos, "breakdown fields: " + s2);
    return 0;
}
