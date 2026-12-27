#include <catch2/catch.hpp>

#include <memepp/variable_buffer.hpp>
#include <memepp/buffer_span.hpp>
#include <memepp/string_span.hpp>
#include <memepp/errc.hpp>
#include <meme/variable_buffer.h>

#include <cstring>
#include <string>

using memepp::variable_buffer;
using memepp::buffer_span;
using memepp::string_span;

// Helper to create buffer_span from string literal
static buffer_span make_span(const char* s) {
    return buffer_span(reinterpret_cast<const memepp::buffer_span::value_type*>(s), static_cast<memepp::buffer_span::size_type>(strlen(s)));
}

static buffer_span make_span(const char* s, size_t len) {
    return buffer_span(reinterpret_cast<const memepp::buffer_span::value_type*>(s), static_cast<memepp::buffer_span::size_type>(len));
}

static string_span make_string_span(const char* s) {
    return string_span(s, static_cast<memepp::string_span::size_type>(strlen(s)));
}

// ---------------------------------------------------------------------------
// variable_buffer::replace — equal-length (fast path, zero allocation)
// ---------------------------------------------------------------------------

TEST_CASE("memepp::variable_buffer replace — equal-length single match", "[variable_buffer]")
{
    const char data[] = "hello world";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 11);
    buf.replace(make_span("world", 5), make_span("meme!", 5));
    REQUIRE(buf.size() == 11);
    REQUIRE(memcmp(buf.data(), "hello meme!", 11) == 0);
}

TEST_CASE("memepp::variable_buffer replace — equal-length multiple matches", "[variable_buffer]")
{
    const char data[] = "abcabc";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 6);
    buf.replace(make_span("abc", 3), make_span("xyz", 3));
    REQUIRE(buf.size() == 6);
    REQUIRE(memcmp(buf.data(), "xyzxyz", 6) == 0);
}

// ---------------------------------------------------------------------------
// variable_buffer::replace — longer replacement (delta > 0)
// ---------------------------------------------------------------------------

TEST_CASE("memepp::variable_buffer replace — longer replacement", "[variable_buffer]")
{
    const char data[] = "a b c";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 5);
    buf.replace(make_span(" ", 1), make_span("XX", 2));
    REQUIRE(buf.size() == 7);
    REQUIRE(memcmp(buf.data(), "aXXbXXc", 7) == 0);
}

TEST_CASE("memepp::variable_buffer replace — longer replacement single", "[variable_buffer]")
{
    const char data[] = "hello";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 5);
    buf.replace(make_span("llo", 3), make_span("LLLOOO", 6));
    REQUIRE(buf.size() == 8);
    REQUIRE(memcmp(buf.data(), "heLLLOOO", 8) == 0);
}

// ---------------------------------------------------------------------------
// variable_buffer::replace — shorter replacement (delta < 0)
// ---------------------------------------------------------------------------

TEST_CASE("memepp::variable_buffer replace — shorter replacement", "[variable_buffer]")
{
    const char data[] = "aXXbXXc";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 7);
    buf.replace(make_span("XX", 2), make_span("Y", 1));
    REQUIRE(buf.size() == 5);
    REQUIRE(memcmp(buf.data(), "aYbYc", 5) == 0);
}

TEST_CASE("memepp::variable_buffer replace — shorter replacement shrink to nothing", "[variable_buffer]")
{
    const char data[] = "hello world";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 11);
    buf.replace(make_span(" ", 1), make_span("", 0));
    REQUIRE(buf.size() == 10);
    REQUIRE(memcmp(buf.data(), "helloworld", 10) == 0);
}

// ---------------------------------------------------------------------------
// variable_buffer::replace — count limit
// ---------------------------------------------------------------------------

TEST_CASE("memepp::variable_buffer replace — count limit 1", "[variable_buffer]")
{
    const char data[] = "aaa";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 3);
    buf.replace(make_span("a", 1), make_span("bb", 2), 1);
    REQUIRE(buf.size() == 4);
    REQUIRE(memcmp(buf.data(), "bbaa", 4) == 0);
}

