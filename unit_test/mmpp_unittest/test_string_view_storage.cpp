#include <catch2/catch.hpp>

#include <memepp/string_view.hpp>
#include <memepp/string.hpp>

#include <type_traits>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

// ============================================================================
// storage_type across source kinds
// ============================================================================

TEST_CASE("string_view storage_type matrix", "[string_view][storage]")
{
    using st = memepp::string_storage_t;

    /* Small string -> the view aliases the inline buffer (view storage). */
    {
        memepp::string small("ab");
        REQUIRE(small.storage_type() == st::small);

        memepp::string_view v(small);
        REQUIRE(v.size() == 2);
        /* The view must alias the string's own bytes, not a copy. */
        REQUIRE(v.data() == small.data());
    }

    /* Large string -> shared storage, the view takes a refcount. */
    {
        std::string big(200, 'a');
        memepp::string large(big.data(),
                             static_cast<memepp::string::size_type>(big.size()),
                             st::large);
        REQUIRE(large.storage_type() == st::large);

        memepp::string_view v(large);
        REQUIRE(v.size() == 200);
        /* A shared source means the view does not borrow the caller's buffer:
         * it holds its own reference to the refcounted block. */
        REQUIRE(v.storage_type() == st::large);
    }

    /* The view's own storage is observable through storage_type(). */
    {
        memepp::string src("xyz");
        memepp::string_view v(src);
        auto vt = static_cast<int>(v.storage_type());
        REQUIRE(vt >= 0);
    }
}

// ============================================================================

// ============================================================================
// Compile-time contract
// ============================================================================

TEST_CASE("string_view noexcept and layout contract", "[string_view][storage]")
{
    using sv_t = memepp::string_view;

    /* The view wraps exactly one MemeStringStack_t. */
    static_assert(sizeof(sv_t) == sizeof(MemeStringStack_t),
                  "string_view must be exactly its native handle");

    static_assert(std::is_nothrow_copy_constructible<sv_t>::value,
                  "copy construction must not throw");
    static_assert(std::is_nothrow_move_assignable<sv_t>::value,
                  "move assignment must not throw");

    /* Read-only observation is noexcept. */
    static_assert(noexcept(std::declval<const sv_t&>().data()), "data()");
    static_assert(noexcept(std::declval<const sv_t&>().bytes()), "bytes()");
    static_assert(noexcept(std::declval<const sv_t&>().size()), "size()");
    static_assert(noexcept(std::declval<const sv_t&>().empty()), "empty()");
    static_assert(noexcept(std::declval<const sv_t&>().rune_size()),
                  "rune_size()");
    static_assert(noexcept(std::declval<const sv_t&>().u16char_size()),
                  "u16char_size()");
    static_assert(noexcept(std::declval<const sv_t&>().rune_front()),
                  "rune_front()");
    static_assert(noexcept(std::declval<const sv_t&>().rune_back()),
                  "rune_back()");
    static_assert(noexcept(std::declval<const sv_t&>().substr()),
                  "substr()");
    static_assert(noexcept(std::declval<const sv_t&>().starts_with(
                      std::declval<sv_t>())), "starts_with()");
    static_assert(noexcept(std::declval<const sv_t&>().ends_with(
                      std::declval<sv_t>())), "ends_with()");
    static_assert(noexcept(std::declval<const sv_t&>().contains(
                      std::declval<sv_t>())), "contains()");
    static_assert(noexcept(std::declval<const sv_t&>().find(
                      std::declval<sv_t>())), "find()");
    static_assert(noexcept(std::declval<const sv_t&>().rfind(
                      std::declval<sv_t>())), "rfind()");

    /* Checked accessors report range errors, so they may throw. */
    static_assert(!noexcept(std::declval<const sv_t&>().at(0)),
                  "at() must not be noexcept");
    static_assert(!noexcept(std::declval<const sv_t&>()[0]),
                  "operator[] must not be noexcept");
    static_assert(!noexcept(std::declval<const sv_t&>().front()),
                  "front() must not be noexcept");
    static_assert(!noexcept(std::declval<const sv_t&>().back()),
                  "back() must not be noexcept");

    REQUIRE(true);   /* all of the above are compile-time */
}


// to_valid_utf8 / trim_* return view: storage and lifetime
// ============================================================================

