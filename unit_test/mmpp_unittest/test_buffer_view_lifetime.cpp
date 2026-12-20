#include <catch2/catch.hpp>

#include <memepp/buffer_view.hpp>
#include <memepp/variable_buffer.hpp>
#include <memepp/buffer.hpp>
#include <memepp/string.hpp>

#include <meme/string.h>
#include <cstdint>
#include <cstring>
#include <string>
#include <type_traits>
#include <utility>

// Alias / lifetime semantics
// ============================================================================

TEST_CASE("buffer_view aliases its source and does not own it",
          "[buffer_view][lifetime]")
{
    /* A view over a variable_buffer must observe source mutations. */
    memepp::variable_buffer vb;
    vb.append(reinterpret_cast<const mmbyte_t*>("abc"), 3);

    memepp::buffer_view bv(vb);
    REQUIRE(bv.size() == 3);
    REQUIRE(bv.data() == vb.data());        /* same address, no copy */
    REQUIRE(bv.at(1) == 'b');

    vb[1] = 'Z';
    REQUIRE(bv.at(1) == 'Z');

    /* A copy of the view aliases the same bytes as the original. */
    memepp::buffer_view copy(bv);
    REQUIRE(copy.data() == bv.data());
    vb[1] = 'Q';
    REQUIRE(copy.at(1) == 'Q');
}

TEST_CASE("buffer_view outlives a shared backing buffer",
          "[buffer_view][lifetime]")
{
    /* A view built from a buffer shares its refcounted storage, so the view
     * stays valid after the source buffer goes out of scope. */
    const uint8_t raw[] = { 'p', 'q', 'r' };
    memepp::buffer_view bv;
    {
        memepp::buffer tmp(raw, 3);
        bv = tmp;
    }
    REQUIRE(bv.size() == 3);
    REQUIRE(bv.at(0) == 'p');
    REQUIRE(bv.at(2) == 'r');

    /* A copy taken before the source dies is equally valid. */
    memepp::buffer_view copy(bv);
    REQUIRE(copy.size() == 3);
    REQUIRE(copy.at(1) == 'q');
}

TEST_CASE("buffer_view move leaves the source usable",
          "[buffer_view][lifetime]")
{
    const uint8_t raw[] = { 'm', 'n', 'o' };
    memepp::buffer_view src(raw, 3);

    memepp::buffer_view dst(std::move(src));
    REQUIRE(dst.size() == 3);
    REQUIRE(dst.at(0) == 'm');

    /* The moved-from object is swapped to an empty-ish state; it must at
     * least remain destructible and re-assignable. */
    src = memepp::buffer_view(raw, 3);
    REQUIRE(src.size() == 3);
    REQUIRE(src.at(2) == 'o');
}

// ============================================================================

// string-backed view lifetime
// ============================================================================

TEST_CASE("buffer_view from string&&: shared branch keeps the block",
          "[buffer_view][gap2]")
{
    /*
     * buffer_view(string&&) branches on MemeString_isSharedStorageTypes.
     * When the string is large (shared), the view takes a refcount on the
     * block, so it survives the source string's destruction.
     */
    memepp::buffer_view bv;
    {
        std::string big(100, 'q');
        /* Explicitly request large so the refcount branch is taken. */
        memepp::string src(big.data(),
                           static_cast<memepp::string::size_type>(big.size()),
                           memepp::string_storage_t::large);
        /* A 100-byte string stays medium by default; requesting large may
         * or may not be honoured.  What matters is that it is shared. */
        REQUIRE(src.storage_type() != memepp::string_storage_t::small);

        bv = std::move(src);
    }
    /* The block is kept alive by the view's refcount. */
    REQUIRE(bv.size() == 100);
    REQUIRE(bv.at(0) == 'q');
    REQUIRE(bv.at(99) == 'q');
}

TEST_CASE("buffer_view from non-shared string is a borrow",
          "[buffer_view][gap2]")
{
    /*
     * When the string is medium or small (non-shared),
     * MemeBufferViewUnsafeStack_initByOther falls back to
     * MemeStringViewUnsafeStack_init, which is a pure view_unsafe over the
     * string's bytes.  The source must outlive the view.
     */
    const char backing[] = "hello";
    memepp::string src(backing, 5);   /* small/medium, not shared */
    memepp::buffer_view bv(src);
    REQUIRE(bv.size() == 5);
    REQUIRE(bv.at(0) == 'h');
    REQUIRE(bv.data() == reinterpret_cast<const uint8_t*>(src.data()));

    /* A string_view source is likewise a pure borrow. */
    memepp::string_view sv(backing, 5);
    memepp::buffer_view other(sv);
    REQUIRE(other.size() == 5);
    REQUIRE(other.at(0) == 'h');
    REQUIRE(other.data() == reinterpret_cast<const uint8_t*>(backing));
}

