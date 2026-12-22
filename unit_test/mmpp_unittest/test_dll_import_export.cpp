#include <catch2/catch.hpp>

#include <memepp/string.hpp>
#include <memepp/string_view.hpp>
#include <memepp/buffer.hpp>
#include <memepp/buffer_view.hpp>
#include <memepp/variant.hpp>
#include <memepp/varts.hpp>

#include <megopp/util/scope_cleanup.h>
#include <memepp/convert/std/vector.hpp>
#include <memepp/convert/std/string.hpp>

#include <string>
#include <cstring>
#include <cstdlib>

// ============================================================================
// helpers
// ============================================================================

namespace {

// A long string that forces "user" storage when constructed via mm_from(std::string).
const char kLongString[] =
    "012345678901234567890123456789012345678901234567890123456789"
    "012345678901234567890123456789012345678901234567890123456789"
    "012345678901234567890123456789012345678901234567890123456789"
    "012345678901234567890123456789012345678901234567890123456789"
    "012345678901234567890123456789012345678901234567890123456789"
    "012345678901234567890123456789012345678901234567890123456789"
    "012345678901234567890123456789012345678901234567890123456789"
    "012345678901234567890123456789012345678901234567890123456789"
    "012345678901234567890123456789012345678901234567890123456789"
    "012345678901234567890123456789012345678901234567890123456789";

// Medium-length string that forces "medium" storage on 64-bit.
const char kMediumString[] = "01234567890123456789012345678901";

// Small string that stays "small".
const char kSmallString[] = "hello";

// Buffer data.
const uint8_t kBufData[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0x01, 0x02, 0x03 };
constexpr mmint_t kBufLen = sizeof(kBufData);

const uint8_t kBufLarge[] = {
    0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,
    0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,
    0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,
    0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,
    0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,
    0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,
    0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,
    0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,
};

// Helper: compare C string pointer with a const char* (Catch2 == compares pointers).
#define REQUIRE_CSTR_EQ(cstr, expected) \
    REQUIRE(std::strcmp((cstr), (expected)) == 0)

// --- user-storage payload with an observable destructor ---------------------
// Used to prove that export_into_dll(const&) shares the payload by
// reference-counting instead of copying it.
int g_user_destroy_count = 0;

struct UserPayload {
    char* buf;
    int   len;
};

void user_payload_destruct(void* _p)
{
    ++g_user_destroy_count;
    UserPayload* pl = static_cast<UserPayload*>(_p);
    std::free(pl->buf);
    std::free(pl);
}

const char* user_payload_data(const void* _p)
{
    return static_cast<const UserPayload*>(_p)->buf;
}

size_t user_payload_size(const void* _p)
{
    return static_cast<size_t>(static_cast<const UserPayload*>(_p)->len);
}

} // anonymous namespace

// ============================================================================
// memepp::string — import_from_dll / export_into_dll
// ============================================================================

// ---------------------------------------------------------------------------
// string_view: borrowed backing stores are copied on export; views backed by
// shared large/user storage keep that storage shared via refcount.  DLL -> Host
// import always deep-copies.  Verified with observable backing-store changes
// and data-address comparisons.
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_view DLL import — deep copies the backing store", "[dll][string_view]")
{
    char backing[16];
    std::strcpy(backing, kSmallString);

    memepp::string_view sv{ backing };

    // --- import (const&) ---
    auto imported = memepp::import_from_dll<memepp::string>(
        sv.native_handle(), MMSTR__OBJ_SIZE);
    REQUIRE(imported == kSmallString);

    // Mutating (and clobbering) the source must not reach the copy.
    std::strcpy(backing, "MUTATED");
    REQUIRE(imported == kSmallString);

    // --- import (&&): export a raw stack, then import as rvalue ---
    {
        auto raw = memepp::export_into_dll<mmstrstk_t>(imported, MMSTR__OBJ_SIZE);
        auto imported2 = memepp::import_from_dll<memepp::string>(
            std::move(raw), MMSTR__OBJ_SIZE);
        REQUIRE(imported2 == kSmallString);
    }
}

TEST_CASE("memepp::string_view DLL export — const& copies a borrowed backing store", "[dll][string_view]")
{
    char backing[16];
    std::strcpy(backing, kSmallString);

    memepp::string_view sv{ backing };

    auto stk = memepp::export_into_dll<mmstrstk_t>(sv, MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmstrstk_uninit_v0(&stk, MMSTR__OBJ_SIZE); });

    REQUIRE_CSTR_EQ(MemeString_cStr(memepp::to_pointer(stk)), kSmallString);
    REQUIRE(MemeString_byteData(memepp::to_pointer(stk)) !=
        reinterpret_cast<const mmbyte_t*>(backing));

    // A borrowed view cannot be shared across the boundary: the export owns a
    // copy, so clobbering the backing store leaves it intact.
    std::strcpy(backing, "MUTATED");
    REQUIRE_CSTR_EQ(MemeString_cStr(memepp::to_pointer(stk)), kSmallString);
}

TEST_CASE("memepp::string_view DLL export — large source shares storage", "[dll][string_view]")
{
    const memepp::string source{
        kLongString, static_cast<mmint_t>(std::strlen(kLongString)),
        memepp::string_storage_t::large };
    REQUIRE(source.storage_type() == memepp::string_storage_t::large);

    memepp::string_view sv{ source };
    REQUIRE(sv.storage_type() == memepp::string_storage_t::large);

    auto stk = memepp::export_into_dll<mmstrstk_t>(sv, MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmstrstk_uninit_v0(&stk, MMSTR__OBJ_SIZE); });

    REQUIRE_CSTR_EQ(MemeString_cStr(memepp::to_pointer(stk)), kLongString);
    REQUIRE(MemeString_byteData(memepp::to_pointer(stk)) ==
        reinterpret_cast<const mmbyte_t*>(sv.data()));
}

