// nxdrawpkt (2026-12-24): persistent draw packets, NWIIU_NX_DRAW_PACKET=1|verify (default off; nxslow "fableRBR"
// lever B). `profile` is the nxrbr0 counter mode (rbr_profile.h, guest side).
//
// A draw site is {recording, command index} of a display-list replay (rec_id never reused: a new recording, a guest
// copy and a save-state load all name the entry again). The guest thread publishes the site of the command it is
// replaying in `t_site`; WiiURenderer::live_record copies it into the queued command. The render thread keeps one
// packet per site (this table, render thread only) holding inline caches of lookups gpu_draw repeats per draw. Each
// cache ("slot") carries its own validity (the inputs it depends on, compared every draw, plus the epochs of the
// renderer caches it points into); a slot that misses runs today's path and refills. Immediate draws (site 0) never
// use a packet.
#pragma once
#include <cstddef>
#include <array>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nwii::runtime::drawpkt {

enum class Mode : uint8_t { off, fast, verify };

// "1" = fast, "verify" = both paths, compared per slot; anything else (incl. "profile") = off here.
inline Mode parse_mode(const char* v) {
    if (v == nullptr) return Mode::off;
    const std::string_view s(v);
    if (s == "1") return Mode::fast;
    if (s == "verify") return Mode::verify;
    return Mode::off;
}
inline const char* mode_name(Mode m) { return m == Mode::fast ? "fast" : m == Mode::verify ? "verify" : "off"; }

struct Site {
    uint64_t rec_id{};  // 0 = not inside a display-list replay
    uint32_t index{};   // command index in the recording
    bool stable{};      // the replay took the DL_MEMO skip (payload bytes = last complete replay)
    // Table key; 0 = no site. 40 bits of recording, 24 of index (a recording above 16 M commands aliases, the
    // slots compare their own inputs, so an alias only costs a miss).
    uint64_t key() const { return rec_id == 0 ? 0 : (rec_id << 24) | (index & 0xFFFFFFu); }
};

// Guest thread: the command being replayed (set by Gx2Runtime::replay_display_list, restored after a nested call).
inline thread_local Site t_site{};

// Open-addressed table, key = Site::key(), render thread only. At `cap` entries the next new key sweeps out entries
// not used in the last 2 swaps (all of them if that frees nothing).
template <class Payload>
class Table {
public:
    struct Entry {
        uint64_t key{};
        uint64_t swap{};
        Payload p{};
    };
    void configure(size_t cap) {
        cap_ = cap < 16 ? 16 : cap;
        size_t n = 1;
        while (n < cap_ * 2) n <<= 1;
        slots_.clear();
        slots_.resize(n);
        count_ = 0;
    }
    bool on() const { return !slots_.empty(); }
    // The entry of `key`, claimed (default payload, fresh = true) when absent. Valid until the next call.
    Entry* find_or_claim(uint64_t key, uint64_t swap, bool& fresh) {
        fresh = false;
        if (key == 0 || slots_.empty()) return nullptr;
        for (int round = 0; round < 2; ++round) {
            const size_t mask = slots_.size() - 1;
            size_t i = mix(key) & mask;
            for (;;) {
                Entry& e = slots_[i];
                if (e.key == key) {
                    e.swap = swap;
                    return &e;
                }
                if (e.key == 0) break;
                i = (i + 1) & mask;
            }
            if (count_ < cap_) {
                slots_[i].key = key;
                slots_[i].swap = swap;
                slots_[i].p = Payload{};
                ++count_;
                fresh = true;
                return &slots_[i];
            }
            sweep(swap);
        }
        return nullptr;  // unreachable: a sweep always frees a slot
    }
    void clear() {
        for (auto& e : slots_) e = Entry{};
        count_ = 0;
    }
    size_t size() const { return count_; }
    size_t capacity() const { return cap_; }
    uint64_t sweeps() const { return sweeps_; }

private:
    static size_t mix(uint64_t k) {
        k ^= k >> 33;
        k *= 0xff51afd7ed558ccdull;
        k ^= k >> 33;
        return static_cast<size_t>(k);
    }
    void sweep(uint64_t swap) {
        ++sweeps_;
        std::vector<Entry> old;
        old.swap(slots_);
        slots_.resize(old.size());
        count_ = 0;
        const size_t mask = slots_.size() - 1;
        for (auto& e : old) {
            if (e.key == 0 || e.swap + 2 < swap) continue;
            size_t i = mix(e.key) & mask;
            while (slots_[i].key != 0) i = (i + 1) & mask;
            slots_[i] = std::move(e);
            ++count_;
        }
        if (count_ >= cap_) clear();
    }
    std::vector<Entry> slots_;
    size_t cap_{};
    size_t count_{};
    uint64_t sweeps_{};
};

