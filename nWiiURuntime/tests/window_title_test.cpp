#include "runtime/cafe_title_locale.h"
#include "runtime/window_title.h"

#include <cstdio>
#include <string>

namespace {
int failures = 0;
void check(const std::string& got, const std::string& want) {
    if (got == want) return;
    std::fprintf(stderr, "FAIL got '%s' want '%s'\n", got.c_str(), want.c_str());
    ++failures;
}
} // namespace

int main() {
    namespace wt = nwii::runtime::wintitle;
    using nwii::runtime::cafe_game_name;

    // name from metadata
    check(cafe_game_name("<menu><shortname_en type=\"string\">Yoshi&apos;s Woolly World"
                         "</shortname_en></menu>"), "Yoshi's Woolly World");
    check(cafe_game_name("<menu><shortname_en></shortname_en>"
                         "<longname_en>Two\nLines &amp; More </longname_en></menu>"),
          "Two Lines & More");
    check(cafe_game_name("<menu/>"), "");
    check(cafe_game_name(""), "");

    // env unset, name known / unknown
    check(wt::base(nullptr, "Yoshi's Woolly World"), "NativeU | Yoshi's Woolly World");
    check(wt::base(nullptr, ""), "NativeU");
    // env set wins, name known / unknown
    check(wt::base("Mine", "Yoshi's Woolly World"), "Mine");
    check(wt::base("Mine", ""), "Mine");

    check(wt::line("NativeU | Game", 59.9, 6315),
          "NativeU | Game | 59.9 fps | 16.7 ms | swap 6315");
    check(wt::line("NativeU", 0.0, 0), "NativeU | 0.0 fps | 0.0 ms | swap 0");
    // savestate suffix
    check(wt::line("NativeU", 30.0, 7, "SAVED slot1"),
          "NativeU | 30.0 fps | 33.3 ms | swap 7 | SAVED slot1");

    wt::set_game_name("Recorded");
    check(wt::game_name(), "Recorded");

    if (failures == 0) std::puts("window_title_test OK");
    return failures == 0 ? 0 : 1;
}
