
#include <catch2/catch.hpp>

#include <memepp/string.hpp>
#include <memepp/string_view.hpp>
#include <memepp/join/self.hpp>
#include <meme/string.h>
#include <megopp/util/scope_cleanup.h>

#include <cstring>
#include <string>
#include <vector>
#include <list>
#include <deque>

TEST_CASE("memepp::string join member method", "[string]")
{
    // basic join with separator
    std::vector<memepp::string> v01 = { "a", "b", "c" };
    auto r01 = memepp::string(",").join(v01);
    REQUIRE(r01 == "a,b,c");

    // multi-char separator
    std::vector<memepp::string> v02 = { "foo", "bar", "baz" };
    auto r02 = memepp::string(", ").join(v02);
    REQUIRE(r02 == "foo, bar, baz");

    // empty separator → concatenation
    std::vector<memepp::string> v03 = { "Hello", " ", "World" };
    auto r03 = memepp::string("").join(v03);
    REQUIRE(r03 == "Hello World");

    // single element
    std::vector<memepp::string> v04 = { "only" };
    auto r04 = memepp::string(",").join(v04);
    REQUIRE(r04 == "only");

    // empty container
    std::vector<memepp::string> v05;
    auto r05 = memepp::string(",").join(v05);
    REQUIRE(r05 == "");

    // string_view items
    std::vector<memepp::string_view> v06 = { "x", "y", "z" };
    auto r06 = memepp::string("-").join(v06);
    REQUIRE(r06 == "x-y-z");

    // std::list
    std::list<memepp::string> l07 = { "1", "2", "3" };
    auto r07 = memepp::string(":").join(l07);
    REQUIRE(r07 == "1:2:3");

    // std::deque
    std::deque<memepp::string> d08 = { "a", "bb", "ccc" };
    auto r08 = memepp::string("|").join(d08);
    REQUIRE(r08 == "a|bb|ccc");
}

TEST_CASE("memepp::join free function", "[string]")
{
    // basic
    std::vector<memepp::string> v01 = { "one", "two", "three" };
    auto r01 = memepp::join(v01, ",");
    REQUIRE(r01 == "one,two,three");

    // multi-char separator
    std::vector<memepp::string> v02 = { "a", "b" };
    auto r02 = memepp::join(v02, " -> ");
    REQUIRE(r02 == "a -> b");

    // empty container
    std::vector<memepp::string> v03;
    auto r03 = memepp::join(v03, ",");
    REQUIRE(r03 == "");

    // single element
    std::vector<memepp::string> v04 = { "hello" };
    auto r04 = memepp::join(v04, ",");
    REQUIRE(r04 == "hello");

    // string_view items
    std::vector<memepp::string_view> v05 = { "p", "q", "r" };
    auto r05 = memepp::join(v05, ".");
    REQUIRE(r05 == "p.q.r");

    // std::list with string items
    std::list<memepp::string> l06 = { "alpha", "beta" };
    auto r06 = memepp::join(l06, "/");
    REQUIRE(r06 == "alpha/beta");

    // std::deque with string_view items
    std::deque<memepp::string_view> d07 = { "x1", "x2", "x3" };
    auto r07 = memepp::join(d07, ",");
    REQUIRE(r07 == "x1,x2,x3");

    // empty separator → concatenation
    std::vector<memepp::string> v08 = { "AB", "CD", "EF" };
    auto r08 = memepp::join(v08, "");
    REQUIRE(r08 == "ABCDEF");
}

// ============================================================================
// R06: join must preserve trailing NUL bytes (releaseToString call site)
// ============================================================================

namespace {

std::string r06_join_pattern(size_t _size)
{
    std::string s;
    for (size_t i = 0; i < _size; ++i)
        s.push_back(static_cast<char>('a' + (i % 26)));
    return s;
}

std::vector<std::string> r06_join_cases(long _small_limit)
{
    std::vector<std::string> cases;
    cases.push_back(std::string("A\0", 2));
    cases.push_back(std::string("A\0B\0", 4));
    cases.push_back(std::string(4, '\0'));
    cases.push_back(std::string("AB\0\0\0", 5));

    std::string small = r06_join_pattern(static_cast<size_t>(_small_limit - 1));
    small[small.size() - 1] = '\0';
    small[small.size() - 2] = '\0';
    cases.push_back(small);

    std::string medium = r06_join_pattern(static_cast<size_t>(_small_limit + 10));
    medium[5] = '\0';
    medium[medium.size() - 1] = '\0';
    medium[medium.size() - 2] = '\0';
    cases.push_back(medium);
    return cases;
}

} // namespace

TEST_CASE("memepp::join preserves trailing NUL bytes (R06)", "[string]")
{
    const long limit = static_cast<long>(MemeStringOption_getStorageSmallLimit());
    const std::vector<std::string> cases = r06_join_cases(limit);

    for (size_t i = 0; i < cases.size(); ++i)
    {
        const std::string& content = cases[i];
        const std::string expected = content + "," + content;

        INFO("R06 join case " << i << " (content size=" << content.size() << ")");
        std::vector<memepp::string> items;
        items.emplace_back(content.data(),
            static_cast<memepp::string::size_type>(content.size()));
        items.emplace_back(content.data(),
            static_cast<memepp::string::size_type>(content.size()));

        memepp::string joined = memepp::string(",").join(items);
        CHECK(joined.size() == static_cast<memepp::string::size_type>(expected.size()));
        if (joined.size() == static_cast<memepp::string::size_type>(expected.size()))
            CHECK(std::memcmp(joined.data(), expected.data(), expected.size()) == 0);
    }
}