TEST_CASE("string_view to_valid_utf8 result storage depends on size",
          "[string_view][storage]")
{
    /*
     * to_valid_utf8() builds into a local `mmstrstk_t out`, converts it with
     * __string_view_from_temp_result(), uninits `out`, and returns the view:
     *
     *     string_view result = __string_view_from_temp_result(out);
     *     mmstrstk_uninit(&out);
     *     return result;
     *
     * MemeStringStack_mid_v2 (src/meme_string__stack.c) has three branches:
     *
     *   1. source is shared AND the slice covers it whole
     *        -> MemeStringStack_initByOther          (refcount shared)
     *   2. source impl-type is view
     *        -> MemeStringViewUnsafeStack_init(src_data + offset, count)
     *           the result ALIASES the source's buffer (valid while src lives)
     *   3. otherwise
     *        -> MemeStringStack_initByU8bytes        (a copy owned by `out`)
     *
     * memepp::string_view's own storage IS a view, so a view source takes
     * branch 2.  The result points into the SOURCE's bytes, never into the
     * local `out` that to_valid_utf8() uninits.  A branch-3 small/medium copy
     * would otherwise dangle after that uninit; the helper promotes it to
     * shared large storage instead.
     *
     * Measured: to_valid_utf8("abc") -> tier 9 (view_unsafe), 3 bytes
     *           to_valid_utf8(300 B) -> tier 3 (large), 300 bytes
     */

    /* Short result: view tier, aliasing the source. */
    {
        memepp::string src("abc");
        memepp::string_view v(src);
        memepp::string_view r = v.to_valid_utf8();

        REQUIRE(r.size() == 3);
        REQUIRE(static_cast<int>(r.storage_type()) == 9);   /* view_unsafe */

        /* Readable: the view points into src's buffer, not the dead local. */
        REQUIRE(r.data()[0] == 'a');
        REQUIRE(r.data()[1] == 'b');
        REQUIRE(r.data()[2] == 'c');
    }

    /* Long result: large tier, refcounted. */
    {
        std::string big(300, 'x');
        memepp::string src(big.data(),
                           static_cast<memepp::string::size_type>(big.size()),
                           memepp::string_storage_t::large);
        memepp::string_view v(src);
        memepp::string_view r = v.to_valid_utf8();

        REQUIRE(r.size() == 300);
        REQUIRE(static_cast<int>(r.storage_type()) == 3);   /* large */
        REQUIRE(r.data()[0] == 'x');
        REQUIRE(r.data()[299] == 'x');
    }
}

TEST_CASE("string_view trim_space result storage depends on size",
          "[string_view][storage]")
{
    /*
     * trim_space() follows the exact same pattern: it builds into a local
     * `out`, converts it with __string_view_from_temp_result(), uninits, and
     * returns the view.
     *
     * MemeStringStack_trimSpace_v2 calls MemeStringStack_mid_v2, which either
     * shares a refcounted block (large), aliases the source's buffer (view),
     * or copies into `out` (small/medium/large).  The helper keeps the first
     * two as-is and promotes a small/medium copy to shared large storage, so
     * the result never points at the released temporary.
     *
     * Measured: trim_space("   ab   ") -> tier 9 (view_unsafe), 2 bytes
     *           trim_space(300 B padded) -> tier 3 (large), 300 bytes
     */

    /* Short result: view tier, aliasing the source. */
    {
        memepp::string src("   ab   ");
        memepp::string_view v(src);
        memepp::string_view r = v.trim_space();

        REQUIRE(r.size() == 2);
        REQUIRE(static_cast<int>(r.storage_type()) == 9);   /* view_unsafe */

        /* Readable: the view points after the three leading spaces. */
        REQUIRE(r.data()[0] == 'a');
        REQUIRE(r.data()[1] == 'b');
        REQUIRE(r.data() == src.data() + 3);
    }

    /* Long result: large tier, refcounted. */
    {
        std::string inner(300, 'y');
        std::string padded = "   " + inner + "   ";
        memepp::string src(padded.data(),
                           static_cast<memepp::string::size_type>(padded.size()),
                           memepp::string_storage_t::large);
        memepp::string_view v(src);
        memepp::string_view r = v.trim_space();

        REQUIRE(r.size() == 300);
        REQUIRE(static_cast<int>(r.storage_type()) == 3);   /* large */
        REQUIRE(r.data()[0] == 'y');
        REQUIRE(r.data()[299] == 'y');
    }
}