TEST_CASE("memepp::string_view DLL export — user source shares storage", "[dll][string_view]")
{
    auto source = mm_from(std::string{ kLongString });
    REQUIRE(source.storage_type() == memepp::string_storage_t::user);

    memepp::string_view sv{ source };
    REQUIRE(sv.storage_type() == memepp::string_storage_t::user);

    auto stk = memepp::export_into_dll<mmstrstk_t>(sv, MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmstrstk_uninit_v0(&stk, MMSTR__OBJ_SIZE); });

    REQUIRE_CSTR_EQ(MemeString_cStr(memepp::to_pointer(stk)), kLongString);
    REQUIRE(MemeString_byteData(memepp::to_pointer(stk)) ==
        reinterpret_cast<const mmbyte_t*>(sv.data()));
}

TEST_CASE("memepp::string_view DLL export — && transfers the view", "[dll][string_view]")
{
    char backing[16];
    std::strcpy(backing, kSmallString);

    memepp::string_view sv{ backing };

    auto stk = memepp::export_into_dll<mmstrstk_t>(std::move(sv), MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmstrstk_uninit_v0(&stk, MMSTR__OBJ_SIZE); });

    REQUIRE_CSTR_EQ(MemeString_cStr(memepp::to_pointer(stk)), kSmallString);
    // Swapped out of the source view.
    REQUIRE(sv.empty());
}

// ---------------------------------------------------------------------------
// TRUE small storage: an owned inline buffer, not a view.
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string DLL import/export — true small storage", "[dll][string]")
{
    memepp::string src{ kSmallString };
    REQUIRE(src.storage_type() == memepp::string_storage_t::small);

    // --- import (const&) ---
    auto imported = memepp::import_from_dll<memepp::string>(
        src.native_handle(), MMSTR__OBJ_SIZE);
    REQUIRE(imported == kSmallString);
    // Small storage is copied inline, so the copy has its own bytes.
    REQUIRE(imported.data() != src.data());

    // Mutating the source must not disturb the copy.
    src = "replaced";
    REQUIRE(imported == kSmallString);

    // --- export (const&) ---
    memepp::string exportee{ kSmallString };
    auto stk = memepp::export_into_dll<mmstrstk_t>(exportee, MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmstrstk_uninit_v0(&stk, MMSTR__OBJ_SIZE); });
    REQUIRE_CSTR_EQ(MemeString_cStr(memepp::to_pointer(stk)), kSmallString);
    REQUIRE(MemeString_storageType(memepp::to_pointer(stk)) == MemeString_StorageType_small);

    // --- export (&&) ---
    memepp::string movable{ kSmallString };
    auto stk2 = memepp::export_into_dll<mmstrstk_t>(std::move(movable), MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmstrstk_uninit_v0(&stk2, MMSTR__OBJ_SIZE); });
    REQUIRE_CSTR_EQ(MemeString_cStr(memepp::to_pointer(stk2)), kSmallString);
    REQUIRE(movable.empty());
}

TEST_CASE("memepp::string DLL import/export — medium storage", "[dll][string]")
{
    memepp::string src{ kMediumString };
    REQUIRE(src.storage_type() == memepp::string_storage_t::medium);

    // --- import (const&) ---
    auto imported = memepp::import_from_dll<memepp::string>(
        src.native_handle(), MMSTR__OBJ_SIZE);
    REQUIRE(imported == src);
    REQUIRE(imported.storage_type() == memepp::string_storage_t::medium);

    // --- import (&&): export to raw stack, then import as rvalue ---
    {
        auto raw = memepp::export_into_dll<mmstrstk_t>(imported, MMSTR__OBJ_SIZE);
        auto imported2 = memepp::import_from_dll<memepp::string>(
            std::move(raw), MMSTR__OBJ_SIZE);
        REQUIRE(imported2 == kMediumString);
        // raw was uninit'd by import(&&)
    }

    // --- export (const&) ---
    auto stk = memepp::export_into_dll<mmstrstk_t>(imported, MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmstrstk_uninit_v0(&stk, MMSTR__OBJ_SIZE); });
    REQUIRE_CSTR_EQ(MemeString_cStr(memepp::to_pointer(stk)), kMediumString);

    // --- export (&&) ---
    auto imported3 = memepp::import_from_dll<memepp::string>(
        src.native_handle(), MMSTR__OBJ_SIZE);
    auto stk2 = memepp::export_into_dll<mmstrstk_t>(std::move(imported3), MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmstrstk_uninit_v0(&stk2, MMSTR__OBJ_SIZE); });
    REQUIRE_CSTR_EQ(MemeString_cStr(memepp::to_pointer(stk2)), kMediumString);
}

