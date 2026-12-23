#pragma once

// nustate (2026-12-21): one binary archive for save states. The same code path
// writes and reads: every object lists its fields once in a
// `template <class A> void state_io(A& ar)` member (NWII_STATE_FIELDS below) or
// a `void state_io(state::Archive&)` member, and `Archive::io` walks them.
// Trivially copyable types without a state_io member are copied as raw bytes
// (a state only loads into the build that wrote it, see savestate.h, so the
// layout is identical); containers, strings, optionals and smart pointers are
// walked element by element. Raw pointers are refused at compile time: host
// pointers never go into a state.

#include <array>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <deque>
#include <filesystem>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace nwii::runtime::state {

struct StateError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

template <class T, template <class...> class Tmpl>
inline constexpr bool is_spec_v = false;
template <template <class...> class Tmpl, class... A>
inline constexpr bool is_spec_v<Tmpl<A...>, Tmpl> = true;

template <class T>
inline constexpr bool is_std_array_v = false;
template <class T, size_t N>
inline constexpr bool is_std_array_v<std::array<T, N>> = true;

template <class T>
inline constexpr bool is_atomic_v = false;
template <class T>
inline constexpr bool is_atomic_v<std::atomic<T>> = true;

template <class T>
concept RawCopyable = std::is_trivially_copyable_v<T> && !std::is_pointer_v<T> &&
                      !std::is_member_pointer_v<T> && !is_atomic_v<T>;

class Archive {
public:
    // Writer.
    Archive() = default;
    // Reader over `bytes` (owned).
    explicit Archive(std::vector<uint8_t> bytes) : buf_(std::move(bytes)), loading_(true) {}

    bool loading() const { return loading_; }
    bool saving() const { return !loading_; }
    std::vector<uint8_t>& buffer() { return buf_; }
    const std::vector<uint8_t>& buffer() const { return buf_; }
    size_t position() const { return pos_; }
    bool at_end() const { return pos_ == buf_.size(); }

    void bytes(void* data, size_t n) {
        if (n == 0) return;
        if (loading_) {
            if (n > buf_.size() - pos_) throw StateError("state archive truncated");
            std::memcpy(data, buf_.data() + pos_, n);
            pos_ += n;
        } else {
            const auto* p = static_cast<const uint8_t*>(data);
            buf_.insert(buf_.end(), p, p + n);
        }
    }

    // Reader: step over n bytes (they stay readable through buffer()).
    void skip(size_t n) {
        if (n > buf_.size() - pos_) throw StateError("state archive truncated");
        pos_ += n;
    }

    // Element count of a container (written / read, bounded by the bytes left
    // so a corrupt count cannot ask for terabytes).
    uint64_t count(uint64_t n) {
        io_raw(n);
        // Every element takes at least one byte in the archive.
        if (loading_ && n > buf_.size() - pos_)
            throw StateError("state archive: implausible element count");
        return n;
    }

    // A named section marker: a reader stops with a clear error when the
    // writer's sections were different (another build, a corrupt file).
    void section(std::string_view name) {
        std::string tag(name);
        io(tag);
        if (loading_ && tag != name)
            throw StateError("state archive: expected section '" + std::string(name) +
                             "', found '" + tag.substr(0, 40) + "'");
    }

    template <class... T>
    void fields(T&... values) {
        (io(values), ...);
    }

