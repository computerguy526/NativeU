// nxm2: SDL3 core subset for NativeU on Horizon: init, one fixed 1280x720 "window", properties, hints, errors,
// time. Events, audio and gamepads are inert here (M2 = picture; pad input via libnx HID and audout come next).
#include "nx/nx_platform.h"

#include <SDL3/SDL.h>
#include <switch.h>

#include <chrono>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <thread>
#include <variant>

namespace {
std::recursive_mutex g_mutex;
thread_local char t_error[512];

struct Props {
    std::map<std::string, std::variant<Sint64, void*>> values;
};
std::map<SDL_PropertiesID, Props> g_props;
SDL_PropertiesID g_next_props = 1;
std::map<std::string, std::string> g_hints;

struct NxWindow {
    int w{1280}, h{720};
    SDL_PropertiesID props{0};
};
NxWindow g_window;

const auto g_t0 = std::chrono::steady_clock::now();
bool g_keys[SDL_SCANCODE_COUNT]{};
}  // namespace

struct SDL_AudioStream {
    int unused;
};

extern "C" {

// ---------------------------------------------------------------- init / errors / time
bool SDL_Init(SDL_InitFlags) { return true; }
bool SDL_InitSubSystem(SDL_InitFlags) { return true; }
void SDL_Quit(void) {}
void SDL_QuitSubSystem(SDL_InitFlags) {}
void SDL_CleanupTLS(void) {}

bool SDL_SetError(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(t_error, sizeof t_error, fmt, ap);
    va_end(ap);
    return false;
}
const char* SDL_GetError(void) { return t_error; }

void SDL_Log(const char* fmt, ...) {
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    nwii::nx::log("SDL: %s", buf);
}

Uint64 SDL_GetTicks(void) {
    return Uint64(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - g_t0).count());
}
Uint64 SDL_GetTicksNS(void) {
    return Uint64(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - g_t0).count());
}
void SDL_Delay(Uint32 ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }
int SDL_GetVersion(void) { return SDL_VERSION; }
void SDL_free(void* p) { std::free(p); }
size_t SDL_strlen(const char* s) { return std::strlen(s); }

const char* SDL_GetPixelFormatName(SDL_PixelFormat format) {
    switch (format) {
    case SDL_PIXELFORMAT_RGBA32: return "SDL_PIXELFORMAT_RGBA32";
    case SDL_PIXELFORMAT_BGRA32: return "SDL_PIXELFORMAT_BGRA32";
    default: return "SDL_PIXELFORMAT_UNKNOWN";
    }
}

SDL_GPUTextureFormat SDL_GetGPUTextureFormatFromPixelFormat(SDL_PixelFormat format) {
    switch (format) {
    case SDL_PIXELFORMAT_RGBA32: return SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
    case SDL_PIXELFORMAT_BGRA32: return SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM;
    default: return SDL_GPU_TEXTUREFORMAT_INVALID;
    }
}

// ---------------------------------------------------------------- properties / hints
SDL_PropertiesID SDL_CreateProperties(void) {
    std::lock_guard lock(g_mutex);
    const SDL_PropertiesID id = g_next_props++;
    g_props[id];
    return id;
}
void SDL_DestroyProperties(SDL_PropertiesID id) {
    std::lock_guard lock(g_mutex);
    g_props.erase(id);
}
bool SDL_SetNumberProperty(SDL_PropertiesID id, const char* name, Sint64 value) {
    std::lock_guard lock(g_mutex);
    g_props[id].values[name] = value;
    return true;
}
Sint64 SDL_GetNumberProperty(SDL_PropertiesID id, const char* name, Sint64 def) {
    std::lock_guard lock(g_mutex);
    auto it = g_props.find(id);
    if (it == g_props.end()) return def;
    auto v = it->second.values.find(name);
    if (v == it->second.values.end() || !std::holds_alternative<Sint64>(v->second)) return def;
    return std::get<Sint64>(v->second);
}
bool SDL_SetPointerProperty(SDL_PropertiesID id, const char* name, void* value) {
    std::lock_guard lock(g_mutex);
    g_props[id].values[name] = value;
    return true;
}
void* SDL_GetPointerProperty(SDL_PropertiesID id, const char* name, void* def) {
    std::lock_guard lock(g_mutex);
    auto it = g_props.find(id);
    if (it == g_props.end()) return def;
    auto v = it->second.values.find(name);
    if (v == it->second.values.end() || !std::holds_alternative<void*>(v->second)) return def;
    return std::get<void*>(v->second);
}

bool SDL_SetHint(const char* name, const char* value) {
    std::lock_guard lock(g_mutex);
    g_hints[name] = value ? value : "";
    return true;
}
bool SDL_SetHintWithPriority(const char* name, const char* value, SDL_HintPriority) { return SDL_SetHint(name, value); }
const char* SDL_GetHint(const char* name) {
    std::lock_guard lock(g_mutex);
    auto it = g_hints.find(name);
    return it == g_hints.end() ? nullptr : it->second.c_str();
}
bool SDL_ResetHint(const char* name) {
    std::lock_guard lock(g_mutex);
    g_hints.erase(name);
    return true;
}