TEST_CASE("buffer_view from buffer shares the block", "[buffer_view][gap2]")
{
    /*
     * buffer_view(const buffer&) takes a refcount through
     * MemeBufferViewUnsafeStack_initByOther -> MemeStringStack_initByOther
     * (because the buffer is shared/large).  The view survives the source
     * buffer's destruction.
     */
    const uint8_t raw[] = { 'p', 'q', 'r' };
    memepp::buffer_view bv;
    {
        memepp::buffer tmp(raw, 3, memepp::buffer_storage_t::large);
        REQUIRE(tmp.storage_type() == memepp::buffer_storage_t::large);
        bv = tmp;
    }
    REQUIRE(bv.size() == 3);
    REQUIRE(bv.at(0) == 'p');
    REQUIRE(bv.at(2) == 'r');
}

// ============================================================================

// native_handle
// ============================================================================

TEST_CASE("buffer_view native_handle reflects the view state",
          "[buffer_view][gap2]")
{
    const uint8_t raw[] = { 'a', 'b', 'c' };
    memepp::buffer_view bv(raw, 3);

    /* The handle is the object itself. */
    REQUIRE(&bv.native_handle() == reinterpret_cast<const void*>(&bv));

    /* Its size/data agree with the wrapper. */
    REQUIRE(MemeBuffer_size(memepp::to_pointer(bv.native_handle())) == 3);
    REQUIRE(MemeBuffer_data(memepp::to_pointer(bv.native_handle())) == raw);
    REQUIRE(MemeBuffer_storageType(memepp::to_pointer(bv.native_handle()))
            == MemeBuffer_UnsafeStorageType_view);

    /* An empty view reports zero size through the C API too. */
    memepp::buffer_view e;
    REQUIRE(MemeBuffer_size(memepp::to_pointer(e.native_handle())) == 0);
    REQUIRE(MemeBuffer_isEmpty(memepp::to_pointer(e.native_handle())) == 1);

    /* After assignment the handle describes the new contents. */
    const uint8_t other[] = { 'p', 'q' };
    memepp::buffer_view otherv(other, 2);
    bv = otherv;
    REQUIRE(MemeBuffer_size(memepp::to_pointer(bv.native_handle())) == 2);
    REQUIRE(MemeBuffer_data(memepp::to_pointer(bv.native_handle())) == other);
}

// ============================================================================

// Empty view end()/cend() pointer arithmetic
// ============================================================================

TEST_CASE("buffer_view empty view iterator arithmetic",
          "[buffer_view][gap2]")
{
    memepp::buffer_view e;

    /* end() is data() + size().  Whatever data() is, the two iterators must
     * agree and the range must be empty. */
    REQUIRE(e.begin() == e.end());
    REQUIRE(e.cbegin() == e.cend());
    REQUIRE(static_cast<ptrdiff_t>(e.end() - e.begin()) == 0);
    REQUIRE(static_cast<ptrdiff_t>(e.cend() - e.cbegin()) == 0);

    /* A range-for over an empty view runs zero iterations. */
    size_t n = 0;
    for (uint8_t v : e)
    {
        (void)v;
        ++n;
    }
    REQUIRE(n == 0);
}

// ============================================================================
// R02: rvalue assignment must not borrow the temporary source
// ============================================================================
//
// Constructing a buffer_view from an rvalue goes through buffer_view(string&&)
// / buffer_view(buffer&&), which promotes a non-shared source into shared
// (large) storage.  Assigning an rvalue used to bind to operator=(const T&)
// instead (no && overload exists), and MemeBufferViewUnsafeStack_assignByOther
// turns a small/medium source into a pure view_unsafe over its bytes.  The
// temporary dies at the end of the statement, so the view dangles.
//
// The rvalue constructors are guarded; rvalue assignment from variable_buffer
// is still accepted through operator=(const variable_buffer&), even though
// buffer_view(variable_buffer&&) is deleted.

