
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

    // repeat always goes through MemeVariableBuffer, whose releaseToString
    // promotes medium storage to large by design — so a 50-byte result is
    // large, never medium. Covers the mid-size range between small and large.
    auto medium_str = memepp::string::repeat("12345", 10); // 50 chars
    REQUIRE(medium_str.size() == 50);
    REQUIRE(medium_str.storage_type() == memepp::string_storage_t::large);

    // multi-byte (UTF-8) input — byte-level repeat
    // Use hex escapes to avoid MSVC codepage 936 (GBK) mangling UTF-8 literals
    auto mb_str = memepp::string::repeat("\xe4\xbd\xa0\xe5\xa5\xbd", 3); // "你好" = 6 bytes, result = 18 bytes
    REQUIRE(mb_str.size() == 18);
    REQUIRE(mb_str == "\xe4\xbd\xa0\xe5\xa5\xbd\xe4\xbd\xa0\xe5\xa5\xbd\xe4\xbd\xa0\xe5\xa5\xbd");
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
