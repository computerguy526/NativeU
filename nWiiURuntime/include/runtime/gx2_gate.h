#pragma once
// nxgate (2026-12-23) NWIIU_GX2_GATE=own (default off): GX2 state setters of the GX2 thread skip the big HLE gate.
//
// With parallel guest cores every HLE call takes the one gate (machine_host_threads.cpp). Yoshi's main thread makes
// most of its 13-17 k imports per frame into GX2, and each one queues behind whatever the Cafe 0+2 worker (sound,
// poller, job threads) holds. GX2 state is touched by GX2 handlers, by Gx2Runtime::on_guest_copy (memcpy family,
// any thread) and at the run boundary (workers parked). So a second, GX2-only lock (the "GX2 lock") is enough to
// keep GX2 state consistent for handlers that touch nothing else:
//
//   kind own    reviewed setters below: write Gx2Runtime bind state / the per-core display-list recorder and read
//               guest memory; never block, reschedule, notify the renderer / SDL main thread, touch scheduler,
//               coreinit, AX or the memory map. The owner thread takes ONLY the GX2 lock for them.
//   kind gx2    every other gx2 import: big gate, then the GX2 lock (draws notify the renderer, DrawDone waits,
//               swaps run work on the SDL main thread, display lists replay ...).
//   on_guest_copy: GX2 lock inside the big gate (it reads the bind state and edits the recorded-list table).
//
// Lock order: big gate -> GX2 lock. Code that holds only the GX2 lock never takes the big gate (own handlers
// never call back into HLE). The GX2 lock is re-entrant per thread through t_held (a gx2 handler that copies
// guest memory reaches on_guest_copy while holding it).
//
// Owner thread: the first guest thread that makes an own-kind call. An own-kind call from any other guest thread
// takes the big gate + GX2 lock (safe, just slower) and is logged once ("nxgate: GX2 setter from a second
// thread"). Words: off by default; refused (logged) without the import cache (NWIIU_GX2_LEAN import bit), since
// the kind is cached per import slot.
// Kept out of executor.h / machine.h: those are in the header closure of the generated shards.

#include <atomic>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string_view>

