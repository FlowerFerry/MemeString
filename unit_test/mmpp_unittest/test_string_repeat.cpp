
#include <catch2/catch.hpp>

#include <memepp/string_view.hpp>
#include <memepp/string.hpp>
#include <memepp/convert/std/string.hpp>
#include <meme/string.h>
#include <cstring>
#include <string>
#include <vector>

TEST_CASE("memepp::string repeat", "[string]")
{
    mgec_t ec;
    mmstrstk_t stk01_01;

    ec = MemeStringStack_getRepeat_v2(&stk01_01, MMSTR__OBJ_SIZE, -1, "123", -1);

    REQUIRE(ec == MGEC__OK);
    REQUIRE(strcmp(MemeString_cStr((mmstr_cptr_t)&stk01_01), "") == 0);

    mmstrstk_uninit_v0(&stk01_01, MMSTR__OBJ_SIZE);

    ec = MemeStringStack_getRepeat_v2(&stk01_01, MMSTR__OBJ_SIZE, 0, "123", -1);

    REQUIRE(ec == MGEC__OK);
    REQUIRE(strcmp(MemeString_cStr((mmstr_cptr_t)&stk01_01), "") == 0);

    mmstrstk_uninit_v0(&stk01_01, MMSTR__OBJ_SIZE);

    ec = MemeStringStack_getRepeat_v2(&stk01_01, MMSTR__OBJ_SIZE, 1, "123", -1);

    REQUIRE(ec == MGEC__OK);
    REQUIRE(strcmp(MemeString_cStr((mmstr_cptr_t)&stk01_01), "123") == 0);

    mmstrstk_uninit_v0(&stk01_01, MMSTR__OBJ_SIZE);

    ec = MemeStringStack_getRepeat_v2(&stk01_01, MMSTR__OBJ_SIZE, 2, "123", -1);

    REQUIRE(ec == MGEC__OK);
    REQUIRE(strcmp(MemeString_cStr((mmstr_cptr_t)&stk01_01), "123123") == 0);

    mmstrstk_uninit_v0(&stk01_01, MMSTR__OBJ_SIZE);

    ec = MemeStringStack_getRepeat_v2(&stk01_01, MMSTR__OBJ_SIZE, 1, "123", 0);

    REQUIRE(ec == MGEC__OK);
    REQUIRE(strcmp(MemeString_cStr((mmstr_cptr_t)&stk01_01), "") == 0);

    mmstrstk_uninit_v0(&stk01_01, MMSTR__OBJ_SIZE);

    ec = MemeStringStack_getRepeat_v2(&stk01_01, MMSTR__OBJ_SIZE, 2, NULL, 3);

    REQUIRE(ec == MGEC__OK);
    REQUIRE(strcmp(MemeString_cStr((mmstr_cptr_t)&stk01_01), "") == 0);

    mmstrstk_uninit_v0(&stk01_01, MMSTR__OBJ_SIZE);
}

TEST_CASE("memepp::string static repeat", "[string]")
{
    // basic repeat
    auto repeated = memepp::string::repeat("Ab", 3);
    REQUIRE(repeated == "AbAbAb");
    REQUIRE(repeated.size() == 6);
    REQUIRE(repeated.storage_type() == memepp::string_storage_t::small); // assuming small size

    // repeat with count 0 or 1
    REQUIRE(memepp::string::repeat("Cd", 0) == "");
    REQUIRE(memepp::string::repeat("Ef", 1) == "Ef");

    // repeat empty string
    REQUIRE(memepp::string::repeat("", 5) == "");

    // long repeat to test large storage
    auto long_str = memepp::string::repeat("1234567890", 100); // 1000 chars
    REQUIRE(long_str.size() == 1000);
    REQUIRE(long_str.storage_type() == memepp::string_storage_t::large);
    REQUIRE(long_str.starts_with("12345678901234567890"));

    // negative count — should return empty string (consistent with C layer)
    REQUIRE(memepp::string::repeat("Ab", -1) == "");
    REQUIRE(memepp::string::repeat("Ab", static_cast<memepp::string::size_type>(-100)) == "");

    // Repeat preserves the historical promotion to shared storage above SSO.
    auto medium_str = memepp::string::repeat("12345", 10); // 50 chars
    REQUIRE(medium_str.size() == 50);
    REQUIRE(medium_str.storage_type() == memepp::string_storage_t::large);

    // multi-byte (UTF-8) input — byte-level repeat
    // Use hex escapes to avoid MSVC codepage 936 (GBK) mangling UTF-8 literals
    auto mb_str = memepp::string::repeat("\xe4\xbd\xa0\xe5\xa5\xbd", 3); // "你好" = 6 bytes, result = 18 bytes
    REQUIRE(mb_str.size() == 18);
    REQUIRE(mb_str == "\xe4\xbd\xa0\xe5\xa5\xbd\xe4\xbd\xa0\xe5\xa5\xbd\xe4\xbd\xa0\xe5\xa5\xbd");
}