namespace {

struct BufferViewUserPayload
{
    std::string bytes;
    bool destroyed = false;
};

void buffer_view_user_destruct(void* _object)
{
    static_cast<BufferViewUserPayload*>(_object)->destroyed = true;
}

const char* buffer_view_user_data(const void* _object)
{
    return static_cast<const BufferViewUserPayload*>(_object)->bytes.data();
}

size_t buffer_view_user_size(const void* _object)
{
    return static_cast<const BufferViewUserPayload*>(_object)->bytes.size();
}

memepp::buffer_view make_small_string_assigned_view()
{
    memepp::buffer_view bv;
    bv = memepp::string("abc");        /* temporary dies at the ';' */
    return bv;
}

memepp::buffer_view make_medium_string_assigned_view()
{
    const std::string body(40, 'm');
    memepp::buffer_view bv;
    bv = memepp::string(body.data(), static_cast<memepp::string::size_type>(body.size()));
    return bv;
}

memepp::buffer_view make_large_string_assigned_view()
{
    const std::string body(100, 'q');
    memepp::buffer_view bv;
    bv = memepp::string(body.data(), static_cast<memepp::string::size_type>(body.size()),
                        memepp::string_storage_t::large);
    return bv;
}

memepp::buffer_view make_user_string_assigned_view(BufferViewUserPayload& _payload)
{
    mmstrstk_t raw;
    mmstrstk_init_by_user(&raw, &_payload,
                          buffer_view_user_destruct, buffer_view_user_data,
                          buffer_view_user_size);
    memepp::string user(raw);
    mmstrstk_uninit(&raw);

    memepp::buffer_view bv;
    bv = std::move(user);
    return bv;
}

memepp::buffer_view make_small_buffer_assigned_view()
{
    const uint8_t raw[] = { 'x', 'y', 'z' };
    memepp::buffer_view bv;
    bv = memepp::buffer(raw, 3, memepp::buffer_storage_t::small);
    return bv;
}

memepp::buffer_view make_medium_buffer_assigned_view()
{
    const std::string body(40, 'b');
    memepp::buffer_view bv;
    bv = memepp::buffer(reinterpret_cast<const uint8_t*>(body.data()), 40,
                        memepp::buffer_storage_t::medium);
    return bv;
}

memepp::buffer_view make_small_string_constructed_view()
{
    return memepp::buffer_view(memepp::string("abc"));
}

memepp::buffer_view make_medium_string_constructed_view()
{
    const std::string body(40, 'm');
    return memepp::buffer_view(
        memepp::string(body.data(), static_cast<memepp::string::size_type>(body.size())));
}

memepp::buffer_view make_small_buffer_constructed_view()
{
    const uint8_t raw[] = { 'x', 'y', 'z' };
    return memepp::buffer_view(memepp::buffer(raw, 3, memepp::buffer_storage_t::small));
}

} // namespace

TEST_CASE("buffer_view rvalue assignment from a small string must not dangle (R02)",
          "[buffer_view][lifetime]")
{
    memepp::buffer_view bv = make_small_string_assigned_view();

    REQUIRE(bv.size() == 3);
    REQUIRE(bv.storage_type() == memepp::buffer_storage_t::large);
    REQUIRE(std::memcmp(bv.data(), "abc", 3) == 0);
}

TEST_CASE("buffer_view rvalue assignment from a medium string must not dangle (R02)",
          "[buffer_view][lifetime]")
{
    memepp::buffer_view bv = make_medium_string_assigned_view();
    const std::string expected(40, 'm');

    REQUIRE(bv.size() == 40);
    REQUIRE(bv.storage_type() == memepp::buffer_storage_t::large);
    REQUIRE(std::memcmp(bv.data(), expected.data(), expected.size()) == 0);
}

TEST_CASE("buffer_view rvalue assignment from a large string shares the block (R02)",
          "[buffer_view][lifetime]")
{
    const std::string body(100, 'q');
    memepp::string src(body.data(),
                       static_cast<memepp::string::size_type>(body.size()),
                       memepp::string_storage_t::large);
    const void* source_data = static_cast<const void*>(src.data());
    {
        memepp::buffer_view named;
        named = std::move(src);
        REQUIRE(named.storage_type() == memepp::buffer_storage_t::large);
        REQUIRE(static_cast<const void*>(named.data()) == source_data);
    }

    memepp::buffer_view bv = make_large_string_assigned_view();
    REQUIRE(bv.size() == 100);
    REQUIRE(bv.storage_type() == memepp::buffer_storage_t::large);
    REQUIRE(bv.data()[0] == 'q');
    REQUIRE(bv.data()[99] == 'q');
}

TEST_CASE("buffer_view rvalue assignment from a user string shares the block (R02)",
          "[buffer_view][lifetime]")
{
    BufferViewUserPayload payload;
    payload.bytes.assign(40, 'U');

    memepp::buffer_view bv = make_user_string_assigned_view(payload);
    REQUIRE(bv.size() == 40);
    REQUIRE(bv.storage_type() == memepp::buffer_storage_t::user);
    REQUIRE(bv.data()[0] == 'U');
    REQUIRE(bv.data()[39] == 'U');
    REQUIRE_FALSE(payload.destroyed);
}

