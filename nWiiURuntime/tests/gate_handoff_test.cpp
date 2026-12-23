// nxgate (2026-12-23): gatehandoff::HandoffLock (runtime/gate_handoff.h), the NWIIU_GATE_HANDOFF HLE gate.
// Stress: mutual exclusion with 3-4 threads, no lost wakeup (no timeouts anywhere: a lost wakeup hangs and the
// watchdog fails the test), FIFO / starvation bound against a barging hog, condition_variable_any, try_lock.
// Run under TSan too (gate_handoff_tsan_test when the compiler supports it).
#undef NDEBUG
#include "runtime/gate_handoff.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace gh = nwii::runtime::gatehandoff;

namespace {
int g_failures = 0;
void require(bool ok, const std::string& what) {
    std::printf("%s %s\n", ok ? "ok  " : "FAIL", what.c_str());
    if (!ok) ++g_failures;
}

// Fails the process if `progress` stops moving for `limit` (a lost wakeup = every thread asleep, lock free).
struct Watchdog {
    std::atomic<uint64_t>& progress;
    std::atomic<bool> stop{false};
    std::thread t;
    Watchdog(std::atomic<uint64_t>& p, std::chrono::seconds limit, const char* what) : progress(p) {
        t = std::thread([this, limit, what] {
            uint64_t last = progress.load();
            auto since = std::chrono::steady_clock::now();
            while (!stop.load()) {
                std::this_thread::sleep_for(std::chrono::milliseconds(20));
                const uint64_t now = progress.load();
                if (now != last) {
                    last = now;
                    since = std::chrono::steady_clock::now();
                } else if (std::chrono::steady_clock::now() - since > limit) {
                    std::printf("FAIL %s: no progress for %llds (lost wakeup?) at %llu\n", what,
                                static_cast<long long>(limit.count()), static_cast<unsigned long long>(now));
                    std::fflush(stdout);
                    std::_Exit(2);
                }
            }
        });
    }
    ~Watchdog() {
        stop.store(true);
        t.join();
    }
};

void busy_ns(uint64_t ns) {
    const uint64_t t0 = gh::mono_ns();
    while (gh::mono_ns() - t0 < ns) {}
}

// Mutual exclusion: N threads x iterations of a non-atomic read-modify-write with a hold window.
void test_exclusion(uint32_t threads, uint32_t iters, gh::Config cfg, const char* what) {
    gh::HandoffLock lock(cfg);
    uint64_t counter = 0;
    std::atomic<int> inside{0};
    std::atomic<bool> overlap{false};
    std::atomic<uint64_t> progress{0};
    Watchdog dog(progress, std::chrono::seconds(20), what);
    std::vector<std::thread> ts;
    for (uint32_t t = 0; t < threads; ++t) {
        ts.emplace_back([&, t] {
            for (uint32_t i = 0; i < iters; ++i) {
                lock.lock();
                if (inside.fetch_add(1) != 0) overlap.store(true);
                const uint64_t v = counter;
                if ((i + t) % 8 == 0) busy_ns(2000);  // some holds outlast the spin budget -> blocking
                counter = v + 1;
                inside.fetch_sub(1);
                lock.unlock();
                progress.fetch_add(1, std::memory_order_relaxed);
                if (i % 16 == 0) std::this_thread::yield();
            }
        });
    }
    for (auto& t : ts) t.join();
    auto& s = lock.stats();
    std::printf("  %s: fast=%llu spun=%llu blocked=%llu handoffs=%llu wakeups=%llu lost=%llu\n", what,
                static_cast<unsigned long long>(s.fast.load()), static_cast<unsigned long long>(s.spun.load()),
                static_cast<unsigned long long>(s.blocked.load()), static_cast<unsigned long long>(s.handoffs.load()),
                static_cast<unsigned long long>(s.wakeups.load()), static_cast<unsigned long long>(s.lost.load()));
    require(counter == uint64_t{threads} * iters, std::string(what) + ": every increment exact");
    require(!overlap.load(), std::string(what) + ": never two holders");
    require(lock.blocked_waiters() == 0, std::string(what) + ": no waiter left behind");
}

// No lost wakeup: tiny spin budget, no starvation timer, no safety timeout -> every contended acquire blocks on
// the condvar with an unbounded wait. Many short rounds; a lost wakeup hangs -> watchdog exit 2.
void test_no_lost_wakeup() {
    gh::Config cfg;
    cfg.spin_ns = 200;
    cfg.starve_ns = 0;
    cfg.safety_ms = 0;
    test_exclusion(3, 40000, cfg, "no lost wakeup, 3 threads, pure blocking");
    test_exclusion(4, 20000, cfg, "no lost wakeup, 4 threads, pure blocking");
}

// Fairness: a hog re-takes the lock immediately after each release (barging); two waiters must still get it,
// within the starvation bound plus slack, and the hand-off path must have been used.
void test_fairness() {
    gh::Config cfg;
    cfg.spin_ns = 1000;
    cfg.starve_ns = 200'000;  // 200 us
    cfg.safety_ms = 0;
    gh::HandoffLock lock(cfg);
    std::atomic<bool> stop{false};
    std::atomic<uint64_t> progress{0};
    Watchdog dog(progress, std::chrono::seconds(20), "fairness");
    std::thread hog([&] {
        while (!stop.load(std::memory_order_relaxed)) {
            lock.lock();
            busy_ns(20'000);  // 20 us holds, back to back
            lock.unlock();
            progress.fetch_add(1, std::memory_order_relaxed);
        }
    });
    std::vector<uint64_t> worst(2, 0), count(2, 0);
    std::vector<std::thread> waiters;
    for (int w = 0; w < 2; ++w) {
        waiters.emplace_back([&, w] {
            const auto end = std::chrono::steady_clock::now() + std::chrono::milliseconds(600);
            while (std::chrono::steady_clock::now() < end) {
                const uint64_t t0 = gh::mono_ns();
                lock.lock();
                worst[w] = std::max(worst[w], gh::mono_ns() - t0);
                ++count[w];
                lock.unlock();
                progress.fetch_add(1, std::memory_order_relaxed);
                std::this_thread::sleep_for(std::chrono::microseconds(100));
            }
        });
    }
    for (auto& t : waiters) t.join();
    stop.store(true);
    hog.join();
    const auto& s = lock.stats();
    std::printf("  fairness: waiter acquisitions %llu / %llu, worst wait %.2f / %.2f ms, handoffs %llu\n",
                static_cast<unsigned long long>(count[0]), static_cast<unsigned long long>(count[1]),
                worst[0] / 1e6, worst[1] / 1e6, static_cast<unsigned long long>(s.handoffs.load()));
    require(count[0] > 50 && count[1] > 50, "fairness: both waiters keep acquiring against a barging hog");
    // Bound: starvation 0.2 ms + the hog's hold + the other waiter's turn; 50 ms leaves room for a loaded host.
    require(worst[0] < 50'000'000 && worst[1] < 50'000'000, "fairness: worst wait stays bounded (< 50 ms)");
}

// Blocked waiters are served in arrival (ticket) order when nobody barges.
void test_fifo_order() {
    gh::Config cfg;
    cfg.spin_ns = 100;
    cfg.starve_ns = 0;
    cfg.safety_ms = 0;
    gh::HandoffLock lock(cfg);
    lock.lock();
    std::mutex om;
    std::vector<int> order;
    std::vector<std::thread> ts;
    for (int i = 0; i < 4; ++i) {
        ts.emplace_back([&, i] {
            lock.lock();
            {
                std::lock_guard<std::mutex> g(om);
                order.push_back(i);
            }
            lock.unlock();
        });
        // wait until thread i is blocked before starting the next one
        while (lock.blocked_waiters() != static_cast<uint32_t>(i + 1)) std::this_thread::yield();
    }
    lock.unlock();
    for (auto& t : ts) t.join();
    require(order == std::vector<int>({0, 1, 2, 3}), "FIFO: blocked waiters acquire in arrival order");
}

// The starvation flag must never wedge a free lock: the head takes it even with its own flag raised.
void test_flag_never_wedges() {
    gh::Config cfg;
    cfg.spin_ns = 100;
    cfg.starve_ns = 50'000;  // 50 us: the flag goes up all the time
    cfg.safety_ms = 0;
    test_exclusion(3, 20000, cfg, "starvation flag churn");
}

void test_try_lock() {
    gh::HandoffLock lock;
    require(lock.try_lock(), "try_lock on a free lock");
    require(!lock.try_lock(), "try_lock on a held lock fails");
    lock.unlock();
    require(lock.try_lock(), "try_lock after unlock");
    lock.unlock();
}

// Lockable: condition_variable_any waits release and re-take the lock (the scheduler's sched_cv / worker_cv).
void test_condition_variable_any() {
    gh::HandoffLock lock;
    std::condition_variable_any cv;
    bool ready = false;
    int seen = 0;
    std::thread consumer([&] {
        std::unique_lock<gh::HandoffLock> g(lock);
        cv.wait(g, [&] { return ready; });
        seen = 1;
    });
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    {
        std::unique_lock<gh::HandoffLock> g(lock);
        ready = true;
    }
    cv.notify_all();
    consumer.join();
    require(seen == 1, "condition_variable_any over HandoffLock");
}

void test_config_env() {
    setenv("NWIIU_GATE_SPIN_US", "45", 1);
    setenv("NWIIU_GATE_STARVE_US", "7", 1);  // out of range -> default
    setenv("NWIIU_GATE_SAFETY_MS", "0", 1);
    const auto c = gh::config_from_env();
    require(c.spin_ns == 45'000 && c.starve_ns == 1'000'000 && c.safety_ms == 0, "env config + range check");
    unsetenv("NWIIU_GATE_SPIN_US");
    unsetenv("NWIIU_GATE_STARVE_US");
    unsetenv("NWIIU_GATE_SAFETY_MS");
    const auto d = gh::config_from_env();
    require(d.spin_ns == 30'000 && d.starve_ns == 1'000'000 && d.safety_ms == 20, "env defaults");
}
}  // namespace

int main() {
    test_try_lock();
    test_config_env();
    test_condition_variable_any();
    test_fifo_order();
    test_exclusion(3, 50000, gh::Config{}, "default config, 3 threads");
    test_no_lost_wakeup();
    test_flag_never_wedges();
    test_fairness();
    std::printf("%s (%d failure%s)\n", g_failures ? "FAILED" : "PASSED", g_failures, g_failures == 1 ? "" : "s");
    return g_failures ? 1 : 0;
}