TEST_CASE("Repeat fills the exact byte range across storage boundaries", "[string][repeat]")
{
    const mmint_t limit = MemeStringOption_getStorageSmallLimit();
    const mmint_t counts[] = { 1, 3, 7, limit - 1, limit, limit + 1, 63, 65, 4096 };
    const std::string patterns[] = {
        std::string(1, '\0'), std::string(1, '\xff'), std::string("a\0b\0\0", 5)
    };
    for (const auto& pattern : patterns) {
        for (const auto count : counts) {
            INFO("pattern size " << pattern.size() << ", count " << count);
            std::string expected;
            for (mmint_t i = 0; i < count; ++i)
                expected += pattern;
            auto result = memepp::string::repeat(
                memepp::string_view(pattern.data(), static_cast<mmint_t>(pattern.size())), count);
            REQUIRE(result.size() == static_cast<mmint_t>(expected.size()));
            CHECK(std::memcmp(result.data(), expected.data(), expected.size()) == 0);
            CHECK(result.data()[result.size()] == '\0');
            CHECK(result.storage_type() == (result.size() <= limit
                ? memepp::string_storage_t::small : memepp::string_storage_t::large));
        }
    }
}

TEST_CASE("Repeat checks size before allocating and leaves valid output empty on failure",
          "[string][repeat]")
{
    mmstrstk_t out;
    const auto str = reinterpret_cast<mmstr_cptr_t>(&out);
    REQUIRE(MemeStringStack_getRepeat_v2(&out, MMSTR__OBJ_SIZE, 32, "ab", -1) == 0);
    const auto limit = MemeString_maxByteSize(str);
    REQUIRE(limit < INTPTR_MAX);

    // One byte over the storage limit, then a product that would overflow.
    REQUIRE(MemeStringStack_getRepeat_v2(&out, 0, limit + 1, "x", 1) == MGEC__2BIG);
    CHECK(MemeString_byteSize(str) == 0);
    REQUIRE(MemeStringStack_getRepeat_v2(&out, -1, INTPTR_MAX, "abc", -1) == MGEC__2BIG);
    CHECK(MemeString_byteSize(str) == 0);
    REQUIRE(mmstrstk_uninit(&out) == 0);

    REQUIRE(MemeStringStack_getRepeat_v2(&out, MMSTR__OBJ_SIZE, INTPTR_MAX, "", -1) == 0);
    CHECK(MemeString_byteSize(str) == 0);
    REQUIRE(MemeStringStack_getRepeat_v2(&out, 0, 3, "xy", -1) == 0);
    CHECK(std::strcmp(MemeString_cStr(str), "xyxyxy") == 0);
    REQUIRE(mmstrstk_uninit(&out) == 0);
}