// Per-slot counters; `miss_*` by reason. checked / bad = verify mode (a hit whose fresh result differs).
struct SlotStats {
    uint64_t lookups{}, hit{};
    uint64_t miss_new{};    // no stored result for this site
    uint64_t miss_key{};    // the slot's state inputs differ (addresses, descriptor bytes, cube mask)
    uint64_t miss_epoch{};  // a renderer cache it points into changed
    uint64_t miss_check{};  // generation / byte check of the guest data failed
    uint64_t uncache{};     // today's path gave a result the slot does not keep (async skip, render target, ...)
    uint64_t checked{}, bad{};
};

struct Stats {
    uint64_t draws{}, site{};
    SlotStats shader, tex, geom, pipe;
    uint64_t bad_logged{};
};

// Line every 300 swaps (counters per frame since the last line; `bad` is cumulative).
inline std::string report(const Stats& now, const Stats& last, uint64_t swap, double frames, size_t packets,
                          size_t cap, uint64_t sweeps) {
    const double f = frames > 0 ? frames : 1;
    const auto d = [](uint64_t a, uint64_t b) { return static_cast<double>(a - b); };
    char text[1280];
    const auto slot = [&](const SlotStats& n, const SlotStats& l, const char* name, char* out, size_t size) {
        const double look = d(n.lookups, l.lookups);
        std::snprintf(out, size,
                      "%s look/f=%.1f hit/f=%.1f hit%%=%.1f miss/f(new=%.1f key=%.1f epoch=%.1f check=%.1f) "
                      "uncache/f=%.1f checked=%llu bad=%llu",
                      name, look / f, d(n.hit, l.hit) / f, look > 0 ? 100.0 * d(n.hit, l.hit) / look : 0.0,
                      d(n.miss_new, l.miss_new) / f, d(n.miss_key, l.miss_key) / f,
                      d(n.miss_epoch, l.miss_epoch) / f, d(n.miss_check, l.miss_check) / f,
                      d(n.uncache, l.uncache) / f, static_cast<unsigned long long>(n.checked),
                      static_cast<unsigned long long>(n.bad));
    };
    char s1[256], s2[256], s3[256], s4[256];
    slot(now.shader, last.shader, "shader", s1, sizeof s1);
    slot(now.tex, last.tex, "tex", s2, sizeof s2);
    slot(now.geom, last.geom, "geom", s3, sizeof s3);
    slot(now.pipe, last.pipe, "pipe", s4, sizeof s4);
    std::snprintf(text, sizeof text,
                  "pkt: swap=%llu draws/f=%.1f site/f=%.1f | %s | %s | %s | %s | packets=%zu/%zu sweeps=%llu\n",
                  static_cast<unsigned long long>(swap), d(now.draws, last.draws) / f,
                  d(now.site, last.site) / f, s1, s2, s3, s4, packets, cap, static_cast<unsigned long long>(sweeps));
    return text;
}