TEST_CASE("string_view from a user-tier string", "[string_view][storage]")
{
    /*
     * string_storage_t::user is not reachable through the plain byte
     * constructors (MemeStringStack_initByU8bytesAndType has no `user`
     * case -- see the buffer_span gap2 notes), so requesting it degrades to
     * whatever the length selects.  What matters for string_view is the
     * resulting tier's sharing behaviour, asserted below.
     */
    const uint8_t raw[] = { 'u', 's', 'e', 'r' };

    memepp::string src(reinterpret_cast<const char*>(raw), 4,
                       memepp::string_storage_t::user);
    /* The hint is ignored; a 4-byte string lands in the small tier. */
    REQUIRE(src.storage_type() != memepp::string_storage_t::user);
    REQUIRE(src.size() == 4);

    memepp::string_view v(src);
    REQUIRE(v.size() == 4);
    /* Small source -> borrow: the view aliases the string's inline bytes. */
    REQUIRE(v.data() == src.data());
}

// ============================================================================

// trim_left_space / trim_right_space: storage tier of the result
// ============================================================================

/*
 * trim_left_space() and trim_right_space() use the same local-`out` shape as
 * trim_space() and go through __string_view_from_temp_result().  These two
 * tests pin the tier for a view source (aliasing) and for a large source
 * (refcount), and read the bytes back to prove the result is live.
 */

TEST_CASE("string_view trim_left_space result storage", "[string_view][storage]")
{
    /* View source -> view tier, aliasing the source's buffer. */
    {
        memepp::string src("   ab");
        memepp::string_view v(src);
        memepp::string_view r = v.trim_left_space();

        REQUIRE(r.size() == 2);
        REQUIRE(static_cast<int>(r.storage_type()) == 9);   /* view_unsafe */
        REQUIRE(r.data()[0] == 'a');
        REQUIRE(r.data()[1] == 'b');
        REQUIRE(r.data() == src.data() + 3);
    }

    /* Large source, whole range retained -> shared tier. */
    {
        std::string body(300, 'L');
        memepp::string src(body.data(),
                           static_cast<memepp::string::size_type>(body.size()),
                           memepp::string_storage_t::large);
        memepp::string_view v(src);
        memepp::string_view r = v.trim_left_space();  /* nothing to trim */

        REQUIRE(r.size() == 300);
        REQUIRE(r.data()[0] == 'L');
        REQUIRE(r.data()[299] == 'L');
    }
}

TEST_CASE("string_view trim_right_space result storage", "[string_view][storage]")
{
    /* View source -> view tier, aliasing the source's buffer. */
    {
        memepp::string src("ab   ");
        memepp::string_view v(src);
        memepp::string_view r = v.trim_right_space();

        REQUIRE(r.size() == 2);
        REQUIRE(static_cast<int>(r.storage_type()) == 9);   /* view_unsafe */
        REQUIRE(r.data()[0] == 'a');
        REQUIRE(r.data()[1] == 'b');
        /* The tail was trimmed, so the view starts at the source's start. */
        REQUIRE(r.data() == src.data());
    }

    /* Large source, whole range retained -> shared tier. */
    {
        std::string body(300, 'R');
        memepp::string src(body.data(),
                           static_cast<memepp::string::size_type>(body.size()),
                           memepp::string_storage_t::large);
        memepp::string_view v(src);
        memepp::string_view r = v.trim_right_space();  /* nothing to trim */

        REQUIRE(r.size() == 300);
        REQUIRE(r.data()[0] == 'R');
        REQUIRE(r.data()[299] == 'R');
    }
}


// ============================================================================
// trim_if / trim_if_rune: storage tier of the result
// ============================================================================

TEST_CASE("string_view trim_if result storage", "[string_view][storage]")
{
    auto is_space = [](char c) { return c == ' '; };

    /* View source -> view tier, aliasing the source's buffer. */
    {
        memepp::string src("  ab  ");
        memepp::string_view v(src);
        memepp::string_view r = v.trim_if(is_space);

        REQUIRE(r.size() == 2);
        REQUIRE(static_cast<int>(r.storage_type()) == 9);   /* view_unsafe */
        REQUIRE(r.data()[0] == 'a');
        REQUIRE(r.data()[1] == 'b');
        REQUIRE(r.data() == src.data() + 2);
    }

    /* Large source, whole range retained -> shared tier. */
    {
        std::string body(300, 'I');
        memepp::string src(body.data(),
                           static_cast<memepp::string::size_type>(body.size()),
                           memepp::string_storage_t::large);
        memepp::string_view v(src);
        memepp::string_view r = v.trim_if(is_space);   /* nothing to trim */

        REQUIRE(r.size() == 300);
        REQUIRE(r.data()[0] == 'I');
        REQUIRE(r.data()[299] == 'I');
    }
}