TEST_CASE("memepp::string DLL import/export — user storage (deep copy verification)", "[dll][string]")
{
    auto src = mm_from(std::string{ kLongString });
    REQUIRE(src.storage_type() == memepp::string_storage_t::user);

    // --- import (const&): user -> deep copy -> becomes large ---
    auto imported = memepp::import_from_dll<memepp::string>(
        src.native_handle(), MMSTR__OBJ_SIZE);
    REQUIRE(imported == src);
    REQUIRE(imported.storage_type() == memepp::string_storage_t::large);

    // Deep copy means a NEW allocation: the data pointers must differ.
    REQUIRE(imported.data() != src.data());

    // Mutating the source must not disturb the copy.
    src = "replaced";
    REQUIRE(imported == kLongString);

    // --- import (&&): export to raw, import as rvalue ---
    {
        auto raw = memepp::export_into_dll<mmstrstk_t>(imported, MMSTR__OBJ_SIZE);
        auto imported2 = memepp::import_from_dll<memepp::string>(
            std::move(raw), MMSTR__OBJ_SIZE);
        REQUIRE(imported2 == kLongString);
        REQUIRE(imported2.storage_type() == memepp::string_storage_t::large);
        // Still a distinct allocation from the object it came from.
        REQUIRE(imported2.data() != imported.data());
    }

    // --- export (const&): large is shared, not copied ---
    const void* shared_ptr = static_cast<const void*>(imported.data());
    auto stk = memepp::export_into_dll<mmstrstk_t>(imported, MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmstrstk_uninit_v0(&stk, MMSTR__OBJ_SIZE); });
    REQUIRE_CSTR_EQ(MemeString_cStr(memepp::to_pointer(stk)), kLongString);
    REQUIRE(MemeString_storageType(memepp::to_pointer(stk)) == MemeString_StorageType_large);

    // Shared storage: the exported stack points at the SAME bytes.
    REQUIRE(static_cast<const void*>(MemeString_byteData(memepp::to_pointer(stk))) == shared_ptr);

    // Dropping our reference must not invalidate the exported stack
    // (this is what the reference count is for).
    imported = "released";
    REQUIRE_CSTR_EQ(MemeString_cStr(memepp::to_pointer(stk)), kLongString);

    // --- content preserved after import round-trip ---
    auto rt = memepp::import_from_dll<memepp::string>(stk, MMSTR__OBJ_SIZE);
    REQUIRE(rt == kLongString);
}

// ---------------------------------------------------------------------------
// export_into_dll(const&) on USER storage: shared through the refcount, not
// copied.  A copy would downgrade the object to "large"; sharing keeps "user"
// and defers the user-object destructor until the last reference is gone.
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string DLL export — user storage shares via refcount", "[dll][string]")
{
    const char text[] = "user_payload_0123456789012345678901234567890123456789";
    const int len = static_cast<int>(std::strlen(text));

    UserPayload* pl = static_cast<UserPayload*>(std::malloc(sizeof(UserPayload)));
    // +1 for the NUL so MemeString_cStr() can read the payload as a C string.
    pl->buf = static_cast<char*>(std::malloc(static_cast<size_t>(len) + 1));
    std::memcpy(pl->buf, text, static_cast<size_t>(len));
    pl->buf[len] = '\0';
    pl->len = len;

    mmstrstk_t raw;
    REQUIRE(mmstrstk_init_by_user_v0(&raw, MMSTR__OBJ_SIZE, pl,
        user_payload_destruct, user_payload_data, user_payload_size) == 0);

    g_user_destroy_count = 0;

    memepp::string src{ std::move(raw) };
    REQUIRE(src.storage_type() == memepp::string_storage_t::user);

    const void* src_ptr = static_cast<const void*>(src.data());

    // --- export (const&) on USER storage ---
    auto stk = memepp::export_into_dll<mmstrstk_t>(src, MMSTR__OBJ_SIZE);

    // Sharing keeps "user"; a deep copy would have produced "large".
    REQUIRE(MemeString_storageType(memepp::to_pointer(stk)) == MemeString_StorageType_user);

    // Same bytes: only the refcount moved.
    REQUIRE(static_cast<const void*>(MemeString_byteData(memepp::to_pointer(stk))) == src_ptr);

    // Refcount incremented, so the user object is still alive.
    REQUIRE(g_user_destroy_count == 0);

    // Releasing our own reference must leave the exported stack usable.
    src = "released";
    REQUIRE(g_user_destroy_count == 0);
    REQUIRE_CSTR_EQ(MemeString_cStr(memepp::to_pointer(stk)), text);

    // The destructor fires exactly once, when the LAST reference goes away.
    mmstrstk_uninit_v0(&stk, MMSTR__OBJ_SIZE);
    REQUIRE(g_user_destroy_count == 1);
}

TEST_CASE("memepp::string DLL import/export — vector-user storage", "[dll][string]")
{
    // user storage from std::vector<uint8_t> (distinct from std::string user)
    // must exceed medium limit (~368 bytes on 64-bit) to force user storage
    std::vector<uint8_t> data;
    for (int i = 0; i < 50; ++i)
        data.insert(data.end(), kBufLarge, kBufLarge + sizeof(kBufLarge));
    auto src = mm_from(std::move(data));
    REQUIRE(src.storage_type() == memepp::string_storage_t::user);

    // import: must deep-copy user -> large
    auto imported = memepp::import_from_dll<memepp::string>(
        src.native_handle(), MMSTR__OBJ_SIZE);
    REQUIRE(imported == src);
    REQUIRE(imported.storage_type() == memepp::string_storage_t::large);

    // export & round-trip
    auto stk = memepp::export_into_dll<mmstrstk_t>(imported, MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmstrstk_uninit_v0(&stk, MMSTR__OBJ_SIZE); });
    REQUIRE(MemeString_storageType(memepp::to_pointer(stk)) == MemeString_StorageType_large);
}