// A std::map that counts the calls that add a key (emplace / try_emplace / insert / operator[] on a new key) and
// the erasures. The packet slots read the counters as cache epochs: a slot filled while no key of some kind
// existed stays valid until a key is added (erasures cannot create one).
template <class Base>
class CountedMap : public Base {
public:
    using Base::Base;
    using typename Base::key_type;
    template <class... A>
    auto emplace(A&&... a) {
        auto r = Base::emplace(std::forward<A>(a)...);
        inserts_ += r.second;
        return r;
    }
    template <class... A>
    auto try_emplace(A&&... a) {
        auto r = Base::try_emplace(std::forward<A>(a)...);
        inserts_ += r.second;
        return r;
    }
    auto insert(const typename Base::value_type& v) {
        auto r = Base::insert(v);
        inserts_ += r.second;
        return r;
    }
    auto insert(typename Base::value_type&& v) {
        auto r = Base::insert(std::move(v));
        inserts_ += r.second;
        return r;
    }
    template <class K>
    auto& operator[](K&& k) {
        const size_t n = Base::size();
        auto& r = Base::operator[](std::forward<K>(k));
        inserts_ += Base::size() != n;
        return r;
    }
    template <class... A>
    auto erase(A&&... a) {
        ++erases_;
        return Base::erase(std::forward<A>(a)...);
    }
    void clear() {
        ++erases_;
        ++inserts_;  // a cleared map is refilled from scratch: treat as new keys too
        Base::clear();
    }
    uint64_t inserts() const { return inserts_; }
    uint64_t erases() const { return erases_; }

private:
    uint64_t inserts_{};
    uint64_t erases_{};
};

// ---- slot 2, textures ---------------------------------------------------------------------------------------------
// The static-upload outcome of a texture lookup, per (site, stage slot). The renderer side (WiiURenderer::
// pkt_texture) supplies R:
//   const uint8_t* desc_bytes(uint32_t d)       effective descriptor bytes (kTexDescBytes), null = no single source
//   const uint8_t* sampler_bytes(uint32_t a)    the 8 sampler bytes, null = no single source
//   bool need_sampler(uint32_t a)               the lookup reads the sampler (RT_MIP)
//   uint64_t tex_epoch()                        sum of the insert / erase counters the outcome depends on
//   uint32_t depth_image()                      this draw's depth attachment image
//   bool image_shared(uint32_t image)           a target / surface-cache entry / depth target names the image
//   uint32_t image_of(const Value&)
//   Texture slow(uint32_t d, uint32_t sampler, Probe& probe)   today's lookup; fills probe on the static outcome
//   Texture hit(Entry& e)                       the fast result: LRU stamp, content refresh, source
//   void mismatch(uint32_t d, uint32_t slot, bool texture)
//   bool same(const Texture&, const Texture&)
inline constexpr uint32_t kTexDescBytes = 0x9C;

template <class Texture, class Key, class Value, class Src>
struct TexEntry {
    uint32_t slot{};
    bool valid{};
    uint32_t descriptor{}, sampler{};
    std::array<uint8_t, kTexDescBytes> desc{};
    std::array<uint8_t, 8> samp{};
    Key key{};
    Value value{};
    Texture* tex{};
    Src src{};
    uint64_t epoch{}, stamp{};
};
template <class Texture, class Key, class Value, class Src>
struct TexProbe {
    bool ok{};
    Texture* tex{};
    Key key{};
    Value value{};
    Src src{};
};
// Negative controls of draw_packet_test only: each bit drops one rule.
enum : uint32_t { kTexFaultDesc = 1, kTexFaultEpoch = 2, kTexFaultShared = 4, kTexFaultTorn = 8, kTexFaultDim = 16 };

