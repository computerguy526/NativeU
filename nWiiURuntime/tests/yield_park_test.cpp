// lock60 NWIIU_YIELD_PARK policy tests (synthetic poll loops, no Machine).

#include "runtime/yield_park.h"

#include <cstdio>
#include <cstdlib>

using nwii::runtime::YieldPark;

namespace {
int failures = 0;
void check(bool ok, const char* what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

constexpr uint32_t kWorker = 0x14753FA8, kMain = 0x01000000, kOther = 0x01002000;
constexpr uint32_t kQueue = 0x102FE81C, kUnrelated = 0x10300000, kLr = 0x02C30E94;

// One empty poll iteration: lock queue, unlock, yield after `ins` instructions.
bool poll(YieldPark& park, uint64_t& ins, uint64_t step = 60, uint32_t lr = kLr) {
    park.on_lock(kWorker, kQueue);
    park.on_unlock(kWorker, kQueue);
    ins += step;
    return park.on_yield(kWorker, lr, ins);
}

void parks_after_streak() {
    YieldPark park({4, 1000, 100});
    uint64_t ins = 0;
    int parked_at = -1;
    for (int i = 0; i < 10 && parked_at < 0; ++i) {
        if (poll(park, ins)) parked_at = i;
    }
    // first yield only seeds the record; 4 more empty polls park
    check(parked_at == 4, "empty poll loop parks after the streak");
    check(park.parked(kWorker), "worker marked parked");
    check(park.stats().parks == 1, "one park counted");
}

void work_resets_streak() {
    YieldPark park({4, 1000, 100});
    uint64_t ins = 0;
    bool any = false;
    for (int i = 0; i < 40; ++i) {
        // every third poll finds a job: a long slice
        any |= poll(park, ins, i % 3 == 2 ? 5000 : 60);
    }
    check(!any, "a loop that keeps finding work never parks");
}

void other_lr_resets_streak() {
    YieldPark park({4, 1000, 100});
    uint64_t ins = 0;
    bool any = false;
    for (int i = 0; i < 40; ++i) any |= poll(park, ins, 60, i % 2 ? kLr : kLr + 0x40);
    check(!any, "yields from alternating call sites never park");
}

void producer_unlock_wakes() {
    YieldPark park({2, 1000, 100});
    uint64_t ins = 0;
    while (!poll(park, ins)) {}
    check(park.on_unlock(kMain, kUnrelated).empty(), "unrelated mutex does not wake");
    check(park.parked(kWorker), "still parked after unrelated unlock");
    const auto woken = park.on_unlock(kMain, kQueue);
    check(woken.size() == 1 && woken[0] == kWorker, "producer unlocking the polled mutex wakes the poller");
    check(!park.parked(kWorker), "woken thread no longer parked");
    check(park.stats().early_wakes == 1, "early wake counted");
    check(park.on_unlock(kOther, kQueue).empty(), "second unlock wakes nobody");
}

void self_unlock_does_not_wake() {
    YieldPark park({2, 1000, 100});
    uint64_t ins = 0;
    while (!poll(park, ins)) {}
    check(park.on_unlock(kWorker, kQueue).empty(), "own unlock does not wake");
}

void many_mutexes_never_park() {
    YieldPark park({2, 100000, 100});
    uint64_t ins = 0;
    bool any = false;
    for (int i = 0; i < 20; ++i) {
        for (uint32_t m = 0; m < 6; ++m) park.on_lock(kWorker, kQueue + 0x40 * m);
        ins += 60;
        any |= park.on_yield(kWorker, kLr, ins);
    }
    check(!any, "a thread touching more than 4 mutexes per poll never parks");
}

void timeout_wake_restarts_streak() {
    YieldPark park({3, 1000, 100});
    uint64_t ins = 0;
    while (!poll(park, ins)) {}
    // the timeout woke it (scheduler side); next yield clears parked, streak restarts
    check(!poll(park, ins), "first yield after a timeout wake does not re-park");
    check(!park.parked(kWorker), "parked flag cleared by running");
    int more = 0;
    while (!poll(park, ins)) ++more;
    check(more == 1, "re-parks after a full streak (3 yields) again");
}

void threads_are_independent() {
    YieldPark park({2, 1000, 100});
    uint64_t a = 0, b = 0;
    bool main_parked = false;
    for (int i = 0; i < 10; ++i) {
        poll(park, a);
        b += 20000;  // main thread: long slices
        main_parked |= park.on_yield(kMain, 0x02BBF810, b);
    }
    check(!main_parked, "busy main thread never parks");
    check(park.parked(kWorker) || park.stats().parks > 0, "worker parks independently");
}
}  // namespace

int main() {
    parks_after_streak();
    work_resets_streak();
    other_lr_resets_streak();
    producer_unlock_wakes();
    self_unlock_does_not_wake();
    many_mutexes_never_park();
    timeout_wake_restarts_streak();
    threads_are_independent();
    if (failures != 0) return EXIT_FAILURE;
    std::puts("yield_park_test: ok");
    return EXIT_SUCCESS;
}