TEST_CASE("string_view trim_if_rune result storage", "[string_view][storage]")
{
    /* A rune predicate that trims ASCII spaces. */
    auto is_space_rune = [](const memepp::rune& r) {
        return r.size() == 1 && r.data()[0] == ' ';
    };

    /* View source -> view tier, aliasing the source's buffer. */
    {
        memepp::string src("  ab  ");
        memepp::string_view v(src);
        memepp::string_view r = v.trim_if_rune(is_space_rune);

        REQUIRE(r.size() == 2);
        REQUIRE(static_cast<int>(r.storage_type()) == 9);   /* view_unsafe */
        REQUIRE(r.data()[0] == 'a');
        REQUIRE(r.data()[1] == 'b');
        REQUIRE(r.data() == src.data() + 2);
    }

    /* Large source, whole range retained -> shared tier. */
    {
        std::string body(300, 'U');
        memepp::string src(body.data(),
                           static_cast<memepp::string::size_type>(body.size()),
                           memepp::string_storage_t::large);
        memepp::string_view v(src);
        memepp::string_view r = v.trim_if_rune(is_space_rune);

        REQUIRE(r.size() == 300);
        REQUIRE(r.data()[0] == 'U');
        REQUIRE(r.data()[299] == 'U');
    }
}

// ============================================================================
// R01: partial trim of a shared-storage source must not return a dangling view
// ============================================================================
//
// trim_space / trim_left_space / trim_right_space / trim_if / trim_if_rune and
// to_valid_utf8 all build an intermediate mmstrstk_t `out`, wrap it in a
// string_view, then release `out`:
//
//     mmstrstk_t out;
//     <C API>(..., &out, sizeof(out));
//     string_view result{ out };
//     mmstrstk_uninit(&out);
//     return result;
//
// MemeStringStack_mid_v2() produces a small/medium copy when a shared
// (large/user) source loses a partial range.  string_view{ out } then only
// borrows out's inline/heap bytes (MemeStringViewUnsafeStack_init) and
// mmstrstk_uninit(&out) leaves the result pointing at a dead stack slot
// (small) or a freed heap block (medium).
//
// A correct result must either alias the live source buffer or hold shared
// (large/user) storage.  The checks below pin that invariant for every
// interface and also cover the source-destroyed / saved-copy scenarios.

