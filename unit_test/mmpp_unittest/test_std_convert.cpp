#include <catch2/catch.hpp>

#include <memepp/convert/std/c_str.hpp>
#include <memepp/string_view.hpp>

#include <array>
#include <cstring>

#if MG_LANG__CXX17_AVAIL
#include <memepp/convert/std/map.hpp>
#include <memepp/convert/std/string_view.hpp>
#include <map>
#include <unordered_map>
#endif

TEST_CASE("takeover distinguishes a null pointer from an empty allocation",
          "[convert][takeover]")
{
    int calls = 0;
    void* released = nullptr;
    auto release = [&](void* p) { ++calls; released = p; };

    REQUIRE(memepp::convert::takeover(nullptr, -1, release).empty());
    REQUIRE(calls == 0);

    char bytes[] = "ignored";
    REQUIRE(memepp::convert::takeover(bytes, 0, release).empty());
    REQUIRE(calls == 1);
    REQUIRE(released == bytes);
}

TEST_CASE("takeover copies exactly the short byte range before release",
          "[convert][takeover]")
{
    char bytes[] = "a\0b-tail";
    int calls = 0;
    auto value = memepp::convert::takeover(bytes, 3, [&](void* p) {
        ++calls;
        std::memset(p, 'x', 3);
    });
    REQUIRE(calls == 1);
    REQUIRE(value.size() == 3);
    REQUIRE(std::memcmp(value.data(), "a\0b", 3) == 0);
    REQUIRE(value.c_str()[3] == '\0');
}

TEST_CASE("takeover keeps explicit-length user data until its last view dies",
          "[convert][takeover][lifetime]")
{
    std::array<char, 1025> bytes;
    bytes.fill('z');
    bytes[1] = bytes.back() = '\0';
    int calls = 0;
    void* released = nullptr;
    {
        auto owner = memepp::convert::takeover(bytes.data(), 1024, [&](void* p) {
            ++calls;
            released = p;
        });
        REQUIRE(owner.storage_type() == memepp::string_storage_t::user);
        auto copy = owner;
        const memepp::string_view view{copy};
        owner.reset();
        copy.reset();
        REQUIRE(calls == 0);
        REQUIRE(view.data() == bytes.data());
        REQUIRE(view.size() == 1024);
        REQUIRE(view[1] == '\0');
        REQUIRE(view.back() == 'z');
    }
    REQUIRE(calls == 1);
    REQUIRE(released == bytes.data());
}

#if MG_LANG__CXX17_AVAIL

TEST_CASE("std::string_view conversions preserve slice bounds and ownership",
          "[convert][string_view]")
{
    char bytes[] = "_a\0b_";
    const std::string_view slice{bytes + 1, 3};
    const auto owned = mm_from(slice);
    const auto from_temporary = mm_from(std::string_view{bytes + 1, 3});
    const auto borrowed = mm_view(slice);

    REQUIRE(borrowed.data() == slice.data());
    REQUIRE(mm_into<std::string_view>(owned).data() == owned.data());
    REQUIRE(mm_to<std::string_view>(borrowed).data() == slice.data());
    bytes[1] = 'X';
    const std::string_view original{"a\0b", 3};
    REQUIRE(mm_into<std::string_view>(owned) == original);
    REQUIRE(mm_to<std::string_view>(from_temporary) == original);
    REQUIRE(mm_into<std::string_view>(borrowed) == slice);
}

TEST_CASE("default std::string_view converts to empty strings and views",
          "[convert][string_view]")
{
    const std::string_view empty;
    const auto value = mm_from(empty);
    const auto view = mm_view(empty);
    REQUIRE(value.empty());
    REQUIRE(view.empty());
    REQUIRE(mm_to<std::string_view>(value).empty());
    REQUIRE(mm_into<std::string_view>(view).empty());
}

TEST_CASE("from_map owns both the selected string and a borrowed fallback",
          "[convert][map]")
{
    std::map<int, memepp::string> values{{1, "found"}};
    char bytes[] = "a\0b";
    const memepp::string_view fallback{bytes, 3};
    const auto found = memepp::from_map(values, 1, fallback);
    const auto missing = memepp::from_map(values, 2, fallback);
    REQUIRE(values.size() == 1);
    values.clear();
    bytes[0] = 'X';
    REQUIRE(found == "found");
    REQUIRE(missing.size() == 3);
    REQUIRE(std::memcmp(missing.data(), "a\0b", 3) == 0);
}

TEST_CASE("from_map transforms only a matching value",
          "[convert][map]")
{
    const std::unordered_map<int, int> values{{1, 42}};
    int calls = 0;
    auto convert = [&](const int& value) {
        ++calls;
        return memepp::string{value == 42 ? "answer" : "unexpected"};
    };
    REQUIRE(memepp::from_map(values, 0, "missing", convert) == "missing");
    REQUIRE(calls == 0);
    REQUIRE(memepp::from_map(values, 1, "missing", convert) == "answer");
    REQUIRE(calls == 1);
}

#endif
