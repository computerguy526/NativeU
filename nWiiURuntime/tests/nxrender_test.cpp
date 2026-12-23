// nxrender (2026-12-23): R2b sparse uniform images (unidirect::fetch_hole, append_compact, expand_compact).
// Synthetic stage images built by unidirect::assemble: the hole must be all zero, lie inside the fetch area and
// past every bound byte; compact + expand must give back the image byte for byte.
#include "runtime/resident_geometry.h"
#include "runtime/uniform_direct.h"
#include "test_support.h"

#include <random>
#include <vector>

using namespace nwii::runtime;

static void test_hole_vs_assemble() {
    std::mt19937 rng(11);
    for (int iter = 0; iter < 3000; ++iter) {
        const size_t regs = (rng() % 2) ? 1024 : 4 * (rng() % 64);
        std::vector<uint32_t> registers(regs);
        for (auto& r : registers) r = rng();
        std::vector<Gx2UniformBlockState> blocks(1 + rng() % 8);
        for (size_t i = 0; i < blocks.size(); ++i)
            blocks[i] = {rng() % 5 != 0, uint32_t(0x1000 * (i + 1)), uint32_t(rng() % 30000)};
        std::vector<LatteUniformBlockRef> refs(rng() % 4);
        for (auto& r : refs) r = {uint32_t(rng() % blocks.size()), uint32_t(rng() % 8)};
        std::vector<uint32_t> fetch(rng() % 4);
        for (auto& f : fetch) f = rng() % (blocks.size() + 1);  // may name an unbound block id
        std::vector<uint32_t> image;
        unidirect::assemble(image, registers, blocks, refs, fetch, 0, [&](uint32_t address, std::span<uint32_t> out) {
            for (size_t i = 0; i < out.size(); ++i) out[i] = address + uint32_t(i) | 1u;  // never zero
        });
        const uint32_t min_words = (rng() % 2) ? 256 : 4;
        const auto hole = unidirect::fetch_hole(regs, refs.size(), fetch, blocks, min_words);
        // suffix like the renderer's z-mode vec4
        image.insert(image.end(), {0x3F800000u, 0u, 0u, 0u});
        if (fetch.empty()) {
            test::require(hole.words == 0, "no fetch blocks: no hole");
            continue;
        }
        if (hole.words == 0) continue;
        test::require(hole.words >= min_words, "hole at least min_words");
        test::require(hole.at % 4 == 0 && hole.words % 4 == 0, "hole on vec4 boundaries");
        const size_t fetch_start = regs + std::max<size_t>(1, refs.size()) * 4;
        test::require(hole.at >= fetch_start && hole.at + hole.words <= image.size() - 4,
                      "hole inside the fetch area, before the suffix");
        for (uint32_t i = 0; i < hole.words; ++i)
            test::require(image[hole.at + i] == 0, "every hole word is zero (past the bound bytes)");
        std::vector<uint32_t> compact{7u, 7u};  // appended after existing words
        unidirect::append_compact(compact, image, hole);
        test::require(compact.size() == 2 + image.size() - hole.words, "compact drops exactly the hole");
        std::vector<uint32_t> back;
        unidirect::expand_compact(back, std::span<const uint32_t>(compact).subspan(2), hole);
        test::require(back == image, "expand(compact(image)) == image");
    }
}

static void test_hole_cases() {
    const std::vector<uint32_t> fb{0};
    std::vector<Gx2UniformBlockState> blocks{{true, 0x1000, 64}};
    auto h = unidirect::fetch_hole(1024, 0, fb, blocks);
    test::require(h.at == 1024 + 4 + 16 && h.words == 1536 * 4 - 16, "64 bound bytes: hole after 4 vec4");
    blocks[0].size = 70;  // ragged: rounded up to whole vec4
    h = unidirect::fetch_hole(1024, 0, fb, blocks);
    test::require(h.at == 1024 + 4 + 20, "partial vec4 stays in the head");
    blocks[0].valid = false;
    h = unidirect::fetch_hole(1024, 2, fb, blocks);
    test::require(h.at == 1024 + 8 && h.words == 1536 * 4, "unbound block: whole area is the hole");
    blocks[0] = {true, 0x1000, 1536 * 16};
    test::require(unidirect::fetch_hole(1024, 0, fb, blocks).words == 0, "full block: no hole");
    blocks[0].size = 1536 * 16 - 512;
    test::require(unidirect::fetch_hole(1024, 0, fb, blocks).words == 0, "below min_words: no hole");
    const std::vector<uint32_t> two{0, 1};
    std::vector<Gx2UniformBlockState> b2{{true, 0, 768 * 16}, {true, 0, 16}};
    h = unidirect::fetch_hole(1024, 1, two, b2);
    test::require(h.at == 1024 + 4 + 768 * 4 + 4 && h.words == 768 * 4 - 4, "largest hole of two blocks");
    test::require(unidirect::parse_sparse("1") == unidirect::Sparse::Zero &&
                      unidirect::parse_sparse("2") == unidirect::Sparse::Skip &&
                      unidirect::parse_sparse(nullptr) == unidirect::Sparse::Off &&
                      unidirect::parse_sparse("0") == unidirect::Sparse::Off &&
                      unidirect::parse_sparse("12") == unidirect::Sparse::Off,
                  "parse_sparse");
    std::vector<uint32_t> out;
    const std::vector<uint32_t> img{1, 2, 3};
    unidirect::append_compact(out, img, {2, 5});  // hole past the end: stored whole
    test::require(out == img, "out-of-range hole stores the whole image");
}

// R3: the resident cache keyed by PREP-DRAW index vectors (uint32 elements): bytes are 4 per index, a hit
// is the same vector object (not equal contents), held entries are never evicted, eviction frees budget.
static void test_resident_index_cache() {
    struct Res { int id{}; explicit operator bool() const { return id != 0; } };
    ResidentGeometryCache<Res, uint32_t> cache(64 * 4, 8);
    auto a = std::make_shared<const std::vector<uint32_t>>(std::vector<uint32_t>(32, 1));
    auto a_copy = std::make_shared<const std::vector<uint32_t>>(*a);
    int created = 0;
    auto make = [&] { return Res{++created}; };
    auto e1 = cache.get(a, make);
    test::require(e1 && e1->resource.id == 1 && cache.bytes() == 128, "miss creates, 4 bytes per index");
    auto e2 = cache.get(a, make);
    test::require(e2 == e1 && created == 1 && cache.stats.hits == 1, "same vector object: hit");
    auto e3 = cache.get(a_copy, make);
    test::require(e3 && e3 != e1 && created == 2, "equal contents, other object: own entry");
    auto big = std::make_shared<const std::vector<uint32_t>>(std::vector<uint32_t>(40, 2));
    test::require(!cache.get(big, make), "over budget while every entry is held: bypass");
    e1.reset(); e2.reset();
    test::require(!cache.get(big, make), "one unheld entry is not enough room: bypass");
    e3.reset();
    auto e4 = cache.get(big, make);
    test::require(e4 && cache.stats.evictions == 2 && cache.bytes() == 160, "unheld entries evicted for room");
    e4.reset();
    auto e5 = cache.get(a, make);
    test::require(e5 && e5->resource.id != 1, "evicted vector re-created on its next use");
    auto empty = std::make_shared<const std::vector<uint32_t>>();
    test::require(!cache.get(empty, make), "empty index vector never resident");
    test::require(!cache.get(nullptr, make), "no owner: no entry");
}

int main() {
    test_resident_index_cache();
    test_hole_cases();
    test_hole_vs_assemble();
    return 0;
}