    template <class T>
    void io(T& v) {
        using U = std::remove_cv_t<T>;
        if constexpr (requires(U& u, Archive& a) { u.state_io(a); }) {
            v.state_io(*this);
        } else if constexpr (requires(U& u, Archive& a) { state_io(a, u); }) {
            // A free state_io(Archive&, T&) found by ADL (types whose header
            // must not change, e.g. the generated-shard closure).
            state_io(*this, v);
        } else if constexpr (std::is_same_v<U, std::string>) {
            uint64_t n = count(v.size());
            if (loading_) {
                if (n > buf_.size() - pos_) throw StateError("state archive truncated");
                v.assign(reinterpret_cast<const char*>(buf_.data() + pos_), n);
                pos_ += n;
            } else {
                bytes(v.data(), n);
            }
        } else if constexpr (std::is_same_v<U, std::filesystem::path>) {
            std::string s = v.generic_string();
            io(s);
            if (loading_) v = std::filesystem::path(s);
        } else if constexpr (is_atomic_v<U>) {
            auto value = v.load(std::memory_order_relaxed);
            io(value);
            if (loading_) v.store(value, std::memory_order_relaxed);
        } else if constexpr (is_spec_v<U, std::vector>) {
            io_vector(v);
        } else if constexpr (is_spec_v<U, std::deque>) {
            uint64_t n = count(v.size());
            if (loading_) {
                v.clear();
                v.resize(n);
            }
            for (auto& e : v) io(e);
        } else if constexpr (is_std_array_v<U>) {
            using E = typename U::value_type;
            if constexpr (RawCopyable<E>) {
                bytes(v.data(), sizeof(E) * v.size());
            } else {
                for (auto& e : v) io(e);
            }
        } else if constexpr (is_spec_v<U, std::map> || is_spec_v<U, std::multimap> ||
                             is_spec_v<U, std::unordered_map>) {
            using K = typename U::key_type;
            using M = typename U::mapped_type;
            uint64_t n = count(v.size());
            if (loading_) {
                v.clear();
                for (uint64_t i = 0; i < n; ++i) {
                    K key{};
                    io(key);
                    M mapped{};
                    io(mapped);
                    v.emplace(std::move(key), std::move(mapped));
                }
            } else {
                for (auto& [key, mapped] : v) {
                    K k = key;
                    io(k);
                    io(mapped);
                }
            }
        } else if constexpr (is_spec_v<U, std::set> || is_spec_v<U, std::multiset> ||
                             is_spec_v<U, std::unordered_set>) {
            using K = typename U::key_type;
            uint64_t n = count(v.size());
            if (loading_) {
                v.clear();
                for (uint64_t i = 0; i < n; ++i) {
                    K key{};
                    io(key);
                    v.insert(std::move(key));
                }
            } else {
                for (const auto& key : v) {
                    K k = key;
                    io(k);
                }
            }
        } else if constexpr (is_spec_v<U, std::optional>) {
            uint8_t has = v.has_value();
            io_raw(has);
            if (loading_) {
                if (has) {
                    v.emplace();
                    io(*v);
                } else {
                    v.reset();
                }
            } else if (has) {
                io(*v);
            }
        } else if constexpr (is_spec_v<U, std::pair>) {
            io(v.first);
            io(v.second);
        } else if constexpr (is_spec_v<U, std::tuple>) {
            std::apply([this](auto&... e) { (io(e), ...); }, v);
        } else if constexpr (is_spec_v<U, std::unique_ptr> || is_spec_v<U, std::shared_ptr>) {
            using E = typename U::element_type;
            static_assert(!std::is_void_v<E>, "state archive: opaque pointer");
            uint8_t has = v != nullptr;
            io_raw(has);
            if (loading_) {
                if (!has) {
                    v.reset();
                } else {
                    if constexpr (is_spec_v<U, std::unique_ptr>) v = std::make_unique<E>();
                    else v = std::make_shared<E>();
                    io(*v);
                }
            } else if (has) {
                io(*v);
            }
        } else if constexpr (RawCopyable<U>) {
            io_raw(v);
        } else {
            static_assert(sizeof(U) == 0,
                          "state archive: type needs a state_io member (or is a host pointer)");
        }
    }

private:
    template <class T>
    void io_raw(T& v) {
        bytes(&v, sizeof v);
    }
    template <class V>
    void io_vector(V& v) {
        using E = typename V::value_type;
        uint64_t n = count(v.size());
        if constexpr (std::is_same_v<E, bool>) {
            if (loading_) v.assign(n, false);
            for (uint64_t i = 0; i < n; ++i) {
                uint8_t b = v[i];
                io_raw(b);
                if (loading_) v[i] = b != 0;
            }
        } else if constexpr (RawCopyable<E>) {
            if (loading_) {
                if (n > (buf_.size() - pos_) / (sizeof(E) ? sizeof(E) : 1))
                    throw StateError("state archive truncated");
                v.resize(n);
            }
            bytes(v.data(), sizeof(E) * n);
        } else {
            if (loading_) {
                v.clear();
                v.resize(n);
            }
            for (auto& e : v) io(e);
        }
    }

    std::vector<uint8_t> buf_;
    size_t pos_{};
    bool loading_{};
};

} // namespace nwii::runtime::state

// Field list of a struct, next to its definition:
//   struct MutexState { uint32_t owner{}; std::vector<Waiter> waiters;
//                       NWII_STATE_FIELDS(owner, waiters) };
// A template member keeps the struct an aggregate and needs no include of this
// header where the struct is defined.
#define NWII_STATE_FIELDS(...)            \
    template <class NwiiStateAr>          \
    void state_io(NwiiStateAr& nwii_ar) { \
        nwii_ar.fields(__VA_ARGS__);      \
    }