namespace nwii::runtime::gx2gate {

enum Kind : uint8_t { kNone = 0, kGx2 = 1, kOwn = 2, kOwnDraw = 3 };

// NWIIU_GX2_GATE=draw (second tier, opt-in): also draws, display-list calls and clears of the owner thread take
// only the GX2 lock, and only with the live render thread (render_live: their renderer event runs on the calling
// thread, never on the SDL main thread). hw37: the main thread's draw capture (replay_display_list,
// scan_index_range, snapshot, memmove) is 19-28 ms of its ~70 ms/f gate hold, which starves the core-2 worker.
// Their handlers touch Gx2Runtime + the renderer's guest-side capture state (owner thread only) and guest memory;
// Begin/EndDisplayList (pin the Cafe core), DrawDone / swaps / waits stay kGx2.
inline constexpr std::string_view kDrawTier[] = {
    "GX2DrawEx", "GX2DrawIndexedEx", "GX2DrawIndexedEx2", "GX2CallDisplayList", "GX2DirectCallDisplayList",
    "GX2ClearColor", "GX2ClearBuffersEx", "GX2ClearDepthStencilEx",
};

// NWIIU_SAMPLER_VALUE maps guest memory on the first sampler bind: samplers stay kGx2 with it on.
inline bool sampler_value_word() {
    const char* v = std::getenv("NWIIU_SAMPLER_VALUE");
    return v != nullptr && v[0] != '\0' && !(v[0] == '0' && v[1] == '\0');
}

// Tests: symbols with this prefix in module gx2 count as own setters (synthetic handlers; real names are taken).
inline constexpr std::string_view kTestOwnPrefix = "NXGATE_TEST_OWN";

inline Kind classify(std::string_view module, std::string_view symbol, bool sampler_value = false) {
    if (module != "gx2") return kNone;
    if (symbol.starts_with(kTestOwnPrefix)) return kOwn;
    static constexpr std::string_view kOwnSetters[] = {
        // uniforms / blocks (state_.uniforms, *_uniform_blocks)
        "GX2SetVertexUniformReg", "GX2SetPixelUniformReg", "GX2SetVertexUniformBlock", "GX2SetPixelUniformBlock",
        "GX2SetGeometryUniformBlock",
        // textures, attribute buffers, shaders (bind_* helpers: validate_range + one state word)
        "GX2SetPixelTexture", "GX2SetVertexTexture", "GX2SetAttribBuffer", "GX2SetVertexShader", "GX2SetPixelShader",
        "GX2SetFetchShader", "GX2SetShaderModeEx",
        // fixed-function register setters (state_ words only)
        "GX2SetColorControl", "GX2SetColorControlReg", "GX2SetBlendControl", "GX2SetBlendControlReg",
        "GX2SetBlendConstantColor", "GX2SetBlendConstantColorReg", "GX2SetDepthStencilControl",
        "GX2SetDepthStencilControlReg", "GX2SetStencilMask", "GX2SetStencilMaskReg", "GX2SetPolygonControl",
        "GX2SetPolygonControlReg", "GX2SetPolygonOffset", "GX2SetPolygonOffsetReg", "GX2SetCullOnlyControl",
        "GX2SetDepthOnlyControl", "GX2SetAlphaTest", "GX2SetAlphaTestReg", "GX2SetAlphaToMask",
        "GX2SetTargetChannelMasks", "GX2SetTargetChannelMasksReg", "GX2SetScissor", "GX2SetScissorReg",
        "GX2SetViewport", "GX2SetViewportReg", "GX2SetRasterizerClipControl", "GX2SetRasterizerClipControlEx",
        "GX2SetPrimitiveRestartIndex", "GX2SetPointLimits",
    };
    for (const auto s : kOwnSetters)
        if (s == symbol) return kOwn;
    if (!sampler_value && symbol == "GX2SetPixelSampler") return kOwn;
    for (const auto s : kDrawTier)
        if (s == symbol) return kOwnDraw;
    return kGx2;
}

// -1 = follow NWIIU_GX2_GATE, 0 = off, 1 = own (tests).
inline std::atomic<int>& override_storage() {
    static std::atomic<int> v{-1};
    return v;
}
inline void set_override(int mode) { override_storage().store(mode, std::memory_order_relaxed); }
// 0 = off, 1 = own (setters), 2 = draw (setters + kDrawTier). Override: -1 = follow NWIIU_GX2_GATE.
inline int word_level() {
    const int forced = override_storage().load(std::memory_order_relaxed);
    if (forced >= 0) return forced;
    static const int level = [] {
        const char* v = std::getenv("NWIIU_GX2_GATE");
        if (v == nullptr) return 0;
        if (std::strcmp(v, "own") == 0) return 1;
        if (std::strcmp(v, "draw") == 0) return 2;
        return 0;
    }();
    return level;
}
inline bool word_on() { return word_level() != 0; }

// Set by the executor right before HleGate::enter() (the import's cached kind and pc); consumed by enter().
extern thread_local uint8_t t_kind;
extern thread_local uint32_t t_pc;

// The GX2 lock for code outside the gate path (Gx2Runtime::on_guest_copy). No-op when the word is off or the
// calling thread already holds it.
void lock_for_copy();
void unlock_for_copy();
// nxL3 (draw tier): a handler that entered on the GX2 lock only (owner thread, own/draw kind) and finds out it
// needs the big gate after all (GX2CallDisplayList of a list that holds gated commands) trades up: GX2 lock
// released, big gate taken, GX2 lock taken again (lock order big -> GX2). The handler must not have touched GX2
// state yet and must look its inputs up again afterwards. Returns true when the trade happened; false = the
// thread already holds the big gate (or no gate is in use).
bool escalate_to_big();
// tests only: the trade-up refused (negative control of gx2_gate_draw_test).
inline std::atomic<bool>& escalation_disabled_for_test() {
    static std::atomic<bool> v{false};
    return v;
}

struct CopyGuard {
    bool taken;
    CopyGuard();
    ~CopyGuard();
    CopyGuard(const CopyGuard&) = delete;
    CopyGuard& operator=(const CopyGuard&) = delete;
};

}  // namespace nwii::runtime::gx2gate