TEST_CASE("memepp::variable_buffer replace — count limit 2", "[variable_buffer]")
{
    const char data[] = "aaa";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 3);
    buf.replace(make_span("a", 1), make_span("bb", 2), 2);
    REQUIRE(buf.size() == 5);
    REQUIRE(memcmp(buf.data(), "bbbba", 5) == 0);
}

TEST_CASE("memepp::variable_buffer replace — count 0 means no-op", "[variable_buffer]")
{
    const char data[] = "hello";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 5);
    buf.replace(make_span("l", 1), make_span("LL", 2), 0);
    REQUIRE(buf.size() == 5);
    REQUIRE(memcmp(buf.data(), "hello", 5) == 0);
}

// ---------------------------------------------------------------------------
// variable_buffer::replace — edge cases
// ---------------------------------------------------------------------------

TEST_CASE("memepp::variable_buffer replace — no match", "[variable_buffer]")
{
    const char data[] = "hello";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 5);
    buf.replace(make_span("xyz", 3), make_span("abc", 3));
    REQUIRE(buf.size() == 5);
    REQUIRE(memcmp(buf.data(), "hello", 5) == 0);
}

TEST_CASE("memepp::variable_buffer replace — empty old pattern", "[variable_buffer]")
{
    const char data[] = "hello";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 5);
    buf.replace(make_span("", 0), make_span("x", 1));
    REQUIRE(buf.size() == 5);
}

TEST_CASE("memepp::variable_buffer replace — empty buffer", "[variable_buffer]")
{
    variable_buffer buf;
    buf.replace(make_span("a", 1), make_span("b", 1));
    REQUIRE(buf.size() == 0);
}

TEST_CASE("memepp::variable_buffer replace — replace entire content", "[variable_buffer]")
{
    const char data[] = "hello";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 5);
    buf.replace(make_span("hello", 5), make_span("world", 5));
    REQUIRE(buf.size() == 5);
    REQUIRE(memcmp(buf.data(), "world", 5) == 0);
}

TEST_CASE("memepp::variable_buffer replace — replace entire content with shorter", "[variable_buffer]")
{
    const char data[] = "hello";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 5);
    buf.replace(make_span("hello", 5), make_span("hi", 2));
    REQUIRE(buf.size() == 2);
    REQUIRE(memcmp(buf.data(), "hi", 2) == 0);
}

// ---------------------------------------------------------------------------
// variable_buffer::replace — string_span overload
// ---------------------------------------------------------------------------

TEST_CASE("memepp::variable_buffer replace — string_span overload", "[variable_buffer]")
{
    const char data[] = "hello";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 5);
    buf.replace(make_span("llo", 3), make_string_span("LL"));
    REQUIRE(buf.size() == 4);
    REQUIRE(memcmp(buf.data(), "heLL", 4) == 0);
}

// ---------------------------------------------------------------------------
// variable_buffer::replace — non-overlapping semantics
// ---------------------------------------------------------------------------

TEST_CASE("memepp::variable_buffer replace — non-overlapping", "[variable_buffer]")
{
    const char data[] = "aaa";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 3);
    buf.replace(make_span("aa", 2), make_span("X", 1));
    // "aaa": match at 0 consumes 0,1; next search from 2 -> "a" no match.
    REQUIRE(buf.size() == 2);
    REQUIRE(memcmp(buf.data(), "Xa", 2) == 0);
}

// ---------------------------------------------------------------------------
// variable_buffer::replace — count = -1 (all) with growing single-byte pattern
// ---------------------------------------------------------------------------

TEST_CASE("memepp::variable_buffer replace — all occurrences grow single-byte", "[variable_buffer]")
{
    const char data[] = "aaa";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 3);
    buf.replace(make_span("a", 1), make_span("bb", 2));  // count = -1 (all)
    REQUIRE(buf.size() == 6);
    REQUIRE(memcmp(buf.data(), "bbbbbb", 6) == 0);
}