namespace {

bool view_result_in_range(const memepp::string_view& _result,
                          uintptr_t _source_begin, size_t _source_size)
{
    const uintptr_t result_begin = reinterpret_cast<uintptr_t>(_result.data());
    const uintptr_t result_end   = result_begin + _result.size();
    return result_begin >= _source_begin &&
           result_end <= _source_begin + _source_size;
}

bool view_result_owns_shared(const memepp::string_view& _result)
{
    const memepp::string_storage_t tier = _result.storage_type();
    return tier == memepp::string_storage_t::large ||
           tier == memepp::string_storage_t::user;
}

void check_trim_result_lifetime(const memepp::string_view& _result,
                                uintptr_t _source_begin, size_t _source_size,
                                const std::string& _expected)
{
    const bool aliases = view_result_in_range(_result, _source_begin, _source_size);
    const bool shared  = view_result_owns_shared(_result);
    const bool live    = aliases || shared;
    INFO("trim result must alias the live source or own shared storage");
    CHECK(live);
    if (!live)
        return;   /* never read bytes through a dangling view in the failure path */

    CHECK(_result.size() == _expected.size());
    if (_result.size() == _expected.size())
        CHECK(std::memcmp(_result.data(), _expected.data(), _expected.size()) == 0);
}

/* Build a source string whose tier is forced to large. */
memepp::string make_large_source(const std::string& _bytes)
{
    memepp::string result(_bytes.data(),
                          static_cast<memepp::string::size_type>(_bytes.size()),
                          memepp::string_storage_t::large);
    REQUIRE(result.storage_type() == memepp::string_storage_t::large);
    return result;
}

/* user-tier source: payload must outlive the string/view built over it. */
struct TrimUserPayload
{
    std::string bytes;
    bool destroyed = false;
};

void trim_user_destruct(void* _object)
{
    static_cast<TrimUserPayload*>(_object)->destroyed = true;
}

const char* trim_user_data(const void* _object)
{
    return static_cast<const TrimUserPayload*>(_object)->bytes.data();
}

size_t trim_user_size(const void* _object)
{
    return static_cast<const TrimUserPayload*>(_object)->bytes.size();
}

memepp::string make_user_source(TrimUserPayload& _payload, const std::string& _bytes)
{
    _payload.bytes = _bytes;
    _payload.destroyed = false;

    mmstrstk_t handle;
    REQUIRE(mmstrstk_init_by_user(&handle, &_payload,
                                  &trim_user_destruct, &trim_user_data,
                                  &trim_user_size) == 0);

    memepp::string result(handle);
    mmstrstk_uninit(&handle);
    REQUIRE(result.storage_type() == memepp::string_storage_t::user);
    return result;
}

/*
 * Run the four missing combinations for one trim interface:
 *   large -> small, large -> medium, user -> small, user -> medium.
 * The small sources exceed MMSTR__GET_SMALL_BUF_MAX_SIZE so the user tier is
 * actually reached (shorter payloads are copied into a small string).
 */
template<typename _Trim>
void check_shared_source_partial_trim(_Trim&& _trim,
                                      const std::string& _small_source,
                                      const std::string& _small_expected,
                                      const std::string& _medium_source,
                                      const std::string& _medium_expected)
{
    {
        memepp::string src = make_large_source(_small_source);
        memepp::string_view v(src);
        memepp::string_view result = _trim(v);
        check_trim_result_lifetime(result,
                                   reinterpret_cast<uintptr_t>(src.data()),
                                   src.size(), _small_expected);
    }
    {
        memepp::string src = make_large_source(_medium_source);
        memepp::string_view v(src);
        memepp::string_view result = _trim(v);
        check_trim_result_lifetime(result,
                                   reinterpret_cast<uintptr_t>(src.data()),
                                   src.size(), _medium_expected);
    }
    {
        TrimUserPayload payload;
        memepp::string src = make_user_source(payload, _small_source);
        memepp::string_view v(src);
        memepp::string_view result = _trim(v);
        check_trim_result_lifetime(result,
                                   reinterpret_cast<uintptr_t>(src.data()),
                                   src.size(), _small_expected);
    }
    {
        TrimUserPayload payload;
        memepp::string src = make_user_source(payload, _medium_source);
        memepp::string_view v(src);
        memepp::string_view result = _trim(v);
        check_trim_result_lifetime(result,
                                   reinterpret_cast<uintptr_t>(src.data()),
                                   src.size(), _medium_expected);
    }
}

} // namespace

TEST_CASE("string_view trim_space: partial cut of shared source (R01)",
          "[string_view][storage]")
{
    check_shared_source_partial_trim(
        [](const memepp::string_view& _v) { return _v.trim_space(); },
        std::string(30, ' ') + "ab" + std::string(3, ' '), "ab",
        "   " + std::string(40, 'm') + "   ", std::string(40, 'm'));
}

TEST_CASE("string_view trim_left_space: partial cut of shared source (R01)",
          "[string_view][storage]")
{
    check_shared_source_partial_trim(
        [](const memepp::string_view& _v) { return _v.trim_left_space(); },
        std::string(30, ' ') + "ab", "ab",
        "   " + std::string(40, 'l'), std::string(40, 'l'));
}

TEST_CASE("string_view trim_right_space: partial cut of shared source (R01)",
          "[string_view][storage]")
{
    check_shared_source_partial_trim(
        [](const memepp::string_view& _v) { return _v.trim_right_space(); },
        "ab" + std::string(30, ' '), "ab",
        std::string(40, 'r') + "   ", std::string(40, 'r'));
}

TEST_CASE("string_view trim_if: partial cut of shared source (R01)",
          "[string_view][storage]")
{
    check_shared_source_partial_trim(
        [](const memepp::string_view& _v) {
            return _v.trim_if([](char _c) { return _c == ' '; });
        },
        std::string(30, ' ') + "ab" + std::string(3, ' '), "ab",
        "  " + std::string(40, 'i') + "  ", std::string(40, 'i'));
}