TEST_CASE("memepp::string DLL import/export — large storage (verify deep copy)", "[dll][string]")
{
    memepp::string src{ kLongString, (mmint_t)strlen(kLongString), memepp::string_storage_t::large };
    REQUIRE(src.storage_type() == memepp::string_storage_t::large);

    // --- import (const&) ---
    auto imported = memepp::import_from_dll<memepp::string>(
        src.native_handle(), MMSTR__OBJ_SIZE);
    REQUIRE(imported == src);
    REQUIRE(imported.storage_type() == memepp::string_storage_t::large);

    // Deep copy: a distinct allocation, independent of the source.
    REQUIRE(imported.data() != src.data());
    src = "replaced";
    REQUIRE(imported == kLongString);

    // --- import (&&): export to raw, import as rvalue ---
    {
        auto raw = memepp::export_into_dll<mmstrstk_t>(imported, MMSTR__OBJ_SIZE);
        auto imported2 = memepp::import_from_dll<memepp::string>(
            std::move(raw), MMSTR__OBJ_SIZE);
        REQUIRE(imported2 == kLongString);
        REQUIRE(imported2.data() != imported.data());
    }

    // --- export (const&): large shares (by design) ---
    const void* shared_ptr = static_cast<const void*>(imported.data());
    auto stk = memepp::export_into_dll<mmstrstk_t>(imported, MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmstrstk_uninit_v0(&stk, MMSTR__OBJ_SIZE); });
    REQUIRE_CSTR_EQ(MemeString_cStr(memepp::to_pointer(stk)), kLongString);
    REQUIRE(MemeString_storageType(memepp::to_pointer(stk)) == MemeString_StorageType_large);

    // Shared storage: same underlying bytes, kept alive by the refcount.
    REQUIRE(static_cast<const void*>(MemeString_byteData(memepp::to_pointer(stk))) == shared_ptr);
    imported = "released";
    REQUIRE_CSTR_EQ(MemeString_cStr(memepp::to_pointer(stk)), kLongString);
}

TEST_CASE("memepp::string DLL import/export — export&& transfers ownership", "[dll][string]")
{
    memepp::string src{ kMediumString };
    REQUIRE(!src.empty());

    auto stk = memepp::export_into_dll<mmstrstk_t>(std::move(src), MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmstrstk_uninit_v0(&stk, MMSTR__OBJ_SIZE); });

    REQUIRE_CSTR_EQ(MemeString_cStr(memepp::to_pointer(stk)), kMediumString);
    REQUIRE(src.empty());
}

// ---------------------------------------------------------------------------
// export&& per storage class: ownership moves, no copy.
// For shared storage the exported stack must own the SAME bytes the source
// used to own; for inline (small) storage the buffer is copied but the source
// is still emptied.
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string DLL export&& — large storage transfers the pointer", "[dll][string]")
{
    memepp::string src{ kLongString, (mmint_t)std::strlen(kLongString),
                        memepp::string_storage_t::large };
    REQUIRE(src.storage_type() == memepp::string_storage_t::large);

    const void* before = static_cast<const void*>(src.data());

    auto stk = memepp::export_into_dll<mmstrstk_t>(std::move(src), MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmstrstk_uninit_v0(&stk, MMSTR__OBJ_SIZE); });

    // Ownership transfer: no allocation happened, the same bytes moved over.
    REQUIRE(static_cast<const void*>(MemeString_byteData(memepp::to_pointer(stk))) == before);
    REQUIRE(MemeString_storageType(memepp::to_pointer(stk)) == MemeString_StorageType_large);
    REQUIRE(src.empty());
}

TEST_CASE("memepp::string DLL export&& — user storage transfers the pointer", "[dll][string]")
{
    auto src = mm_from(std::string{ kLongString });
    REQUIRE(src.storage_type() == memepp::string_storage_t::user);

    const void* before = static_cast<const void*>(src.data());

    auto stk = memepp::export_into_dll<mmstrstk_t>(std::move(src), MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmstrstk_uninit_v0(&stk, MMSTR__OBJ_SIZE); });

    REQUIRE(static_cast<const void*>(MemeString_byteData(memepp::to_pointer(stk))) == before);
    REQUIRE(MemeString_storageType(memepp::to_pointer(stk)) == MemeString_StorageType_user);
    REQUIRE(src.empty());
}

TEST_CASE("memepp::string DLL export&& — small storage empties the source", "[dll][string]")
{
    memepp::string src{ kSmallString };
    REQUIRE(src.storage_type() == memepp::string_storage_t::small);

    auto stk = memepp::export_into_dll<mmstrstk_t>(std::move(src), MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmstrstk_uninit_v0(&stk, MMSTR__OBJ_SIZE); });

    REQUIRE_CSTR_EQ(MemeString_cStr(memepp::to_pointer(stk)), kSmallString);
    REQUIRE(src.empty());
}

// ============================================================================
// memepp::buffer — import_from_dll / export_into_dll
// ============================================================================

TEST_CASE("memepp::buffer DLL import/export — basic", "[dll][buffer]")
{
    memepp::buffer src{ kBufData, kBufLen };
    REQUIRE(src.size() == kBufLen);

    // --- import (const&) ---
    auto imported = memepp::import_from_dll<memepp::buffer>(
        src.native_handle(), MMSTR__OBJ_SIZE);
    REQUIRE(imported == src);

    // --- import (&&) ---
    {
        auto raw = memepp::export_into_dll<mmbufstk_t>(imported, MMSTR__OBJ_SIZE);
        auto imported2 = memepp::import_from_dll<memepp::buffer>(
            std::move(raw), MMSTR__OBJ_SIZE);
        REQUIRE(imported2.size() == kBufLen);
    }

    // --- export (const&) ---
    auto stk = memepp::export_into_dll<mmbufstk_t>(imported, MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { MemeBufferStack_unInit(&stk, MMSTR__OBJ_SIZE); });
    REQUIRE(MemeBuffer_size(memepp::to_pointer(stk)) == kBufLen);

    // --- export (&&) ---
    auto imported3 = memepp::import_from_dll<memepp::buffer>(
        src.native_handle(), MMSTR__OBJ_SIZE);
    auto stk2 = memepp::export_into_dll<mmbufstk_t>(std::move(imported3), MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { MemeBufferStack_unInit(&stk2, MMSTR__OBJ_SIZE); });
    REQUIRE(MemeBuffer_size(memepp::to_pointer(stk2)) == kBufLen);
}

