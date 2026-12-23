#pragma once

#include "runtime/state_archive.h"

#include <array>
#include <cstdint>
#include <vector>

namespace nwii::runtime {
class CafeRuntime;
class ExecutionImage;
class GuestMemory;

struct ProcUiCallbackRegistration {
    uint32_t callback{};
    uint32_t param{};
    uint32_t priority{};

    bool operator==(const ProcUiCallbackRegistration&) const = default;
};

// WUT ProcUICallbackType: ACQUIRE..HOME_BUTTON_DENIED (0..5).
inline constexpr uint32_t kProcUiCallbackTypeCount = 6;

struct ProcUiState {
    bool running{};
    uint32_t save_callback{};
    uint32_t save_callback_arg{};
    std::array<std::vector<ProcUiCallbackRegistration>,
               kProcUiCallbackTypeCount>
        callbacks{};
    uint32_t mem1_storage{};
    uint32_t mem1_bytes{};
    NWII_STATE_FIELDS(running, save_callback, save_callback_arg, callbacks, mem1_storage, mem1_bytes)

    bool operator==(const ProcUiState&) const = default;
};

class CafeProcUi {
public:
    // nustate (savestate.h).
    void state_io(state::Archive& nwii_ar) { nwii_ar.fields(state_); }
    explicit CafeProcUi(ExecutionImage& image);
    CafeProcUi(const CafeProcUi&) = delete;
    CafeProcUi& operator=(const CafeProcUi&) = delete;
    CafeProcUi(CafeProcUi&&) = delete;
    CafeProcUi& operator=(CafeProcUi&&) = delete;

    void register_handlers(CafeRuntime& runtime);
    const ProcUiState& state() const { return state_; }

private:
    GuestMemory& memory_;
    ProcUiState state_;
};
} // namespace nwii::runtime