// ---------------------------------------------------------------------------
// variable_buffer::replace — medium storage (data > small buffer threshold)
// ---------------------------------------------------------------------------

TEST_CASE("memepp::variable_buffer replace — medium equal-length", "[variable_buffer]")
{
    const char data[] =
        "The quick brown fox jumps over the lazy dog. "
        "The quick brown fox jumps over the lazy dog.";
    const size_t n = sizeof(data) - 1;  // 90 bytes, exceeds the small buffer
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), n);

    // Replace "fox" (3) with "cat" (3) — equal length, medium path.
    buf.replace(make_span("fox", 3), make_span("cat", 3));

    REQUIRE(buf.size() == n);
    REQUIRE(memcmp(buf.data() + 16, "cat", 3) == 0);
    REQUIRE(memcmp(buf.data() + 61, "cat", 3) == 0);
}

TEST_CASE("memepp::variable_buffer replace — medium longer replacement", "[variable_buffer]")
{
    const char data[] =
        "aaaa bbbb cccc dddd eeee ffff gggg hhhh iiii jjjj";
    const size_t n = sizeof(data) - 1;  // 49 bytes, exceeds the small buffer
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), n);

    // Replace " " (1) with "__" (2) — growing, medium path.
    buf.replace(make_span(" ", 1), make_span("__", 2));

    REQUIRE(buf.size() == n + 9);
    // Verify a couple of the replaced separators.
    REQUIRE(memcmp(buf.data() + 4, "__", 2) == 0);
    REQUIRE(memcmp(buf.data() + 10, "__", 2) == 0);
}

TEST_CASE("memepp::variable_buffer replace — medium shorter replacement", "[variable_buffer]")
{
    const char data[] =
        "aaaa____bbbb____cccc____dddd____eeee____ffff";
    const size_t n = sizeof(data) - 1;  // 43 bytes, exceeds the small buffer
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), n);

    // Replace "____" (4) with " " (1) — shrinking, medium path.
    buf.replace(make_span("____", 4), make_span(" ", 1));

    REQUIRE(buf.size() == n - 15);  // 5 matches * 3 bytes removed
    REQUIRE(memcmp(buf.data() + 4, " ", 1) == 0);
    REQUIRE(memcmp(buf.data() + 9, " ", 1) == 0);
}

// ---------------------------------------------------------------------------
// variable_buffer::replace — medium storage edge cases
// ---------------------------------------------------------------------------

TEST_CASE("memepp::variable_buffer replace — medium count limit", "[variable_buffer]")
{
    const char data[] = "aaaa bbbb cccc dddd eeee";
    const size_t n = sizeof(data) - 1;  // 24 bytes, exceeds the small buffer
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), n);

    // Replace " " (1) with "_" (1), only first 2 occurrences — equal length, medium path.
    buf.replace(make_span(" ", 1), make_span("_", 1), 2);

    REQUIRE(buf.size() == n);
    REQUIRE(memcmp(buf.data(), "aaaa_bbbb_cccc dddd eeee", n) == 0);
}

TEST_CASE("memepp::variable_buffer replace — medium no match", "[variable_buffer]")
{
    const char data[] =
        "The quick brown fox jumps over the lazy dog. The quick brown fox.";
    const size_t n = sizeof(data) - 1;  // exceeds the small buffer
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), n);

    buf.replace(make_span("zzz", 3), make_span("XXX", 3));

    REQUIRE(buf.size() == n);
    REQUIRE(memcmp(buf.data(), data, n) == 0);
}

TEST_CASE("memepp::variable_buffer replace — medium whole content replaced", "[variable_buffer]")
{
    const char data[] = "abcdefghijabcdefghijabcdefghij";
    const size_t n = sizeof(data) - 1;  // 28 bytes, exceeds the small buffer
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), n);

    buf.replace(make_span("abc", 3), make_span("XYZ", 3));

    REQUIRE(buf.size() == n);
    REQUIRE(memcmp(buf.data(), "XYZdefghijXYZdefghijXYZdefghij", n) == 0);
}

