#pragma once
// nxslice (2026-12-24): fewer slice ends / scheduler rounds per frame on the parallel scheduler (default off).
//
// nxprobes rig data (best17, Yoshi level): 965 slice ends per frame, each an unwind to the executor + a scheduler
// round under the big gate (~10 us, fablemain). Of them ~290 are synchronous callback steps (MP task / default-heap
// hook / module entry returning through OSExitThread, or starting) and 164 OSWaitRendezvous, where the same guest
// thread nearly always goes on.
//
// Word NWIIU_NX_SYNC_CB_INLINE (default 0 = today's code):
//   1  a synchronous callback step (OSExitThread back from a sync callback; MPRunTasksFromTaskQ / default-heap
//      alloc / free hook starting one) does not end the slice when the scheduler round would pick the same thread
//      on the same core again: Machine::continue_inline runs that round's steps in place (accounting, budget /
//      pause check, sleepers, alarms) and a side-effect-free copy of its pick, then the thread goes on (HleAction::
//      resume) without leaving the executor.
//   2  1 + the same for the return from a borrowed callback (AX stage / alarm / FS, when no further callback
//      would begin) and for the OSWaitRendezvous call that completes the rendezvous.
// Word NWIIU_NX_RENDEZVOUS_SPIN=<us> (default 0, max 200): an OSWaitRendezvous that does not complete blocks as
//   before, then, when every missing core is served by another host worker that is inside a slice, drops the gate
//   and polls for up to <us> for the release; released in time + the round would pick it again = goes on in place.
//
// Why the guest sees the same order (proof sketch, tests: slice_inline_test):
//   * The decision is made under the big gate, where the round would make it. The round is not atomic with the
//     handler either (the gate is free between the import's leave() and the worker's lock()), so deciding inside
//     the handler is one of the interleavings the scheduler already allows.
//   * continue_inline mirrors the round exactly: the slice's instruction delta goes to the guest clock and the run
//     budget first (a reached budget or a pause / terminal ends the slice as before), then wake_elapsed_sleepers
//     and fire_due_alarms (idempotent, so a refused inline repeats them harmlessly), then the pick in the worker's
//     core rotation order (next_core) with select_for_core's own code in dry mode. The thread goes on only if that
//     pick is this thread on this core and no queued callback would be begun (begin_callback has side effects and,
//     with NWIIU_CB_UNGATED, a job that must run off the gate first). Priorities, FIFO among equal priorities, the
//     pinned-core rule, the starve guard and NWIIU_CALLBACK_RUN_TO_RETURN all come from that same code.
//   * One deviation, conservative: the slice keeps its old instruction endpoint (the round would grant a fresh
//     quantum), so the thread meets its next budget end sooner: more pre-emption points, never fewer.
//   * Spin: the waiter is registered (block_current) before the gate is dropped, so release_rendezvous commits it
//     exactly as a parked waiter (no generation slip if the guest re-inits the rendezvous); it is not pickable by
//     another worker meanwhile (host.active holds it). The spin holds no lock (gate, GX2, AX, ctl).
//   * Savestate: workers only park at the top of a round; an inline continuation or spin is inside a slice, as any
//     import is. A spin delays a park by at most <us>.
// Counters (sliceprobe armed: NWIIU_SCHED_PHASE=1 + NWIIU_NX_LOCK_CENSUS=1) on the nxgate: line:
//   " inline=sync:<n/f>,cb:<n/f>,rdv:<n/f>,refused:<n/f>,spin:<ok>/<timeout>/<skip>"
//
// nxsyncdirect (2026-12-24): word NWIIU_NX_SYNC_DIRECT=1 (default 0 = today's code, any SYNC_CB_INLINE level).
//   nxcensus20 rig census (best20, Yoshi level): ~350 synchronous callback steps per frame (MP tasks: MPRunTasksFromTaskQ
//   runs each task as a module-entry batch that returns through OSExitThread) still cost a slice end + round (~150/f)
//   or an in-place round (~200/f inlined); level 1/2 refused ~300/f, because an equal-priority peer or the other Cafe
//   core of the same worker wins the FIFO / rotation at every task boundary.
//   On the console MPRunTasksFromTaskQ is a plain call loop on the calling thread: a task boundary is not a scheduling
//   point. With the word, a sync step (task / default-heap hook / module entry starting or returning) goes on in the
//   same slice with no round at all (no enqueue, no wake-up, no pick), exactly like guest code that called the task
//   function itself, unless
//     * a queued callback waits for a context (pending_callbacks_), or
//     * a ready thread of strictly higher priority (lower number) may run on this Cafe core (pick_for_core's
//       eligibility: affinity, pinned core, pinned-core slot, not active on another worker).
//   Then today's path runs unchanged (inline level 1/2 or the slice end). Deviations, all bounded by the slice's old
//   instruction endpoint (the quantum): equal-priority peers, the other Cafe core of a shared worker, sleepers,
//   alarms and the starve guard are served at the next round instead of at the task boundary, as for any guest code.
//   Counters (sliceprobe armed): " sdirect=<n/f>,fallback:<n/f>" on the nxgate: line.
//
// nxrdvdirect (2026-12-24): word NWIIU_NX_RDV_DIRECT=1 (default 0 = today's code, any other slice word).
//   nxcensus20 rig census (best20, Yoshi level): 127 OSWaitRendezvous slice ends per frame (+ 73 spin skips): the three
//   core-main threads meet ~43x/f and host worker 0 serves Cafe cores 0 + 2, so a waiter that blocks always needs
//   its worker for the missing core's thread. Each such end = executor unwind, gate drop, gate re-take (contended),
//   post / requeue / ctl steps and a full round before the next thread runs.
//   With the word the OSWaitRendezvous handler, already under the gate, does that round itself and hands the worker
//   straight to the picked thread:
//     * not complete (the waiter is registered by block_current, after a refused / skipped spin): the round's steps
//       in place (Machine::round_prelude: slice delta to the guest clock and the run budget, stop for pause / budget
//       / terminal, thread-dump request, sleepers, alarms) and the dry pick (pick_for_core) in the worker's core
//       rotation. A thread picked, no callback begun: it becomes this worker's current thread (running, active,
//       fresh slice start) and the handler returns reschedule; the worker skips the gate and the round and runs
//       the picked thread's slice (Machine::t_handoff_).
//     * complete and released: the releaser is requeued as the round would requeue it, then the same pick: itself
//       on its core = goes on in place (resume, as SYNC_CB_INLINE=2); another thread = the hand-off.
//     * refused (nothing ready, a callback would begin, pause / budget / terminal, diagnostic slice timers on):
//       today's path, the worker's round decides.
//   Same guest-visible order: the pick is the round's own code with the round's inputs (the round would have
//   cleared active[worker] for this thread and booked the same instruction delta), the rotation advances once as
//   in the round, starve grants are counted as in the round, and a pick that begins a callback is left to the round
//   (its CB_UNGATED job must run off the gate before the slice). Deciding inside the handler is one of the
//   interleavings the round already allows (the gate is free between the handler's leave() and the round's lock()).
//   Workers still park only at the top of a round: a hand-off is refused once pause / budget / terminal is set, so
//   a save state never sees a worker mid hand-off. A hand-off slice gets a fresh quantum, exactly as from the round.
//   Counters (sliceprobe armed): " rdvdirect=handoff:<n/f>,resume:<n/f>,refused:<n/f>" on the nxgate: line.

