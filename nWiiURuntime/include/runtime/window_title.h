#pragma once

#include <cstdio>
#include <mutex>
#include <string>
#include <string_view>

// "NativeU | <Game Name> | <fps> fps | <ms> ms | swap N". The game name is the
// title's own meta/meta.xml short name; NWIIU_WINDOW_TITLE replaces
// "NativeU | <Game Name>" as a whole.
namespace nwii::runtime::wintitle {

// meta.xml text -> one display line: the predefined XML entities decoded,
// line breaks and runs of blanks collapsed (long names wrap onto two lines).
inline std::string clean_name(std::string_view text) {
    constexpr std::pair<std::string_view, char> entities[] = {
        {"&amp;", '&'}, {"&apos;", '\''}, {"&quot;", '"'}, {"&lt;", '<'}, {"&gt;", '>'}};
    std::string out;
    bool blank = false;
    for (size_t i = 0; i < text.size();) {
        char c = text[i];
        size_t used = 1;
        for (const auto& [entity, value] : entities) {
            if (text.substr(i).starts_with(entity)) {
                c = value;
                used = entity.size();
                break;
            }
        }
        i += used;
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
            blank = !out.empty();
            continue;
        }
        if (blank) out += ' ';
        blank = false;
        out += c;
    }
    return out;
}

// override_title: NWIIU_WINDOW_TITLE or nullptr. name may be empty (unknown).
inline std::string base(const char* override_title, std::string_view name) {
    if (override_title != nullptr) return override_title;
    std::string out = "NativeU";
    if (!name.empty()) out.append(" | ").append(name);
    return out;
}

// status: an optional suffix (savestate messages); empty = none.
inline std::string line(std::string_view base_title, double fps, unsigned swap,
                        std::string_view status = {}) {
    char numbers[96];
    std::snprintf(numbers, sizeof numbers, " | %.1f fps | %.1f ms | swap %u", fps,
                  fps > 0 ? 1000.0 / fps : 0.0, swap);
    std::string out{base_title};
    out += numbers;
    if (!status.empty()) out.append(" | ").append(status);
    return out;
}

// Recorded by the filesystem layer, read by the renderer.
inline std::mutex name_mutex;
inline std::string recorded_name;

inline void set_game_name(std::string name) {
    std::lock_guard lock(name_mutex);
    recorded_name = std::move(name);
}

inline std::string game_name() {
    std::lock_guard lock(name_mutex);
    return recorded_name;
}

} // namespace nwii::runtime::wintitle
