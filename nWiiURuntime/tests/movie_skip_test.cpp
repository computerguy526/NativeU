// pmnx3: NWIIU_MOVIE_SKIP read window (synthetic sizes).
#include "runtime/movie_skip.h"
#include "test_support.h"

namespace ms = nwii::runtime::movie_skip;

int main() {
    test::require(ms::parse_cut_bytes(nullptr) == 0, "unset = off");
    test::require(ms::parse_cut_bytes("") == 0, "empty = off");
    test::require(ms::parse_cut_bytes("0") == 0, "0 = off");
    test::require(ms::parse_cut_bytes("abc") == 0, "junk = off");
    test::require(ms::parse_cut_bytes("1") == 1024u * 1024u, "1 = default cut");
    test::require(ms::parse_cut_bytes("512") == 512u * 1024u, "KiB value");
    const uint64_t cut = 1000, size = 10'000'000;
    test::require(ms::allowed_bytes(0, size, 5000, 64) == 64, "off: untouched");
    test::require(ms::allowed_bytes(cut, size, 0, 500) == 500, "before the cut: full");
    test::require(ms::allowed_bytes(cut, size, 900, 500) == 100, "straddle: shortened to the cut");
    test::require(ms::allowed_bytes(cut, size, 1000, 500) == 0, "at the cut: EOF");
    test::require(ms::allowed_bytes(cut, size, 5'000'000, 65536) == 0, "middle: EOF");
    test::require(ms::allowed_bytes(cut, size, size - ms::kTailKeep, 4096) == 4096, "tail (index) readable");
    test::require(ms::allowed_bytes(cut, size, size - 65536, 65536) == 65536, "last block readable");
    test::require(ms::allowed_bytes(cut, 1000 + ms::kTailKeep, 5000, 64) == 64, "small file untouched");
    return 0;
}