TEST_CASE("memepp::buffer DLL import/export — large storage (deep copy)", "[dll][buffer]")
{
    memepp::buffer src{ kBufLarge, sizeof(kBufLarge), memepp::buffer_storage_t::large };
    REQUIRE(src.storage_type() == memepp::buffer_storage_t::large);

    // --- import (const&) ---
    auto imported = memepp::import_from_dll<memepp::buffer>(
        src.native_handle(), MMSTR__OBJ_SIZE);
    REQUIRE(imported.size() == sizeof(kBufLarge));
    for (size_t i = 0; i < sizeof(kBufLarge); ++i)
        REQUIRE(imported.at(static_cast<mmint_t>(i)) == kBufLarge[i]);

    // Deep copy: a distinct allocation from the source buffer.
    REQUIRE(imported.data() != src.data());

    // --- import (&&) ---
    {
        auto raw = memepp::export_into_dll<mmbufstk_t>(imported, MMSTR__OBJ_SIZE);
        auto imported2 = memepp::import_from_dll<memepp::buffer>(
            std::move(raw), MMSTR__OBJ_SIZE);
        REQUIRE(imported2.size() == sizeof(kBufLarge));
        REQUIRE(imported2.data() != imported.data());
    }

    // --- export (const&): large shares ---
    const void* shared_ptr = static_cast<const void*>(imported.data());
    auto stk = memepp::export_into_dll<mmbufstk_t>(imported, MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { MemeBufferStack_unInit(&stk, MMSTR__OBJ_SIZE); });
    REQUIRE(MemeBuffer_size(memepp::to_pointer(stk)) == sizeof(kBufLarge));

    // Shared storage: same underlying bytes, kept alive by the refcount.
    REQUIRE(static_cast<const void*>(MemeBuffer_data(memepp::to_pointer(stk))) == shared_ptr);

    // Dropping our reference must not invalidate the exported stack.
    imported = memepp::buffer{ kBufData, kBufLen };
    REQUIRE(MemeBuffer_size(memepp::to_pointer(stk)) == sizeof(kBufLarge));
    REQUIRE(MemeBuffer_data(memepp::to_pointer(stk))[0] == kBufLarge[0]);
    REQUIRE(MemeBuffer_storageType(memepp::to_pointer(stk)) == MemeBuffer_StorageType_large);
}

TEST_CASE("memepp::buffer DLL import/export — export&& transfers ownership", "[dll][buffer]")
{
    memepp::buffer src{ kBufData, kBufLen };
    REQUIRE(!src.empty());

    auto stk = memepp::export_into_dll<mmbufstk_t>(std::move(src), MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { MemeBufferStack_unInit(&stk, MMSTR__OBJ_SIZE); });

    REQUIRE(MemeBuffer_size(memepp::to_pointer(stk)) == kBufLen);
    REQUIRE(src.empty());
}

TEST_CASE("memepp::buffer DLL export&& — large storage transfers the pointer", "[dll][buffer]")
{
    memepp::buffer src{ kBufLarge, sizeof(kBufLarge), memepp::buffer_storage_t::large };
    REQUIRE(src.storage_type() == memepp::buffer_storage_t::large);

    const void* before = static_cast<const void*>(src.data());

    auto stk = memepp::export_into_dll<mmbufstk_t>(std::move(src), MMSTR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { MemeBufferStack_unInit(&stk, MMSTR__OBJ_SIZE); });

    // Ownership transfer: no allocation happened, the same bytes moved over.
    REQUIRE(static_cast<const void*>(MemeBuffer_data(memepp::to_pointer(stk))) == before);
    REQUIRE(MemeBuffer_storageType(memepp::to_pointer(stk)) == MemeBuffer_StorageType_large);
    REQUIRE(src.empty());
}

// ============================================================================
// memepp::variant — import_from_dll / export_into_dll
// ============================================================================

TEST_CASE("memepp::variant DLL import/export — null variant", "[dll][variant]")
{
    memepp::variant src;
    REQUIRE(src.is_null());

    auto imported = memepp::import_from_dll<memepp::variant>(
        src.native_handle(), MMVAR__OBJ_SIZE);
    REQUIRE(imported.is_null());

    auto stk = memepp::export_into_dll<mmvarstk_t>(imported, MMVAR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { MemeVariantStack_unInit(&stk, MMVAR__OBJ_SIZE); });
}

TEST_CASE("memepp::variant DLL import/export — scalar types", "[dll][variant]")
{
    // int64
    {
        memepp::variant src{ static_cast<int64_t>(-42LL) };
        auto imported = memepp::import_from_dll<memepp::variant>(
            src.native_handle(), MMVAR__OBJ_SIZE);
        REQUIRE(imported.is_type(memepp::meta::typid::int64));
        REQUIRE(imported.get_or<int64_t>() == -42LL);

        auto stk = memepp::export_into_dll<mmvarstk_t>(imported, MMVAR__OBJ_SIZE);
        MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { MemeVariantStack_unInit(&stk, MMVAR__OBJ_SIZE); });
        auto rt = memepp::import_from_dll<memepp::variant>(stk, MMVAR__OBJ_SIZE);
        REQUIRE(rt.get_or<int64_t>() == -42LL);
    }

    // double
    {
        memepp::variant src{ 3.14159 };
        auto imported = memepp::import_from_dll<memepp::variant>(
            src.native_handle(), MMVAR__OBJ_SIZE);
        REQUIRE(imported.get_or<double>() == 3.14159);
    }

    // byte
    {
        memepp::variant src{ static_cast<mmbyte_t>(1) };
        auto imported = memepp::import_from_dll<memepp::variant>(
            src.native_handle(), MMVAR__OBJ_SIZE);
        REQUIRE(imported.get_or<mmbyte_t>() == 1);
    }
}