// ---------------------------------------------------------------- window / display
SDL_Window* SDL_CreateWindow(const char*, int, int, SDL_WindowFlags) {
    return reinterpret_cast<SDL_Window*>(&g_window);
}
void SDL_DestroyWindow(SDL_Window*) {}
SDL_WindowFlags SDL_GetWindowFlags(SDL_Window*) { return SDL_WINDOW_INPUT_FOCUS | SDL_WINDOW_FULLSCREEN; }
SDL_WindowID SDL_GetWindowID(SDL_Window*) { return 1; }
bool SDL_GetWindowSize(SDL_Window*, int* w, int* h) {
    if (w) *w = g_window.w;
    if (h) *h = g_window.h;
    return true;
}
bool SDL_SetWindowTitle(SDL_Window*, const char*) { return true; }
bool SDL_SetWindowAlwaysOnTop(SDL_Window*, bool) { return true; }
bool SDL_SetWindowFullscreen(SDL_Window*, bool) { return true; }
bool SDL_SetWindowFullscreenMode(SDL_Window*, const SDL_DisplayMode*) { return true; }
bool SDL_SetWindowPosition(SDL_Window*, int, int) { return true; }
bool SDL_SetWindowSize(SDL_Window*, int, int) { return true; }
SDL_PropertiesID SDL_GetWindowProperties(SDL_Window*) {
    if (!g_window.props) g_window.props = SDL_CreateProperties();
    return g_window.props;
}
SDL_DisplayID* SDL_GetDisplays(int* count) {
    auto* ids = static_cast<SDL_DisplayID*>(std::calloc(2, sizeof(SDL_DisplayID)));
    ids[0] = 1;
    if (count) *count = 1;
    return ids;
}
SDL_DisplayID SDL_GetPrimaryDisplay(void) { return 1; }
bool SDL_GetDisplayUsableBounds(SDL_DisplayID, SDL_Rect* rect) {
    *rect = SDL_Rect{0, 0, 1280, 720};
    return true;
}

// ---------------------------------------------------------------- events / keyboard / mouse
bool SDL_PollEvent(SDL_Event*) { return false; }
void SDL_PumpEvents(void) {}
bool SDL_PushEvent(SDL_Event*) { return true; }
bool SDL_HasEvent(Uint32) { return false; }
bool SDL_HasEvents(Uint32, Uint32) { return false; }
SDL_Window* SDL_GetKeyboardFocus(void) { return reinterpret_cast<SDL_Window*>(&g_window); }
const bool* SDL_GetKeyboardState(int* numkeys) {
    if (numkeys) *numkeys = SDL_SCANCODE_COUNT;
    return g_keys;
}
SDL_Scancode SDL_GetScancodeFromName(const char*) { return SDL_SCANCODE_UNKNOWN; }
bool SDL_CaptureMouse(bool) { return true; }

// ---------------------------------------------------------------- audio (inert in M2)
SDL_AudioStream* SDL_OpenAudioDeviceStream(SDL_AudioDeviceID, const SDL_AudioSpec*, SDL_AudioStreamCallback, void*) {
    static SDL_AudioStream stream{};
    return &stream;
}
void SDL_DestroyAudioStream(SDL_AudioStream*) {}
bool SDL_ResumeAudioStreamDevice(SDL_AudioStream*) { return true; }
bool SDL_PutAudioStreamData(SDL_AudioStream*, const void*, int) { return true; }
int SDL_GetAudioStreamQueued(SDL_AudioStream*) { return 0; }
float SDL_GetAudioStreamGain(SDL_AudioStream*) { return 1.0f; }
bool SDL_SetAudioStreamGain(SDL_AudioStream*, float) { return true; }
bool SDL_SetAudioStreamFrequencyRatio(SDL_AudioStream*, float) { return true; }
bool SDL_SetAudioStreamGetCallback(SDL_AudioStream*, SDL_AudioStreamCallback, void*) { return true; }
const char* SDL_GetCurrentAudioDriver(void) { return "nx-null"; }

// ---------------------------------------------------------------- gamepads (none in M2)
int SDL_AddGamepadMappingsFromFile(const char*) { return 0; }
SDL_JoystickID* SDL_GetGamepads(int* count) {
    if (count) *count = 0;
    return static_cast<SDL_JoystickID*>(std::calloc(1, sizeof(SDL_JoystickID)));
}
SDL_Gamepad* SDL_OpenGamepad(SDL_JoystickID) { return nullptr; }
void SDL_CloseGamepad(SDL_Gamepad*) {}
bool SDL_GamepadConnected(SDL_Gamepad*) { return false; }
void SDL_UpdateGamepads(void) {}
Sint16 SDL_GetGamepadAxis(SDL_Gamepad*, SDL_GamepadAxis) { return 0; }
bool SDL_GetGamepadButton(SDL_Gamepad*, SDL_GamepadButton) { return false; }
SDL_GamepadAxis SDL_GetGamepadAxisFromString(const char*) { return SDL_GAMEPAD_AXIS_INVALID; }
SDL_GamepadButton SDL_GetGamepadButtonFromString(const char*) { return SDL_GAMEPAD_BUTTON_INVALID; }
const char* SDL_GetGamepadStringForAxis(SDL_GamepadAxis) { return nullptr; }
const char* SDL_GetGamepadStringForButton(SDL_GamepadButton) { return nullptr; }
const char* SDL_GetGamepadName(SDL_Gamepad*) { return "none"; }
const char* SDL_GetGamepadNameForID(SDL_JoystickID) { return "none"; }
SDL_GUID SDL_GetGamepadGUIDForID(SDL_JoystickID) { return SDL_GUID{}; }
void SDL_GUIDToString(SDL_GUID, char* out, int cb) {
    if (out && cb > 0) out[0] = '\0';
}

}  // extern "C"
