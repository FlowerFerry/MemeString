
#include <catch2/catch.hpp>
#include <memepp/string.hpp>
#include <memepp/convert/std/string.hpp>
#include <meme/string.h>
#include <cstring>
#include <string>
#include <vector>
#include <megopp/util/scope_cleanup.h>

TEST_CASE("memepp::string replace", "[string]")
{
    memepp::string str01_01 { "Hello, World!" };
    memepp::string str01_02 { "World" };

    auto str01_03 = str01_01.replace("World", "Universe");
    REQUIRE(str01_03 == "Hello, Universe!");

    auto str01_04 = str01_01.replace("l", "L");
    REQUIRE(str01_04 == "HeLLo, WorLd!");

    auto str01_05 = str01_04.replace("o", "O");
    REQUIRE(str01_05 == "HeLLO, WOrLd!");
}

TEST_CASE("memepp::string replace - from not found returns original", "[string]")
{
    memepp::string s = "Hello, World!";

    auto r = s.replace("xyz", "ABC");
    REQUIRE(r == "Hello, World!");
    REQUIRE(r.size() == s.size());
}

TEST_CASE("memepp::string replace - empty 'to' deletes occurrences", "[string]")
{
    memepp::string s = "aXbXcX";

    auto r = s.replace("X", "");
    REQUIRE(r == "abc");
    REQUIRE(r.size() == 3);
}

TEST_CASE("memepp::string replace - empty 'from' is safe", "[string]")
{
    memepp::string s = "Hello";

    auto r = s.replace("", "X");
    REQUIRE(r == "Hello");
}

TEST_CASE("memepp::string replace - replace entire string", "[string]")
{
    memepp::string s = "abc";

    auto r = s.replace("abc", "xyz");
    REQUIRE(r == "xyz");
}

TEST_CASE("memepp::string replace - multiple non-overlapping occurrences", "[string]")
{
    memepp::string s = "aababab";

    auto r = s.replace("ab", "CD");
    REQUIRE(r == "aCDCDCD");
}

TEST_CASE("memepp::string replace - on empty string", "[string]")
{
    memepp::string empty;

    auto r = empty.replace("a", "b");
    REQUIRE(r == "");
    REQUIRE(r.empty());
}

// ---------------------------------------------------------------------------
// string::replace -- count parameter (unlimited: count=0 and count=-1)
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string replace - count=0 unlimited", "[string]")
{
    memepp::string s = "aa_aa_aa";
    auto r = s.replace("_", "-", 0);
    REQUIRE(r == "aa-aa-aa");
}

TEST_CASE("memepp::string replace - count=-1 unlimited", "[string]")
{
    memepp::string s = "aa_aa_aa";
    auto r = s.replace("_", "-", -1);
    REQUIRE(r == "aa-aa-aa");
}

TEST_CASE("memepp::string replace - positive finite count", "[string]")
{
    memepp::string s = "aa_aa_aa";

    // count=1: replace first occurrence only
    REQUIRE(s.replace("_", "-", 1) == "aa-aa_aa");
    // count=2: exactly matches occurrence count
    REQUIRE(s.replace("_", "-", 2) == "aa-aa-aa");
    // count=3: more than occurrences -> same as unlimited
    REQUIRE(s.replace("_", "-", 3) == "aa-aa-aa");
    // count=10: far more than occurrences -> same as unlimited
    REQUIRE(s.replace("_", "-", 10) == "aa-aa-aa");
}

// ---------------------------------------------------------------------------
// string::replace -- boundary and edge cases
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string replace - from==to is no-op", "[string]")
{
    memepp::string s = "Hello, World!";
    auto r = s.replace("World", "World");
    REQUIRE(r == "Hello, World!");
}

TEST_CASE("memepp::string replace - replace with longer string", "[string]")
{
    memepp::string s = "Hello, World!";
    auto r = s.replace("World", "Beautiful World");
    REQUIRE(r == "Hello, Beautiful World!");
}

TEST_CASE("memepp::string replace - replace with shorter string (delete)", "[string]")
{
    memepp::string s = "Hello, Beautiful World!";
    auto r = s.replace("Beautiful ", "");
    REQUIRE(r == "Hello, World!");
}

TEST_CASE("memepp::string replace - pattern at beginning", "[string]")
{
    memepp::string s = "Hello, World!";
    auto r = s.replace("Hello", "Hi");
    REQUIRE(r == "Hi, World!");
}

TEST_CASE("memepp::string replace - pattern at end", "[string]")
{
    memepp::string s = "Hello, World!";
    auto r = s.replace("World!", "Earth!");
    REQUIRE(r == "Hello, Earth!");
}

TEST_CASE("memepp::string replace - overlapping pattern not re-matched", "[string]")
{
    memepp::string s = "aaa";
    auto r = s.replace("aa", "a");
    REQUIRE(r == "aa");
}

TEST_CASE("memepp::string replace - empty from and empty to on non-empty", "[string]")
{
    memepp::string s = "Hello";
    auto r = s.replace("", "");
    REQUIRE(r == "Hello");
}