TEST_CASE("memepp::variant DLL import/export — containing string", "[dll][variant]")
{
    auto str = mm_from(std::string{ kLongString });
    memepp::variant src{ str };

    auto imported = memepp::import_from_dll<memepp::variant>(
        src.native_handle(), MMVAR__OBJ_SIZE);
    REQUIRE(imported.is_type(memepp::meta::typid::string));
    REQUIRE(imported.get_or<memepp::string>() == str);

    // export + round-trip
    auto stk = memepp::export_into_dll<mmvarstk_t>(imported, MMVAR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { MemeVariantStack_unInit(&stk, MMVAR__OBJ_SIZE); });
    auto rt = memepp::import_from_dll<memepp::variant>(stk, MMVAR__OBJ_SIZE);
    REQUIRE(rt.get_or<memepp::string>() == str);
}

TEST_CASE("memepp::variant DLL import/export — containing buffer", "[dll][variant]")
{
    memepp::buffer buf{ kBufData, kBufLen };
    memepp::variant src{ buf };

    auto imported = memepp::import_from_dll<memepp::variant>(
        src.native_handle(), MMVAR__OBJ_SIZE);
    REQUIRE(imported.is_type(memepp::meta::typid::buffer));
    auto out = imported.get_or<memepp::buffer>();
    REQUIRE(out.size() == kBufLen);
    for (mmint_t i = 0; i < static_cast<mmint_t>(kBufLen); ++i)
        REQUIRE(out.at(i) == kBufData[i]);

    // export &&
    auto stk = memepp::export_into_dll<mmvarstk_t>(std::move(imported), MMVAR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { MemeVariantStack_unInit(&stk, MMVAR__OBJ_SIZE); });
}

TEST_CASE("memepp::variant DLL import/export — export&& transfers ownership", "[dll][variant]")
{
    memepp::variant src{ static_cast<int64_t>(99LL) };
    auto stk = memepp::export_into_dll<mmvarstk_t>(std::move(src), MMVAR__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { MemeVariantStack_unInit(&stk, MMVAR__OBJ_SIZE); });

    REQUIRE(src.is_null());
    auto rt = memepp::import_from_dll<memepp::variant>(stk, MMVAR__OBJ_SIZE);
    REQUIRE(rt.get_or<int64_t>() == 99LL);
}

// ============================================================================
// memepp::varts — import_from_dll / export_into_dll
// ============================================================================

TEST_CASE("memepp::varts DLL import/export — basic round-trip", "[dll][varts]")
{
    memepp::variant var{ static_cast<int64_t>(123LL) };
    memepp::varts src{ var, 1700000000LL, static_cast<int8_t>(1) };

    // --- import (const&) ---
    auto imported = memepp::import_from_dll<memepp::varts>(
        src.native_handle(), MMVTS__OBJ_SIZE);
    REQUIRE(imported.timestamp() == 1700000000LL);
    REQUIRE(imported.userdata() == 1);
    REQUIRE(imported.var().is_type(memepp::meta::typid::int64));
    REQUIRE(imported.var().get_or<int64_t>() == 123LL);

    // --- export (const&) ---
    auto stk = memepp::export_into_dll<mmvtsstk_t>(imported, MMVTS__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmvarstk_uninit(&stk.var, MMVAR__OBJ_SIZE); });
    REQUIRE(stk.ts == 1700000000ULL);
    REQUIRE(stk.userdata == 1);
    auto rt_var = memepp::import_from_dll<memepp::variant>(stk.var, MMVAR__OBJ_SIZE);
    REQUIRE(rt_var.get_or<int64_t>() == 123LL);
}

TEST_CASE("memepp::varts DLL import/export — nested string variant", "[dll][varts]")
{
    auto str = mm_from(std::string{ kLongString });
    memepp::variant var{ str };
    memepp::varts src{ var, 1700000000LL, static_cast<int8_t>(0) };

    // --- import (const&) ---
    auto imported = memepp::import_from_dll<memepp::varts>(
        src.native_handle(), MMVTS__OBJ_SIZE);
    REQUIRE(imported.timestamp() == 1700000000LL);
    REQUIRE(imported.userdata() == 0);
    REQUIRE(imported.var().get_or<memepp::string>() == str);

    // --- export (const&) ---
    auto stk = memepp::export_into_dll<mmvtsstk_t>(imported, MMVTS__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmvarstk_uninit(&stk.var, MMVAR__OBJ_SIZE); });
    REQUIRE(stk.ts == 1700000000ULL);
    auto rt_var = memepp::import_from_dll<memepp::variant>(stk.var, MMVAR__OBJ_SIZE);
    REQUIRE(rt_var.get_or<memepp::string>() == str);

    // --- export (&&) ---
    auto imported2 = memepp::import_from_dll<memepp::varts>(
        src.native_handle(), MMVTS__OBJ_SIZE);
    auto stk2 = memepp::export_into_dll<mmvtsstk_t>(std::move(imported2), MMVTS__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmvarstk_uninit(&stk2.var, MMVAR__OBJ_SIZE); });
    auto rt_var2 = memepp::import_from_dll<memepp::variant>(stk2.var, MMVAR__OBJ_SIZE);
    REQUIRE(rt_var2.get_or<memepp::string>() == str);
}

TEST_CASE("memepp::varts DLL import/export — export&& transfers ownership", "[dll][varts]")
{
    memepp::variant var{ static_cast<double>(2.71828) };
    memepp::varts src{ var, 1700000000LL, static_cast<int8_t>(7) };

    auto stk = memepp::export_into_dll<mmvtsstk_t>(std::move(src), MMVTS__OBJ_SIZE);
    MEGOPP_UTIL__ON_SCOPE_CLEANUP([&]() { mmvarstk_uninit(&stk.var, MMVAR__OBJ_SIZE); });
    REQUIRE(stk.ts == 1700000000ULL);
    REQUIRE(stk.userdata == 7);

    auto rt_var = memepp::import_from_dll<memepp::variant>(stk.var, MMVAR__OBJ_SIZE);
    REQUIRE(rt_var.get_or<double>() == 2.71828);

    // The source must be left in a consistent empty state: variant cleared,
    // timestamp marked invalid, userdata zeroed.
    REQUIRE(src.var().is_null());
    REQUIRE(src.timestamp() == -1);
    REQUIRE(!src.is_ts_valid());
    REQUIRE(src.userdata() == 0);
}