template <class R, class Entry, class Probe>
auto tex_slot(R& r, std::vector<Entry>& list, uint32_t slot, uint32_t d, uint32_t sampler, SlotStats& st,
              bool verify, uint32_t faults = 0) {
    ++st.lookups;
    Entry* e = nullptr;
    for (auto& t : list)
        if (t.slot == slot) e = &t;
    const bool need_sampler = r.need_sampler(sampler);
    const uint8_t* desc = r.desc_bytes(d);
    const uint8_t* samp = need_sampler ? r.sampler_bytes(sampler) : nullptr;
    bool hit = false;
    if (e == nullptr || !e->valid) ++st.miss_new;
    else if (e->descriptor != d || e->sampler != sampler || desc == nullptr ||
             (!(faults & kTexFaultDesc) && std::memcmp(desc, e->desc.data(), kTexDescBytes) != 0) ||
             (need_sampler && (samp == nullptr || std::memcmp(samp, e->samp.data(), 8) != 0)) ||
             r.depth_image() == r.image_of(e->value))
        ++st.miss_key;
    else if (!(faults & kTexFaultEpoch) && e->epoch != r.tex_epoch()) ++st.miss_epoch;
    else hit = true;
    if (hit) {
        ++st.hit;
        if (!verify) return r.hit(*e);
        ++st.checked;
        const auto src = e->src;
        Probe probe;
        const auto fresh = r.slow(d, sampler, probe);
        // after the slow path: it refreshed the stored object in place if it is the same one (the epoch rules out
        // an erase of it in between)
        const bool same_texture = r.same(fresh, *e->tex);
        if (!same_texture || r.last_src() != src) {
            ++st.bad;
            r.mismatch(d, slot, !same_texture);
            for (auto& t : list)
                if (t.slot == slot) t.valid = false;
        }
        return fresh;
    }
    // Miss: today's path, then refill. The bytes are taken before and compared after (a live descriptor the guest
    // rewrote meanwhile is not stored).
    std::array<uint8_t, kTexDescBytes> before{};
    std::array<uint8_t, 8> samp_before{};
    if (desc != nullptr) std::memcpy(before.data(), desc, kTexDescBytes);
    if (samp != nullptr) std::memcpy(samp_before.data(), samp, 8);
    Probe probe;
    const auto result = r.slow(d, sampler, probe);
    if (e == nullptr) {
        list.push_back({});
        e = &list.back();
        e->slot = slot;
    }
    e->valid = false;
    const uint8_t* desc_after = r.desc_bytes(d);
    const uint8_t* samp_after = need_sampler ? r.sampler_bytes(sampler) : nullptr;
    const uint32_t dim = uint32_t{before[0]} << 24 | uint32_t{before[1]} << 16 | uint32_t{before[2]} << 8 | before[3];
    const bool torn = desc_after == nullptr || std::memcmp(desc_after, before.data(), kTexDescBytes) != 0 ||
                      (need_sampler && (samp_after == nullptr || std::memcmp(samp_after, samp_before.data(), 8) != 0));
    if (!probe.ok || desc == nullptr || (need_sampler && samp == nullptr) || (torn && !(faults & kTexFaultTorn)) ||
        (dim != 1u && !(faults & kTexFaultDim)) || r.depth_image() == r.image_of(probe.value) ||
        (!(faults & kTexFaultShared) && r.image_shared(r.image_of(probe.value)))) {
        ++st.uncache;
        return result;
    }
    e->valid = true;
    e->descriptor = d;
    e->sampler = sampler;
    e->desc = before;
    e->samp = samp_before;
    e->key = probe.key;
    e->value = probe.value;
    e->tex = probe.tex;
    e->src = probe.src;
    e->epoch = r.tex_epoch();
    e->stamp = r.swap();
    return result;
}