TEST_CASE("memepp::variable_buffer replace — count limit beyond occurrence count", "[variable_buffer]")
{
    const char data[] = "abab";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 4);

    // Only 2 occurrences of "ab"; count = 10 clamps to all.
    buf.replace(make_span("ab", 2), make_span("X", 1), 10);

    REQUIRE(buf.size() == 2);
    REQUIRE(memcmp(buf.data(), "XX", 2) == 0);
}

// ---------------------------------------------------------------------------
// variable_buffer::replace — _new pointing into own buffer (alias safety)
// ---------------------------------------------------------------------------

TEST_CASE("memepp::variable_buffer replace — _new from own buffer (equal-length)", "[variable_buffer]")
{
    const char data[] = "abcXYZdef";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 9);

    // Replace "XYZ" (offset 3) with first 3 bytes of buf ("abc")
    buf.replace(make_span("XYZ", 3), make_span(reinterpret_cast<const char*>(buf.data()), 3));

    REQUIRE(buf.size() == 9);
    REQUIRE(memcmp(buf.data(), "abcabcdef", 9) == 0);
}


TEST_CASE("memepp::variable_buffer replace — _new from own buffer (longer)", "[variable_buffer]")
{
    const char data[] = "abcXYZdef";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 9);

    // Replace "XYZ" (3 bytes) with first 5 bytes of buf ("abcXY") — grows
    buf.replace(make_span("XYZ", 3), make_span(reinterpret_cast<const char*>(buf.data()), 5));

    REQUIRE(buf.size() == 11);
    REQUIRE(memcmp(buf.data(), "abcabcXYdef", 11) == 0);
}

TEST_CASE("memepp::variable_buffer replace — _new from own buffer (shorter)", "[variable_buffer]")
{
    const char data[] = "abcXYZdef";
    variable_buffer buf(reinterpret_cast<const memepp::variable_buffer::value_type*>(data), 9);

    // Replace "XYZ" (3 bytes) with first 1 byte of buf ("a") — shrinks
    buf.replace(make_span("XYZ", 3), make_span(reinterpret_cast<const char*>(buf.data()), 1));

    REQUIRE(buf.size() == 7);
    REQUIRE(memcmp(buf.data(), "abcadef", 7) == 0);
}

// Search only the unmodified input. Never search bytes produced by a replacement.
static std::string reference_replace(const std::string& input, const std::string& from,
                                     const std::string& to, mmint_t limit)
{
    std::string out;
    size_t pos = 0;
    while (!from.empty() && limit != 0) {
        const size_t hit = input.find(from, pos);
        if (hit == std::string::npos)
            break;
        out.append(input, pos, hit - pos);
        out += to;
        pos = hit + from.size();
        if (limit > 0)
            --limit;
    }
    return out.append(input, pos, std::string::npos);
}

TEST_CASE("variable_buffer replace matches a left-greedy binary reference", "[variable_buffer][replace]")
{
    const std::string patterns[] = { "a", "aa", std::string("\0", 1), std::string("a\0", 2),
                                     std::string("\0a\0", 3) };
    const std::string replacements[] = { "", "b", "aa", "xyz", std::string("a\0a\0", 4) };
    // The leading bit marks the length. Enumerate every {a, NUL} input up to six bytes.
    for (unsigned code = 1; code < 128; ++code) {
        std::string input;
        for (unsigned bits = code; bits > 1; bits >>= 1)
            input += (bits & 1) ? 'a' : '\0';
        for (const auto& from : patterns)
        for (const auto& to : replacements)
        for (int limit : { -1, 0, 1, 2 }) {
            const auto expected = reference_replace(input, from, to, limit);
            variable_buffer buf(reinterpret_cast<const mmbyte_t*>(input.data()), input.size());
            buf.replace(make_span(from.data(), from.size()), make_span(to.data(), to.size()), limit);
            if (memepp::get_errc() != 0 || buf.size() != static_cast<mmint_t>(expected.size()) ||
                std::memcmp(buf.data(), expected.c_str(), expected.size() + 1) != 0) {
                CAPTURE(code, from, to, limit, expected, buf.size(), memepp::get_errc());
                FAIL("replace result or trailing NUL differs from reference");
            }
        }
    }
    SUCCEED("all short binary cases matched the reference");
}