TEST_CASE("memepp::varts DLL import/export — import rvalue", "[dll][varts]")
{
    // String payload so the refcount path is exercised, not just a scalar.
    auto str = mm_from(std::string{ kLongString });
    memepp::variant var{ str };
    memepp::varts src{ var, 1700000000LL, static_cast<int8_t>(3) };

    // Produce the raw struct through the public export path.  memcpy'ing a live
    // varts would duplicate the payload without touching the refcount, so the
    // export && overload is used to move ownership into the raw struct instead.
    // The import below deep-copies the nested variant and uninit's the source
    // itself, so the caller must not uninit raw.var afterwards.
    auto raw = memepp::export_into_dll<mmvtsstk_t>(std::move(src), MMVTS__OBJ_SIZE);

    // Moving out through export must leave the source cleared.
    REQUIRE(src.var().is_null());

    auto imported = memepp::import_from_dll<memepp::varts>(
        std::move(raw), MMVTS__OBJ_SIZE);

    REQUIRE(imported.timestamp() == 1700000000LL);
    REQUIRE(imported.userdata() == 3);
    REQUIRE(imported.var().get_or<memepp::string>() == str);
}

// ============================================================================
// ABI contract: import_from_dll must deep-copy, never share with the exporter
// ============================================================================

namespace {

struct VartsUserPayload
{
    std::string bytes;
};

int g_varts_user_destructs = 0;

void varts_user_destruct(void* _obj)
{
    (void)_obj;
    ++g_varts_user_destructs;
}

const char* varts_user_data(const void* _obj)
{
    return static_cast<const VartsUserPayload*>(_obj)->bytes.data();
}

size_t varts_user_size(const void* _obj)
{
    return static_cast<const VartsUserPayload*>(_obj)->bytes.size();
}

} // namespace

TEST_CASE("memepp::varts DLL import — large payload is deep-copied", "[dll][varts]")
{
    /* 1000 bytes: above the default medium limit, so the nested string really
     * lands in the reference-counted "large" tier.  A 200-byte payload would
     * stay "medium", whose copy path deep-copies anyway and would prove
     * nothing about the refcounted tiers. */
    std::string bytes(1000, 'L');
    auto str = mm_from(bytes);

    /* Precondition: the payload uses a shared (large or user) storage tier. */
    REQUIRE(MemeString_isSharedStorageTypes(memepp::to_pointer(str.native_handle())) == 1);

    const MemeByte_t* src_data = MemeString_byteData(memepp::to_pointer(str.native_handle()));

    memepp::variant var{ str };
    memepp::varts src{ var, 1700000000LL, static_cast<int8_t>(9) };

    /* --- import (const&) --- */
    auto imported = memepp::import_from_dll<memepp::varts>(
        src.native_handle(), MMVTS__OBJ_SIZE);
    auto imported_str = imported.var().get_or<memepp::string>();

    REQUIRE(imported_str == str);
    REQUIRE(imported.timestamp() == 1700000000LL);
    REQUIRE(imported.userdata() == 9);
    /* Same value, different buffer: the bytes were copied, not shared. */
    REQUIRE(MemeString_byteData(memepp::to_pointer(imported_str.native_handle())) != src_data);

    /* --- import (&&) --- */
    auto raw = memepp::export_into_dll<mmvtsstk_t>(std::move(src), MMVTS__OBJ_SIZE);
    auto imported2 = memepp::import_from_dll<memepp::varts>(std::move(raw), MMVTS__OBJ_SIZE);
    auto imported2_str = imported2.var().get_or<memepp::string>();

    REQUIRE(imported2_str == str);
    REQUIRE(MemeString_byteData(memepp::to_pointer(imported2_str.native_handle())) != src_data);
    /* raw.var was released by the && import; uninit'ing it here would double
     * release, so the raw struct is simply dropped. */
}

TEST_CASE("memepp::varts DLL import — user-tier payload becomes host-owned", "[dll][varts]")
{
    g_varts_user_destructs = 0;

    /* Declared before every owner so it outlives the reference block that
     * points back at it. */
    VartsUserPayload payload;
    payload.bytes.assign(200, 'U');

    MemeStringStack_t handle;
    REQUIRE(MemeStringStack_initTakeOverUserObject(
                &handle, MEME_STRING__OBJECT_SIZE,
                &payload, varts_user_destruct, varts_user_data, varts_user_size) == 0);

    {
        /* The const& constructor shares the refcounted user block, so both
         * holders see the same bytes. */
        memepp::string owned(handle);
        REQUIRE(owned.storage_type() == memepp::string_storage_t::user);
        REQUIRE(MemeString_byteData(memepp::to_pointer(owned.native_handle()))
                == MemeString_byteData(memepp::to_pointer(handle)));

        /* Drop the raw handle's reference; `owned` is the only owner left. */
        MemeStringStack_unInit(&handle, MEME_STRING__OBJECT_SIZE);

        memepp::variant var{ owned };
        memepp::varts src{ var, 1700000000LL, static_cast<int8_t>(5) };

        auto imported = memepp::import_from_dll<memepp::varts>(
            src.native_handle(), MMVTS__OBJ_SIZE);
        auto imported_str = imported.var().get_or<memepp::string>();

        /* The imported copy must no longer touch the exporter's user object.
         * If it did, both reading it and releasing it would call the exporting
         * module's data_fn_/destruct_fn_ -- precisely the use-after-unload this
         * ABI contract exists to prevent. */
        REQUIRE(MemeString_storageType(memepp::to_pointer(imported_str.native_handle()))
                != MemeString_StorageType_user);
        REQUIRE(imported_str == owned);
        REQUIRE(imported.timestamp() == 1700000000LL);
        REQUIRE(imported.userdata() == 5);

        /* Importing must not have destroyed the original user object. */
        REQUIRE(g_varts_user_destructs == 0);
    }

    /* Every owner is gone: the user object is released exactly once. */
    REQUIRE(g_varts_user_destructs == 1);
}