TEST_CASE("buffer_view rvalue assignment from a small buffer must not dangle (R02)",
          "[buffer_view][lifetime]")
{
    memepp::buffer_view bv = make_small_buffer_assigned_view();

    REQUIRE(bv.size() == 3);
    REQUIRE(bv.storage_type() == memepp::buffer_storage_t::large);
    REQUIRE(std::memcmp(bv.data(), "xyz", 3) == 0);
}

TEST_CASE("buffer_view rvalue assignment from a medium buffer must not dangle (R02)",
          "[buffer_view][lifetime]")
{
    memepp::buffer_view bv = make_medium_buffer_assigned_view();
    const std::string expected(40, 'b');

    REQUIRE(bv.size() == 40);
    REQUIRE(bv.storage_type() == memepp::buffer_storage_t::large);
    REQUIRE(std::memcmp(bv.data(), expected.data(), expected.size()) == 0);
}

TEST_CASE("buffer_view rvalue construction promotes small/medium sources (R02)",
          "[buffer_view][lifetime]")
{
    {
        memepp::buffer_view bv = make_small_string_constructed_view();
        REQUIRE(bv.size() == 3);
        REQUIRE(bv.storage_type() == memepp::buffer_storage_t::large);
        REQUIRE(std::memcmp(bv.data(), "abc", 3) == 0);
    }
    {
        memepp::buffer_view bv = make_medium_string_constructed_view();
        const std::string expected(40, 'm');
        REQUIRE(bv.size() == 40);
        REQUIRE(bv.storage_type() == memepp::buffer_storage_t::large);
        REQUIRE(std::memcmp(bv.data(), expected.data(), expected.size()) == 0);
    }
    {
        memepp::buffer_view bv = make_small_buffer_constructed_view();
        REQUIRE(bv.size() == 3);
        REQUIRE(bv.storage_type() == memepp::buffer_storage_t::large);
        REQUIRE(std::memcmp(bv.data(), "xyz", 3) == 0);
    }
}

TEST_CASE("buffer_view rvalue assignment overload set (R02)",
          "[buffer_view][lifetime]")
{
    using bv = memepp::buffer_view;

    /* Rvalue constructors: string/buffer have one, variable_buffer is deleted. */
    STATIC_REQUIRE(std::is_constructible<bv, memepp::string&&>::value);
    STATIC_REQUIRE(std::is_constructible<bv, memepp::buffer&&>::value);
    STATIC_REQUIRE_FALSE(std::is_constructible<bv, memepp::variable_buffer&&>::value);

    /* Rvalue assignment: string/buffer are assignable; variable_buffer is also
     * rejected, matching the deleted rvalue constructor. */
    STATIC_REQUIRE(std::is_assignable<bv&, memepp::string&&>::value);
    STATIC_REQUIRE(std::is_assignable<bv&, memepp::buffer&&>::value);
    STATIC_REQUIRE_FALSE(std::is_assignable<bv&, memepp::variable_buffer&&>::value);

    /* Lvalue assignment overloads stay available. */
    STATIC_REQUIRE(std::is_assignable<bv&, const memepp::string&>::value);
    STATIC_REQUIRE(std::is_assignable<bv&, const memepp::buffer&>::value);
    STATIC_REQUIRE(std::is_assignable<bv&, const memepp::variable_buffer&>::value);
}

TEST_CASE("buffer_view lvalue assignment keeps borrow semantics (R02)",
          "[buffer_view][lifetime]")
{
    {
        memepp::string src("abc");
        memepp::buffer_view bv;
        bv = src;
        REQUIRE(bv.size() == 3);
        REQUIRE(bv.storage_type() == memepp::buffer_storage_t::view_unsafe);
        REQUIRE(static_cast<const void*>(bv.data()) == static_cast<const void*>(src.data()));
        REQUIRE(bv.data()[0] == 'a');
    }
    {
        const uint8_t raw[] = { 'x', 'y', 'z' };
        memepp::buffer src(raw, 3, memepp::buffer_storage_t::small);
        memepp::buffer_view bv;
        bv = src;
        REQUIRE(bv.size() == 3);
        REQUIRE(bv.storage_type() == memepp::buffer_storage_t::view_unsafe);
        REQUIRE(static_cast<const void*>(bv.data()) == static_cast<const void*>(src.data()));
    }
    {
        memepp::variable_buffer src(3, static_cast<memepp::variable_buffer::value_type>('v'));
        memepp::buffer_view bv;
        bv = src;
        REQUIRE(bv.size() == 3);
        REQUIRE(bv.storage_type() == memepp::buffer_storage_t::view_unsafe);
        REQUIRE(static_cast<const void*>(bv.data()) == static_cast<const void*>(src.data()));
    }
}

// ============================================================================