// ---- slot 3, geometry -------------------------------------------------------------------------------------------
// The PREP-DRAW lookup of a draw (gx2_prep_draw.h): content key (index digest + key words), blacklist test, table
// probe and the record's span check, per site. The renderer side (WiiURenderer::pkt_geom) supplies R:
//   bool mode()                                       generation rule usable for spans (NX_GEN span kind, fast,
//                                                     no verify); else the slot only counts (uncache)
//   bool image(std::vector<uint64_t>& out, GeomSpan& index)
//                                                     every key input except the index bytes (key words, attribute
//                                                     buffers, texture descriptor words, translation, flags) and the
//                                                     index span; false = a shape the slot does not keep
//   uint32_t range_gen(uint32_t a, uint32_t n)       write generation of guest bytes
//   uint32_t gen_epoch()                              generation clock at this command's capture (~0u = read now)
//   uint64_t epoch()                                  prep table erasures + blacklist changes
//   Result slow(GeomProbe& probe)                     today's lookup; probe.ok when it found a built record whose
//                                                     spans are current (probe.spans = their guest ranges, false
//                                                     when one has no generation range)
//   bool alive(const Entry& e)                        the stored table entry still holds the stored record (built,
//                                                     same serial)
//   Result hit(Entry& e)                              the fast result (table last-use + hit counters, as a probe)
//   Result stored(const Entry& e)                     the same result without those side effects (verify)
//   bool same(const Result&, const Result&)
//   void mismatch(const char* what)
// Why a hit equals today's result: equal inputs + equal index bytes give the same digest; the blacklist did not
// change, so the digest is still allowed; no table erase happened, so the probe finds the same entry (its node is
// stable in the unordered_map); the entry still holds the record built then (serial); and every span the record
// was checked against has the same write generation, known for this command, so prep_spans_current would hold
// (the same rule StreamCache::span_signature uses). Index bytes use the same generation rule.
struct GeomSpan {
    uint32_t addr{}, size{}, gen{};
};
template <class TEntry>
struct GeomProbe {
    bool ok{};
    TEntry* entry{};
    uint64_t serial{};
    bool spans_ok{};
    std::vector<GeomSpan> spans;  // addr / size (gen filled by geom_slot)
};
template <class TEntry>
struct GeomEntry {
    bool valid{};
    std::vector<uint64_t> image;
    GeomSpan index{};
    std::vector<GeomSpan> spans;
    TEntry* entry{};
    uint64_t serial{};
    uint64_t epoch{};
};
// Negative controls of draw_packet_test only: each bit drops one rule.
enum : uint32_t {
    kGeomFaultImage = 1,   // image not compared
    kGeomFaultIndex = 2,   // index generation not compared
    kGeomFaultSpans = 4,   // span generations not compared
    kGeomFaultEpoch = 8,   // table / blacklist epoch not compared
    kGeomFaultAlive = 16,  // record serial not compared
    kGeomFaultKnown = 32,  // gen <= command epoch not required
    kGeomFaultTorn = 64,   // inputs not re-read after the slow path
};

template <class R>
bool geom_span_current(R& r, const GeomSpan& s, uint32_t epoch, uint32_t faults, uint32_t rule) {
    if (s.size == 0) return true;
    if (faults & rule) return true;
    const uint32_t gen = r.range_gen(s.addr, s.size);
    return gen == s.gen && (gen <= epoch || (faults & kGeomFaultKnown));
}