// ============================================================================
// R09: size validation on cross-DLL boundaries
// ============================================================================

TEST_CASE("memepp DLL import rejects foreign-footprint stack objects", "[dll][size]")
{
    SECTION("string foreign footprint")
    {
        memepp::string src("hello");
        mmstrstk_t raw = src.native_handle();
        raw.byte[0] = static_cast<MemeByte_t>(MMSTR__OBJ_REG_SIZE + 1);

        auto imported = memepp::import_from_dll<memepp::string>(raw, MMSTR__OBJ_SIZE);
        REQUIRE(imported.empty());
        REQUIRE(imported.size() == 0);
    }

    SECTION("buffer foreign footprint")
    {
        memepp::buffer src(kBufData, kBufLen);
        mmbufstk_t raw = src.native_handle();
        raw.byte[0] = static_cast<MemeByte_t>(MMSTR__OBJ_REG_SIZE + 1);

        auto imported = memepp::import_from_dll<memepp::buffer>(raw, MMSTR__OBJ_SIZE);
        REQUIRE(imported.empty());
        REQUIRE(imported.size() == 0);
    }

    SECTION("variant foreign footprint")
    {
        memepp::variant src{ static_cast<int64_t>(42) };
        mmvarstk_t raw = src.native_handle();
        raw.data[0] = static_cast<uint8_t>((raw.data[0] & 0x80) | 5);

        auto imported = memepp::import_from_dll<memepp::variant>(raw, MMVAR__OBJ_SIZE);
        REQUIRE(imported.is_null());
    }

    SECTION("varts foreign nested variant")
    {
        memepp::variant var{ static_cast<int64_t>(42) };
        memepp::varts src{ var, 1700000000LL, static_cast<int8_t>(1) };
        mmvtsstk_t raw = src.native_handle();
        raw.var.data[0] = static_cast<uint8_t>((raw.var.data[0] & 0x80) | 5);

        auto imported = memepp::import_from_dll<memepp::varts>(raw, MMVTS__OBJ_SIZE);
        REQUIRE(imported.var().is_null());
    }
}

TEST_CASE("memepp DLL export rvalue with bad struct size does not swap", "[dll][size]")
{
    SECTION("string")
    {
        memepp::string src("abc");
        mmstrstk_t raw = memepp::export_into_dll<mmstrstk_t>(std::move(src), 1);
        REQUIRE(MemeStringStack_objSize(&raw) == static_cast<int>(MMSTR__OBJ_SIZE));
        REQUIRE(MemeString_byteSize((mmstr_cptr_t)&raw) == 0);
        REQUIRE(MemeStringStack_unInit(&raw, MMSTR__OBJ_SIZE) == 0);
        REQUIRE(src.size() == 3);
        REQUIRE_CSTR_EQ(src.c_str(), "abc");
    }

    SECTION("buffer")
    {
        memepp::buffer src(kBufData, kBufLen);
        mmbufstk_t raw = memepp::export_into_dll<mmbufstk_t>(std::move(src), 1);
        REQUIRE(MemeBufferStack_objSize(&raw) == static_cast<int>(MMSTR__OBJ_SIZE));
        REQUIRE(MemeBuffer_size((mmbuf_cptr_t)&raw) == 0);
        REQUIRE(MemeBufferStack_unInit(&raw, MMSTR__OBJ_SIZE) == 0);
        REQUIRE(src.size() == static_cast<size_t>(kBufLen));
    }

    SECTION("variant")
    {
        memepp::variant src{ static_cast<int64_t>(42) };
        mmvarstk_t raw = memepp::export_into_dll<mmvarstk_t>(std::move(src), 1);
        REQUIRE(MemeVariantStack_objSize(&raw) == static_cast<int>(MMVAR__OBJ_SIZE));
        REQUIRE(MemeVariantStack_isNull(&raw, MMVAR__OBJ_SIZE) != 0);
        REQUIRE(MemeVariantStack_unInit(&raw, MMVAR__OBJ_SIZE) == 0);
        REQUIRE(src.is_type(memepp::meta::typid::int64));
        REQUIRE(src.get_or<int64_t>() == 42);
    }
}

TEST_CASE("memepp varts import/export rejects bad struct size", "[dll][size][varts]")
{
    memepp::variant var{ static_cast<int64_t>(123) };
    memepp::varts src{ var, 1700000000LL, static_cast<int8_t>(1) };

    auto imported = memepp::import_from_dll<memepp::varts>(src.native_handle(), 1);
    REQUIRE(imported.var().is_null());
    REQUIRE(src.timestamp() == 1700000000LL);

    auto raw = memepp::export_into_dll<mmvtsstk_t>(src, 1);
    REQUIRE(raw.ts == MMVTS__TS_INVALID);
    REQUIRE(MemeVariantStack_isNull(&raw.var, MMVAR__OBJ_SIZE) != 0);
    REQUIRE(MemeVariantStack_unInit(&raw.var, MMVAR__OBJ_SIZE) == 0);
    REQUIRE(src.timestamp() == 1700000000LL);
    REQUIRE(src.var().get_or<int64_t>() == 123);
}