TEST_CASE("string_view trim_if_rune: partial cut of shared source (R01)",
          "[string_view][storage]")
{
    check_shared_source_partial_trim(
        [](const memepp::string_view& _v) {
            return _v.trim_if_rune([](const memepp::rune& _r) {
                return _r.size() == 1 && _r.data()[0] == ' ';
            });
        },
        std::string(30, ' ') + "ab" + std::string(3, ' '), "ab",
        "  " + std::string(40, 'j') + "  ", std::string(40, 'j'));
}

TEST_CASE("string_view to_valid_utf8: partial cut of shared source (R01)",
          "[string_view][storage]")
{
    check_shared_source_partial_trim(
        [](const memepp::string_view& _v) { return _v.to_valid_utf8(); },
        std::string("ab") + static_cast<char>(0xFF) + std::string(30, 'x'), "ab",
        std::string(40, 'v') + static_cast<char>(0xFF), std::string(40, 'v'));
}

TEST_CASE("string_view trim_space: partial result survives original string destruction (R01)",
          "[string_view][storage]")
{
    /* The surviving source view keeps the shared block alive, so a correct
     * result (aliasing the block or owning a reference) stays readable after
     * the original string object is destroyed. */
    {
        const std::string padded = "   ab   ";
        uintptr_t source_begin = 0;
        size_t source_size = 0;
        memepp::string_view v;
        memepp::string_view result;
        {
            memepp::string src = make_large_source(padded);
            source_begin = reinterpret_cast<uintptr_t>(src.data());
            source_size = src.size();
            v = src;
            REQUIRE(v.storage_type() == memepp::string_storage_t::large);
            result = v.trim_space();
        }
        check_trim_result_lifetime(result, source_begin, source_size, "ab");
    }

    {
        TrimUserPayload payload;
        const std::string padded = std::string(30, ' ') + "ab" + std::string(3, ' ');
        uintptr_t source_begin = 0;
        size_t source_size = 0;
        memepp::string_view v;
        memepp::string_view result;
        {
            memepp::string src = make_user_source(payload, padded);
            source_begin = reinterpret_cast<uintptr_t>(src.data());
            source_size = src.size();
            v = src;
            REQUIRE(v.storage_type() == memepp::string_storage_t::user);
            result = v.trim_space();
        }
        check_trim_result_lifetime(result, source_begin, source_size, "ab");
    }
}

TEST_CASE("string_view trim_space: saved partial result follows view lifetime contract (R01)",
          "[string_view][storage]")
{
    std::vector<memepp::string_view> saved;
    uintptr_t source_begin = 0;
    size_t source_size = 0;

    {
        const std::string padded = "   ab   ";
        memepp::string src = make_large_source(padded);
        source_begin = reinterpret_cast<uintptr_t>(src.data());
        source_size = src.size();

        memepp::string_view v(src);
        memepp::string_view result = v.trim_space();
        saved.push_back(result);   /* independent copy of the result view */

        /* While the source lives, the saved copy must read the trimmed bytes. */
        check_trim_result_lifetime(saved.front(), source_begin, source_size, "ab");
    }

    /* After the source died: an owned shared result must stay valid; a merely
     * borrowed view is only guaranteed while its source lives, so that case is
     * not read here. */
    if (view_result_owns_shared(saved.front()))
    {
        REQUIRE(saved.front().size() == 2);
        REQUIRE(std::memcmp(saved.front().data(), "ab", 2) == 0);
    }
}

TEST_CASE("string_view trim_space: whole-range large result is independently owned (R01)",
          "[string_view][storage]")
{
    const std::string body(300, 'y');
    memepp::string_view saved;
    {
        memepp::string src = make_large_source(body);
        memepp::string_view v(src);
        memepp::string_view result = v.trim_space();

        REQUIRE(result.size() == 300);
        REQUIRE(result.storage_type() == memepp::string_storage_t::large);
        REQUIRE(result.data() == src.data());
        saved = result;
    }

    /* Original string and source view are destroyed; saved holds the refcount. */
    REQUIRE(saved.size() == 300);
    REQUIRE(saved.storage_type() == memepp::string_storage_t::large);
    REQUIRE(std::memcmp(saved.data(), body.data(), body.size()) == 0);
}

// ============================================================================