TEST_CASE("variable_buffer replace snapshots aliased ranges before moving data", "[variable_buffer][replace]")
{
    std::string bulk;
    for (int i = 0; i < 64; ++i)
        bulk.append("ab\0", 3);
    const struct {
        std::string input;
        size_t from_pos, from_len, to_pos, to_len;
        int limit;
        bool must_grow;
    } cases[] = {
        { "ab-ab-ab", 0, 2, 1, 2, -1, false }, // first write overwrites the pattern
        { "abcabcabc", 0, 3, 1, 1, -1, false },
        { "abcabcabc", 3, 3, 0, 0, 2, false },
        { "ababaabaaba", 2, 3, 1, 5, 2, false }, // pattern overlaps the first greedy hit
        { "ab-ab", 0, 2, 5, 1, -1, false }, // replacement is the original terminator
        { "ab-ab-ab", 0, 2, 0, 8, -1, true },
        { bulk, 0, 2, 1, 12, -1, true },
        { bulk, 189, 2, 1, 12, 3, false } // pattern source beyond the last allowed hit
    };
    for (const auto& c : cases) {
        const auto from = c.input.substr(c.from_pos, c.from_len);
        const std::string to(c.input.c_str() + c.to_pos, c.to_len);
        const auto expected = reference_replace(c.input, from, to, c.limit);
        for (int alias = 1; alias <= 3; ++alias) {
            CAPTURE(c.input.size(), c.from_pos, c.to_pos, c.to_len, alias);
            variable_buffer buf(reinterpret_cast<const mmbyte_t*>(c.input.data()), c.input.size());
            if (c.must_grow)
                REQUIRE(static_cast<mmint_t>(expected.size()) > buf.size() + buf.capacity());
            const auto data = reinterpret_cast<const char*>(buf.data());
            buf.replace(make_span((alias & 1) ? data + c.from_pos : from.data(), c.from_len),
                        make_span((alias & 2) ? data + c.to_pos : to.data(), c.to_len), c.limit);
            REQUIRE(memepp::get_errc() == 0);
            REQUIRE(buf.size() == static_cast<mmint_t>(expected.size()));
            REQUIRE(std::memcmp(buf.data(), expected.c_str(), expected.size() + 1) == 0);
        }
    }
}

TEST_CASE("variable_buffer replace promotes small and reuses reserved medium storage", "[variable_buffer][replace]")
{
    for (bool reserve : { false, true }) {
        variable_buffer buf;
        if (reserve)
            buf.reserve(100); // includes front capacity on 64-bit builds
        buf.append(make_span("a-a"));
        const auto data = buf.data();
        const auto total = buf.size() + buf.capacity();
        const auto raw = memepp::to_pointer(buf.native_handle());
        REQUIRE(MemeVariableBuffer_storageType(raw) ==
                (reserve ? MemeString_StorageType_medium : MemeString_StorageType_small));
        buf.replace(make_span("a"), make_span("aa"));
        REQUIRE(memepp::get_errc() == 0);
        REQUIRE(MemeVariableBuffer_storageType(raw) == MemeString_StorageType_medium);
        if (reserve) {
            REQUIRE(buf.data() == data);
            REQUIRE(buf.size() + buf.capacity() == total);
        }
        REQUIRE(buf.size() == 5);
        REQUIRE(std::memcmp(buf.data(), "aa-aa", 6) == 0);
    }
}