TEST_CASE("memepp::string replace - empty from and empty to on empty", "[string]")
{
    memepp::string empty;
    auto r = empty.replace("", "");
    REQUIRE(r.empty());
}

TEST_CASE("memepp::string replace - result independent of source lifetime", "[string]")
{
    memepp::string result;
    {
        memepp::string s = "Hello, World!";
        result = s.replace("World", "Universe");
    }
    REQUIRE(result == "Hello, Universe!");
}

TEST_CASE("memepp::string replace - user storage", "[string]")
{
    const mmint_t mediumLimit = MemeStringOption_getStorageMediumLimit();
    std::string data(mediumLimit + 100, 'A');
    data[50] = 'X';
    data[51] = 'X';
    memepp::string user_str = memepp::from(std::move(data));
    REQUIRE(user_str.storage_type() == memepp::string_storage_t::user);

    memepp::string result = user_str.replace("XX", "YY");
    REQUIRE(result.size() == user_str.size());
    REQUIRE(result.find("YY") == 50);
    REQUIRE(result.find("XX") == memepp::string::npos);
}

TEST_CASE("memepp::string replace - view storage", "[string]")
{
    const char* src = "Hello World";
    mmstrstk_t view_str;
    int rc = MemeStringViewUnsafeStack_init(&view_str, sizeof(view_str),
        reinterpret_cast<const uint8_t*>(src), -1);
    REQUIRE(rc == 0);
    REQUIRE(MemeString_storageType((mmstr_cptr_t)&view_str) == MemeString_UnsafeStorageType_view);

    memepp::string_view sv(
        reinterpret_cast<const char*>(MemeString_byteData((mmstr_cptr_t)&view_str)),
        MemeString_byteSize((mmstr_cptr_t)&view_str));
    memepp::string result = sv.replace("World", "Universe");
    REQUIRE(result == "Hello Universe");

    MemeStringStack_unInit(&view_str, sizeof(view_str));
}

// ============================================================================
// R06: replace must preserve trailing NUL bytes
// ============================================================================

namespace {

std::string r06_replace_pattern(size_t _size)
{
    std::string s;
    for (size_t i = 0; i < _size; ++i)
        s.push_back(static_cast<char>('a' + (i % 26)));
    return s;
}

std::vector<std::string> r06_replace_cases(long _small_limit)
{
    std::vector<std::string> cases;
    cases.push_back(std::string("A\0", 2));
    cases.push_back(std::string("A\0B\0", 4));
    cases.push_back(std::string(4, '\0'));
    cases.push_back(std::string("AB\0\0\0", 5));

    std::string small = r06_replace_pattern(static_cast<size_t>(_small_limit - 1));
    small[small.size() - 1] = '\0';
    small[small.size() - 2] = '\0';
    cases.push_back(small);

    std::string medium = r06_replace_pattern(static_cast<size_t>(_small_limit + 10));
    medium[5] = '\0';
    medium[medium.size() - 1] = '\0';
    medium[medium.size() - 2] = '\0';
    cases.push_back(medium);
    return cases;
}

} // namespace

TEST_CASE("memepp::string replace preserves trailing NUL bytes (R06)",
          "[string][replace]")
{
    const long limit = static_cast<long>(MemeStringOption_getStorageSmallLimit());
    const std::vector<std::string> cases = r06_replace_cases(limit);

    for (size_t i = 0; i < cases.size(); ++i)
    {
        const std::string& content = cases[i];
        INFO("R06 replace case " << i << " (content size=" << content.size() << ")");

        memepp::string s(content.data(),
            static_cast<memepp::string::size_type>(content.size()));

        /* A non-matching pattern must leave the original bytes untouched. */
        memepp::string no_match = s.replace(memepp::string_view("Z", 1),
                                            memepp::string_view("B", 1));
        CHECK(no_match.size() == static_cast<memepp::string::size_type>(content.size()));
        if (no_match.size() == static_cast<memepp::string::size_type>(content.size()))
            CHECK(std::memcmp(no_match.data(), content.data(), content.size()) == 0);

        /* Replacing every occurrence of the first byte with 'Q'. */
        char first = content[0];
        std::string expected = content;
        for (size_t k = 0; k < expected.size(); ++k)
            if (expected[k] == first) expected[k] = 'Q';

        memepp::string replaced = s.replace(memepp::string_view(content.data(), 1),
                                            memepp::string_view("Q", 1));
        CHECK(replaced.size() == static_cast<memepp::string::size_type>(expected.size()));
        if (replaced.size() == static_cast<memepp::string::size_type>(expected.size()))
            CHECK(std::memcmp(replaced.data(), expected.data(), expected.size()) == 0);
    }

    /* Report row: s.replace("A", "B") on "A\0" keeps the trailing NUL. */
    {
        memepp::string s("A\0", 2);
        memepp::string r = s.replace(memepp::string_view("A", 1),
                                     memepp::string_view("B", 1));
        const std::string expected("B\0", 2);
        CHECK(r.size() == 2);
        if (r.size() == 2)
            CHECK(std::memcmp(r.data(), expected.data(), 2) == 0);
    }
}