template <class R, class TEntry>
auto geom_slot(R& r, GeomEntry<TEntry>& e, std::vector<uint64_t>& scratch, SlotStats& st, bool verify,
               uint32_t faults = 0) {
    ++st.lookups;
    if (!r.mode()) {
        ++st.uncache;
        GeomProbe<TEntry> probe;
        return r.slow(probe);
    }
    scratch.clear();
    GeomSpan index{};
    const bool shape = r.image(scratch, index);
    const uint32_t epoch = r.gen_epoch();
    bool hit = false;
    if (!e.valid) ++st.miss_new;
    else if (!shape || index.addr != e.index.addr || index.size != e.index.size ||
             (!(faults & kGeomFaultImage) && scratch != e.image))
        ++st.miss_key;
    else if ((!(faults & kGeomFaultEpoch) && e.epoch != r.epoch()) || (!(faults & kGeomFaultAlive) && !r.alive(e)))
        ++st.miss_epoch;
    else {
        hit = geom_span_current(r, e.index, epoch, faults, kGeomFaultIndex);
        for (size_t i = 0; hit && i < e.spans.size(); ++i)
            hit = geom_span_current(r, e.spans[i], epoch, faults, kGeomFaultSpans);
        if (!hit) ++st.miss_check;
    }
    if (hit) {
        ++st.hit;
        if (!verify) return r.hit(e);
        ++st.checked;
        GeomProbe<TEntry> probe;
        const auto fresh = r.slow(probe);
        if (!r.same(fresh, r.stored(e))) {
            ++st.bad;
            r.mismatch("record");
            e.valid = false;
        }
        return fresh;
    }
    // Miss: today's path, then refill. Generations are read before (the index bytes the key hashed) and the
    // inputs again after: a guest write in between (live descriptor) or a moved generation is not stored.
    e.valid = false;
    if (shape && index.size != 0) index.gen = r.range_gen(index.addr, index.size);
    GeomProbe<TEntry> probe;
    const auto result = r.slow(probe);
    if (!shape || !probe.ok || !probe.spans_ok) {
        ++st.uncache;
        return result;
    }
    if (!(faults & kGeomFaultTorn)) {
        std::vector<uint64_t> after;
        GeomSpan index_after{};
        if (!r.image(after, index_after) || after != scratch || index_after.addr != index.addr ||
            index_after.size != index.size ||
            (index.size != 0 && r.range_gen(index.addr, index.size) != index.gen)) {
            ++st.uncache;
            return result;
        }
    }
    if (index.size != 0 && index.gen > epoch && !(faults & kGeomFaultKnown)) {
        ++st.uncache;
        return result;
    }
    for (auto& s : probe.spans) {
        s.gen = r.range_gen(s.addr, s.size);
        // known for this command: no write after its capture (a later write has a generation above the epoch),
        // so the bytes the slow path checked are the ones at this generation
        if (s.gen > epoch && !(faults & kGeomFaultKnown)) {
            ++st.uncache;
            return result;
        }
    }
    e.valid = true;
    e.image.swap(scratch);
    e.index = index;
    e.spans = std::move(probe.spans);
    e.entry = probe.entry;
    e.serial = probe.serial;
    e.epoch = r.epoch();
    return result;
}

// ---- slot 4, pipeline (raster / blend / depth state) -------------------------------------------------------------
// The graphics pipeline WiiUGpu::graphics_pipeline returns for the draw's full pipeline key (shader hash, blend
// word, target formats, raster key = depth / stencil / cull / colour mask / alpha-off, MRT masks and blend words,
// depth bias), per site. The pipeline map only ever gains entries (emplace, never erased or replaced while the
// device lives), so a pipeline once returned for a key is what every later lookup of that key returns: hit = the
// whole key equal. Saves the pipeline mutex and the std::map walk over 7-tuple keys. A null result (async
// compile pending, retry back-off) is never kept.
template <class Key, class Pipe>
struct PipeEntry {
    bool valid{};
    Key key{};
    Pipe* pipe{};
};
enum : uint32_t { kPipeFaultKey = 1 };  // draw_packet_test only: key not compared

template <class Key, class Pipe, class Full, class Used, class Mismatch>
Pipe* pipe_slot(PipeEntry<Key, Pipe>& e, const Key& key, SlotStats& st, bool verify, Full&& full, Used&& used,
                Mismatch&& mismatch, uint32_t faults = 0) {
    ++st.lookups;
    bool hit = false;
    if (!e.valid) ++st.miss_new;
    else if (!(faults & kPipeFaultKey) && !(e.key == key)) ++st.miss_key;
    else hit = true;
    if (hit) {
        ++st.hit;
        if (!verify) {
            used();
            return e.pipe;
        }
        ++st.checked;
        Pipe* fresh = full();
        if (fresh != e.pipe) {
            ++st.bad;
            mismatch();
            e.valid = false;
        }
        return fresh;
    }
    Pipe* p = full();
    if (p == nullptr) {
        ++st.uncache;
        e.valid = false;
        return p;
    }
    e.valid = true;
    e.key = key;
    e.pipe = p;
    return p;
}

}  // namespace nwii::runtime::drawpkt