TEST_CASE("Repeat respects the caller's declared storage size", "[string][repeat]")
{
    struct {
        mmstrstk_t str;
        mmint_t guard;
    } out;
    std::memset(&out, 0x5a, sizeof(out));
    unsigned char snapshot[sizeof(out)];
    std::memcpy(snapshot, &out, sizeof(out));
    REQUIRE(MemeStringStack_getRepeat_v2(&out.str, MMSTR__OBJ_SIZE - 1, 50, "x", 1)
        == MGEC__INVAL);
    CHECK(std::memcmp(snapshot, &out, sizeof(out)) == 0);
    const auto guard = out.guard;
    REQUIRE(MemeStringStack_getRepeat_v2(&out.str, sizeof(out), 50, "x", 1) == 0);
    CHECK(out.guard == guard);
    CHECK(MemeStringStack_objSize(&out.str) == MMSTR__OBJ_SIZE);
    REQUIRE(mmstrstk_uninit(&out.str) == 0);
}

TEST_CASE("memepp::string repeat - user storage", "[string]")
{
    const mmint_t mediumLimit = MemeStringOption_getStorageMediumLimit();
    std::string data(mediumLimit + 100, 'X');
    memepp::string user_str = memepp::from(std::move(data));
    REQUIRE(user_str.storage_type() == memepp::string_storage_t::user);

    memepp::string result = user_str.repeat(2);
    REQUIRE(result.size() == user_str.size() * 2);
}

TEST_CASE("memepp::string repeat - view storage", "[string]")
{
    const char* src = "ABC";
    mmstrstk_t view_str;
    int rc = MemeStringViewUnsafeStack_init(&view_str, sizeof(view_str),
        reinterpret_cast<const uint8_t*>(src), -1);
    REQUIRE(rc == 0);
    REQUIRE(MemeString_storageType((mmstr_cptr_t)&view_str) == MemeString_UnsafeStorageType_view);

    memepp::string_view sv(
        reinterpret_cast<const char*>(MemeString_byteData((mmstr_cptr_t)&view_str)),
        MemeString_byteSize((mmstr_cptr_t)&view_str));
    memepp::string result = sv.repeat(3);
    REQUIRE(result == "ABCABCABC");

    MemeStringStack_unInit(&view_str, sizeof(view_str));
}

// ============================================================================
// R06: repeat must preserve trailing NUL bytes
// ============================================================================

namespace {

std::string r06_repeat_pattern(size_t _size)
{
    std::string s;
    for (size_t i = 0; i < _size; ++i)
        s.push_back(static_cast<char>('a' + (i % 26)));
    return s;
}

std::vector<std::string> r06_repeat_cases(long _small_limit)
{
    std::vector<std::string> cases;
    cases.push_back(std::string("A\0", 2));
    cases.push_back(std::string("A\0B\0", 4));
    cases.push_back(std::string(4, '\0'));
    cases.push_back(std::string("AB\0\0\0", 5));

    std::string small = r06_repeat_pattern(static_cast<size_t>(_small_limit - 1));
    small[small.size() - 1] = '\0';
    small[small.size() - 2] = '\0';
    cases.push_back(small);

    std::string medium = r06_repeat_pattern(static_cast<size_t>(_small_limit + 10));
    medium[5] = '\0';
    medium[medium.size() - 1] = '\0';
    medium[medium.size() - 2] = '\0';
    cases.push_back(medium);
    return cases;
}

} // namespace

TEST_CASE("memepp::string repeat preserves trailing NUL bytes (R06)",
          "[string][repeat]")
{
    const long limit = static_cast<long>(MemeStringOption_getStorageSmallLimit());
    const std::vector<std::string> cases = r06_repeat_cases(limit);

    for (size_t i = 0; i < cases.size(); ++i)
    {
        const std::string& content = cases[i];
        const std::string expected = content + content;

        INFO("R06 repeat case " << i << " (content size=" << content.size() << ")");
        memepp::string s(content.data(),
            static_cast<memepp::string::size_type>(content.size()));
        memepp::string r = s.repeat(2);

        CHECK(r.size() == static_cast<memepp::string::size_type>(expected.size()));
        if (r.size() == static_cast<memepp::string::size_type>(expected.size()))
            CHECK(std::memcmp(r.data(), expected.data(), expected.size()) == 0);
    }
}