TEST_CASE("variable_buffer replace handles long binary patterns across search thresholds", "[variable_buffer][replace]")
{
    for (size_t length : { 2, 31, 32, 63, 64, 65, 128, 129, 257 }) {
        std::string pattern(length, 'a');
        pattern[length / 2] = '\0';
        auto near_match = pattern;
        near_match[length / 2] = 'b';
        const std::string input = near_match + pattern + pattern + near_match + pattern;
        for (mmint_t limit : { -2, 1, 2 }) {
            for (const auto& replacement : { std::string("x"), pattern + near_match }) {
                CAPTURE(length, limit, replacement.size());
                const auto expected = reference_replace(input, pattern, replacement, limit);
                variable_buffer buf(reinterpret_cast<const mmbyte_t*>(input.data()), input.size());
                const auto data = reinterpret_cast<const char*>(buf.data());
                buf.replace(make_span(data + length, length),
                            make_span(replacement.data(), replacement.size()), limit);
                REQUIRE(memepp::get_errc() == 0);
                REQUIRE(buf.size() == static_cast<mmint_t>(expected.size()));
                REQUIRE(std::memcmp(buf.data(), expected.c_str(), expected.size() + 1) == 0);
            }
        }
    }
}

TEST_CASE("variable_buffer replace expands a multi-megabyte medium buffer", "[variable_buffer][replace]")
{
    // Multiplying either capacity or requested size by 1667 overflows 32-bit arithmetic here.
    const size_t n = 2 * 1024 * 1024;
    const std::string input(n, 'a'), replacement(n, 'b');
    variable_buffer buf(reinterpret_cast<const mmbyte_t*>(input.data()), n);
    buf.replace(make_span("a"), make_span(replacement.data(), replacement.size()), 1);
    REQUIRE(memepp::get_errc() == 0);
    REQUIRE(buf.size() == static_cast<mmint_t>(2 * n - 1));
    REQUIRE(std::memcmp(buf.data(), replacement.data(), n) == 0);
    REQUIRE(std::memcmp(buf.data() + n, input.c_str() + 1, n) == 0);
}

TEST_CASE("MemeVariableBuffer_replace validates lengths before modifying bytes", "[variable_buffer][replace]")
{
    const mmbyte_t input[] = "a-a";
    mmvbstk_t raw;
    REQUIRE(MemeVariableBufferStack_initByBytes(&raw, sizeof(raw), input, 3) == 0);
    const auto buf = memepp::to_pointer(raw);
    const auto original = raw;
    REQUIRE(MemeVariableBuffer_replace(buf, input, -1, input, 1, -1) == MGEC__INVAL);
    REQUIRE(MemeVariableBuffer_replace(buf, input, 1, input, -1, -1) == MGEC__INVAL);
    REQUIRE(MemeVariableBuffer_replace(buf, nullptr, 1, input, 1, -1) == MGEC__INVAL);
    REQUIRE(MemeVariableBuffer_replace(buf, input, 1, nullptr, 1, -1) == MGEC__INVAL);
    REQUIRE(MemeVariableBuffer_replace(buf, input, 1, input, INTPTR_MAX, -1) == MGEC__2BIG);
    REQUIRE(MemeVariableBuffer_replace(buf, nullptr, 0, nullptr, 1, -1) == 0);
    REQUIRE(MemeVariableBuffer_replace(buf, nullptr, 1, nullptr, 1, 0) == 0);
    REQUIRE(std::memcmp(&raw, &original, sizeof(raw)) == 0);
    REQUIRE(MemeVariableBuffer_replace(buf, input, 1, nullptr, 0, -1) == 0);
    REQUIRE(MemeVariableBuffer_size(buf) == 1);
    REQUIRE(std::memcmp(MemeVariableBuffer_data(buf), "-", 2) == 0);
    REQUIRE(MemeVariableBufferStack_unInit(&raw, sizeof(raw)) == 0);
}