#include <array>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>

namespace nwii::runtime::sliceinline {

inline int level_from(const char* word) {
    if (word == nullptr || word[0] == '\0') return 0;
    const int v = std::atoi(word);
    return v < 0 ? 0 : v > 2 ? 2 : v;
}
inline int direct_from(const char* word) {
    if (word == nullptr || word[0] == '\0') return 0;
    return std::atoi(word) > 0 ? 1 : 0;
}
inline uint32_t spin_from(const char* word) {
    if (word == nullptr || word[0] == '\0') return 0;
    const long v = std::atol(word);
    return v <= 0 ? 0u : v > 200 ? 200u : static_cast<uint32_t>(v);
}
// Read on first use. Tests may assign before a run.
inline int& level() {
    static int v = level_from(std::getenv("NWIIU_NX_SYNC_CB_INLINE"));
    return v;
}
// nxsyncdirect NWIIU_NX_SYNC_DIRECT (read on first use; tests may assign).
inline int& direct() {
    static int v = direct_from(std::getenv("NWIIU_NX_SYNC_DIRECT"));
    return v;
}
// nxrdvdirect NWIIU_NX_RDV_DIRECT (read on first use; tests may assign).
inline int& rdv_direct() {
    static int v = direct_from(std::getenv("NWIIU_NX_RDV_DIRECT"));
    return v;
}
inline uint32_t& spin_us() {
    static uint32_t v = spin_from(std::getenv("NWIIU_NX_RENDEZVOUS_SPIN"));
    return v;
}

// NWIIU_NX_QUANTUM=<guest instructions> (Switch main loop; default = the caller's kSchedulerQuantum, 10000): the
// parallel scheduler's slice length. budget ends were 256/f on the rig (best17). Clamped to 2500..200000: a slice
// bounds alarm / callback pick latency per worker (200000 instr ~ 1.6 ms at the measured ~8 ns per guest instr,
// below one 3 ms AX frame). Equal-priority round robin coarsens with it; priorities and blocking are unchanged.
inline uint64_t quantum_from(const char* word, uint64_t fallback) {
    if (word == nullptr || word[0] == '\0') return fallback;
    const long long v = std::atoll(word);
    if (v <= 0) return fallback;
    return v < 2500 ? 2500u : v > 200000 ? 200000u : static_cast<uint64_t>(v);
}

enum Kind : uint32_t { kSync, kCallback, kRendezvous, kKinds };
struct Counters {
    std::array<std::atomic<uint64_t>, kKinds> inlined{};
    std::atomic<uint64_t> refused{}, spin_ok{}, spin_timeout{}, spin_skip{};
    std::atomic<uint64_t> direct{}, direct_fallback{};  // nxsyncdirect
    std::atomic<uint64_t> rdv_handoff{}, rdv_resume{}, rdv_refused{};  // nxrdvdirect
};
inline Counters& counters() {
    static Counters c;
    return c;
}
// Bumped (under the gate) by every release_rendezvous that woke a waiter: what a spinning waiter polls.
inline std::atomic<uint64_t>& release_seq() {
    static std::atomic<uint64_t> s{0};
    return s;
}
// Test hook (negative control): continue_inline ignores the pick and always goes on.
inline std::atomic<bool>& ignore_pick_for_test() {
    static std::atomic<bool> v{false};
    return v;
}

// Test hook (TSan negative control): the spin polls the thread's scheduler state without the gate (a data race).
inline std::atomic<bool>& spin_state_unlocked_for_test() {
    static std::atomic<bool> v{false};
    return v;
}

inline std::string take_line(uint64_t frames) {
    auto& c = counters();
    const double f = frames == 0 ? 1.0 : static_cast<double>(frames);
    char buf[200];
    std::snprintf(buf, sizeof buf, " inline=sync:%.1f,cb:%.1f,rdv:%.1f,refused:%.1f,spin:%.1f/%.1f/%.1f",
                  c.inlined[kSync].exchange(0) / f, c.inlined[kCallback].exchange(0) / f,
                  c.inlined[kRendezvous].exchange(0) / f, c.refused.exchange(0) / f, c.spin_ok.exchange(0) / f,
                  c.spin_timeout.exchange(0) / f, c.spin_skip.exchange(0) / f);
    return buf;
}

// nxsyncdirect: " sdirect=<n/f>,fallback:<n/f>" (printed when the word is on).
inline std::string take_direct_line(uint64_t frames) {
    auto& c = counters();
    const double f = frames == 0 ? 1.0 : static_cast<double>(frames);
    char buf[80];
    std::snprintf(buf, sizeof buf, " sdirect=%.1f,fallback:%.1f", c.direct.exchange(0) / f,
                  c.direct_fallback.exchange(0) / f);
    return buf;
}

// Test hook (negative control): the direct path ignores ready higher-priority threads.
inline std::atomic<bool>& direct_ignore_priority_for_test() {
    static std::atomic<bool> v{false};
    return v;
}

// nxrdvdirect: " rdvdirect=handoff:<n/f>,resume:<n/f>,refused:<n/f>" (printed when the word is on).
inline std::string take_rdv_line(uint64_t frames) {
    auto& c = counters();
    const double f = frames == 0 ? 1.0 : static_cast<double>(frames);
    char buf[100];
    std::snprintf(buf, sizeof buf, " rdvdirect=handoff:%.1f,resume:%.1f,refused:%.1f", c.rdv_handoff.exchange(0) / f,
                  c.rdv_resume.exchange(0) / f, c.rdv_refused.exchange(0) / f);
    return buf;
}

// Test hook (negative control): the hand-off pick ignores the worker's core rotation (always starts at its first
// core).
inline std::atomic<bool>& rdv_ignore_rotation_for_test() {
    static std::atomic<bool> v{false};
    return v;
}

}  // namespace nwii::runtime::sliceinline
