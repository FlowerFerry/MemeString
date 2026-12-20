
#include <catch2/catch.hpp>

#include <memepp/variable_buffer.hpp>
#include <memepp/string.hpp>
#include <memepp/string_view.hpp>
#include <memepp/buffer.hpp>
#include <memepp/buffer_view.hpp>
#include <memepp/buffer_span.hpp>
#include <memepp/errc.hpp>
#include <meme/string.h>
#include <megopp/endian/net.h>

#include <cstring>
#include <string>

// ============================================================================
// variable_buffer: prepend(const_pointer, size_type)
// ============================================================================

TEST_CASE("variable_buffer prepend raw bytes", "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf;
    buf.push_back(0x03);
    buf.push_back(0x04);

    const uint8_t hdr[] = { 0x01, 0x02 };
    buf.prepend(hdr, 2);

    REQUIRE(buf.size() == 4);
    REQUIRE(buf.at(0) == 0x01);
    REQUIRE(buf.at(1) == 0x02);
    REQUIRE(buf.at(2) == 0x03);
    REQUIRE(buf.at(3) == 0x04);
}

// ============================================================================
// variable_buffer: prepend(const variable_buffer&)
// ============================================================================

TEST_CASE("variable_buffer prepend variable_buffer", "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf;
    buf.push_back(0x03);
    buf.push_back(0x04);

    memepp::variable_buffer other;
    const uint8_t hdr[] = { 0x01, 0x02 };
    other.append(hdr, 2);

    buf.prepend(other);
    REQUIRE(buf.size() == 4);
    REQUIRE(buf.at(0) == 0x01);
    REQUIRE(buf.at(1) == 0x02);
    REQUIRE(buf.at(2) == 0x03);
    REQUIRE(buf.at(3) == 0x04);
}

// ============================================================================
// variable_buffer: prepend(const string&)
// ============================================================================

TEST_CASE("variable_buffer prepend string", "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf;
    buf.push_back(0x00);

    memepp::string s = "abc";
    buf.prepend(s);
    REQUIRE(buf.size() == 4);
    REQUIRE(buf.at(0) == 'a');
    REQUIRE(buf.at(1) == 'b');
    REQUIRE(buf.at(2) == 'c');
    REQUIRE(buf.at(3) == 0x00);
}

// ============================================================================
// variable_buffer: prepend(const string_view&)
// ============================================================================

TEST_CASE("variable_buffer prepend string_view", "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf;
    buf.push_back(0xFF);

    memepp::string_view sv("xyz");
    buf.prepend(sv);
    REQUIRE(buf.size() == 4);
    REQUIRE(buf.at(0) == 'x');
    REQUIRE(buf.at(1) == 'y');
    REQUIRE(buf.at(2) == 'z');
    REQUIRE(buf.at(3) == 0xFF);
}

// ============================================================================
// variable_buffer: prepend(const buffer&)
// ============================================================================

TEST_CASE("variable_buffer prepend buffer", "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf;
    buf.push_back(0xCC);

    const uint8_t raw[] = { 0xAA, 0xBB };
    memepp::buffer b(raw, 2);
    buf.prepend(b);
    REQUIRE(buf.size() == 3);
    REQUIRE(buf.at(0) == 0xAA);
    REQUIRE(buf.at(1) == 0xBB);
    REQUIRE(buf.at(2) == 0xCC);
}

// ============================================================================
// variable_buffer: prepend(const buffer_view&)
// ============================================================================

TEST_CASE("variable_buffer prepend buffer_view", "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf;
    buf.push_back(0x40);

    const uint8_t raw[] = { 0x10, 0x20, 0x30 };
    memepp::buffer_view bv(raw, 3);
    buf.prepend(bv);
    REQUIRE(buf.size() == 4);
    REQUIRE(buf.at(0) == 0x10);
    REQUIRE(buf.at(2) == 0x30);
    REQUIRE(buf.at(3) == 0x40);
}

// ============================================================================
// variable_buffer: prepend(const buffer_span&)
// ============================================================================

TEST_CASE("variable_buffer prepend buffer_span", "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf;
    buf.push_back(0x05);

    const uint8_t raw[] = { 0x01, 0x02, 0x03, 0x04 };
    memepp::buffer_span bs(raw, 4);
    buf.prepend(bs);
    REQUIRE(buf.size() == 5);
    REQUIRE(buf.at(0) == 0x01);
    REQUIRE(buf.at(4) == 0x05);
}

// ============================================================================
// variable_buffer: prepend empty
// ============================================================================

TEST_CASE("variable_buffer prepend empty buffer_view", "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf;
    buf.push_back(1);

    memepp::buffer_view empty;
    buf.prepend(empty);
    REQUIRE(buf.size() == 1);
    REQUIRE(buf.at(0) == 1);
}

// ============================================================================
// variable_buffer: prepend to empty buffer
// ============================================================================

TEST_CASE("variable_buffer prepend to empty buffer", "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf;
    const uint8_t hdr[] = { 0xAA, 0xBB };
    buf.prepend(hdr, 2);
    REQUIRE(buf.size() == 2);
    REQUIRE(buf.at(0) == 0xAA);
    REQUIRE(buf.at(1) == 0xBB);
}

// ============================================================================
// variable_buffer: prepend triggers small→medium upgrade
// ============================================================================

TEST_CASE("variable_buffer prepend triggers small to medium upgrade", "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf;
    
    // Start with small storage
    const mmint_t smallLimit = MemeStringOption_getStorageSmallLimit();
    for (mmint_t i = 0; i < smallLimit; ++i) {
        buf.push_back(static_cast<uint8_t>(i));
    }
    REQUIRE(buf.size() == smallLimit);
    REQUIRE(buf.storage_type() == memepp::buffer_storage_t::small);
    
    // Prepend 2 bytes to force upgrade to medium
    const uint8_t hdr[] = { 0xFE, 0xED };
    buf.prepend(hdr, 2);
    
    REQUIRE(buf.size() == smallLimit + 2);
    REQUIRE(buf.storage_type() == memepp::buffer_storage_t::medium);
    REQUIRE(buf.at(0) == 0xFE);
    REQUIRE(buf.at(1) == 0xED);
    for (mmint_t i = 0; i < smallLimit; ++i) {
        REQUIRE(buf.at(i + 2) == static_cast<uint8_t>(i));
    }
}

// ============================================================================
// variable_buffer: prepend self (self-doubling)
// ============================================================================

TEST_CASE("variable_buffer prepend self doubles content", "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf;
    const uint8_t seed[] = { 1, 2, 3 };
    buf.append(seed, 3);

    // Prepend own data
    buf.prepend(buf.data(), buf.size());
    REQUIRE(buf.size() == 6);
    // Result should be: [1,2,3,1,2,3]
    REQUIRE(buf.at(0) == 1);
    REQUIRE(buf.at(1) == 2);
    REQUIRE(buf.at(2) == 3);
    REQUIRE(buf.at(3) == 1);
    REQUIRE(buf.at(4) == 2);
    REQUIRE(buf.at(5) == 3);
}

TEST_CASE("variable_buffer prepend self variable_buffer", "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf;
    const uint8_t seed[] = { 0xAA, 0xBB };
    buf.append(seed, 2);

    buf.prepend(buf);
    REQUIRE(buf.size() == 4);
    REQUIRE(buf.at(0) == 0xAA);
    REQUIRE(buf.at(1) == 0xBB);
    REQUIRE(buf.at(2) == 0xAA);
    REQUIRE(buf.at(3) == 0xBB);
}

// ============================================================================
// variable_buffer: prepend with endian template
// ============================================================================

TEST_CASE("variable_buffer prepend uint16_t little_byte", "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf;
    buf.push_back(0xFF);

    uint16_t val = 0x1234;
    buf.prepend(val, mgpp::endian_t::little_byte);
    REQUIRE(buf.size() == 3);

#if MEGO_ENDIAN__BIG_BYTE
    uint16_t expected = mgpp::endian::hton(val);
#else
    uint16_t expected = val;
#endif
    uint16_t actual;
    memcpy(&actual, buf.data(), sizeof(actual));
    REQUIRE(actual == expected);
    REQUIRE(buf.at(2) == 0xFF);
}

TEST_CASE("variable_buffer prepend uint32_t big_byte", "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf;
    buf.push_back(0xCC);

    uint32_t val = 0xDEADBEEF;
    buf.prepend(val, mgpp::endian_t::big_byte);
    REQUIRE(buf.size() == 5);

#if MEGO_ENDIAN__BIG_BYTE
    uint32_t expected = val;
#else
    uint32_t expected = mgpp::endian::hton(val);
#endif
    uint32_t actual;
    memcpy(&actual, buf.data(), sizeof(actual));
    REQUIRE(actual == expected);
    REQUIRE(buf.at(4) == 0xCC);
}

// ============================================================================
// variable_buffer: repeated prepend
// ============================================================================

TEST_CASE("variable_buffer repeated single-byte prepend", "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf;
    for (int i = 0; i < 50; ++i) {
        buf.push_front(static_cast<uint8_t>(i));
    }
    REQUIRE(buf.size() == 50);
    REQUIRE(buf.front() == 49);
    REQUIRE(buf.back() == 0);

    // Now prepend more
    for (int i = 50; i < 100; ++i) {
        buf.push_front(static_cast<uint8_t>(i));
    }
    REQUIRE(buf.size() == 100);
    REQUIRE(buf.front() == 99);
    REQUIRE(buf.at(49) == 50);
    REQUIRE(buf.at(50) == 49);
    REQUIRE(buf.back() == 0);
}

// ============================================================================
// variable_buffer: front_capacity prepend optimization
// ============================================================================

TEST_CASE("variable_buffer prepend uses front_capacity optimization", "[variable_buffer][prepend]")
{
    // Build a medium-type buffer by exceeding the small limit.
    const mmint_t smallLimit = MemeStringOption_getStorageSmallLimit();
    memepp::variable_buffer buf;
    for (mmint_t i = 0; i < smallLimit + 10; ++i) {
        buf.push_back(static_cast<uint8_t>(i));
    }

    REQUIRE(buf.storage_type() == memepp::buffer_storage_t::medium);
    const mmint_t cap_before = buf.capacity();
    const uint8_t* data_before = buf.data();

    // Prepend must consume front_capacity in place: data pointer stays put.
    const uint8_t hdr[] = { 0xAA, 0xBB };
    buf.prepend(hdr, 2);

    REQUIRE(buf.storage_type() == memepp::buffer_storage_t::medium);
    REQUIRE(buf.capacity() == cap_before - 2);  // front_capacity consumed
    REQUIRE(buf.data() == data_before);         // no relocation
    REQUIRE(buf.size() == smallLimit + 12);
    REQUIRE(buf.at(0) == 0xAA);
    REQUIRE(buf.at(1) == 0xBB);

    // A second prepend still stays in place.
    const uint8_t hdr2[] = { 0xCC };
    buf.prepend(hdr2, 1);

    REQUIRE(buf.capacity() == cap_before - 3);
    REQUIRE(buf.data() == data_before);
    REQUIRE(buf.size() == smallLimit + 13);
    REQUIRE(buf.at(0) == 0xCC);
    REQUIRE(buf.at(1) == 0xAA);
    REQUIRE(buf.at(2) == 0xBB);
}

// ============================================================================
// variable_buffer: prepend then append interleaved
// ============================================================================

TEST_CASE("variable_buffer prepend and append interleaved", "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf;

    const uint8_t hdr[] = { 0x01, 0x02 };
    buf.prepend(hdr, 2);
    REQUIRE(buf.size() == 2);

    const uint8_t tail[] = { 0x05, 0x06 };
    buf.append(tail, 2);
    REQUIRE(buf.size() == 4);

    const uint8_t mid[] = { 0x03, 0x04 };
    buf.insert(buf.cbegin() + 2, mid, 2);
    REQUIRE(buf.size() == 6);

    REQUIRE(buf.at(0) == 0x01);
    REQUIRE(buf.at(1) == 0x02);
    REQUIRE(buf.at(2) == 0x03);
    REQUIRE(buf.at(3) == 0x04);
    REQUIRE(buf.at(4) == 0x05);
    REQUIRE(buf.at(5) == 0x06);
}

// ============================================================================
// variable_buffer: prepend self in medium storage (reallocation path)
// ============================================================================

TEST_CASE("variable_buffer prepend self doubles medium buffer", "[variable_buffer][prepend]")
{
    // Build a medium-type buffer: exceed the small limit so storage is medium.
    const mmint_t smallLimit = MemeStringOption_getStorageSmallLimit();
    memepp::variable_buffer buf;
    for (mmint_t i = 0; i < smallLimit + 1; ++i) {
        buf.push_back(static_cast<uint8_t>(i + 1));
    }

    REQUIRE(buf.storage_type() == memepp::buffer_storage_t::medium);
    const mmint_t originalSize = buf.size();
    REQUIRE(originalSize == smallLimit + 1);

    // Prepend own data: buffer must double and stay intact.
    buf.prepend(buf.data(), buf.size());

    REQUIRE(buf.size() == originalSize * 2);
    REQUIRE(buf.storage_type() == memepp::buffer_storage_t::medium);

    // First half is the original prefix, second half is the original content.
    for (mmint_t i = 0; i < originalSize; ++i) {
        REQUIRE(buf.at(i) == static_cast<uint8_t>(i + 1));
        REQUIRE(buf.at(i + originalSize) == static_cast<uint8_t>(i + 1));
    }
}

// ============================================================================
// R05: self-referential source slices for prepend
// ============================================================================
//
// Passing a pointer into the buffer's own storage (b.data() + offset) must
// behave as if the source bytes were copied first: prepend yields
// [slice][original].  The old code only matched _buf == b.data() and then
// appended the original before the slice (wrong order for partial prepends),
// and interior slices broke when small-buffer shifting or reallocation moved
// the source bytes.

namespace {

std::string r05_pattern(size_t _size, char _first = 'a')
{
    std::string s;
    for (size_t i = 0; i < _size; ++i)
        s.push_back(static_cast<char>(_first + (i % 26)));
    return s;
}

memepp::variable_buffer r05_make_buffer(const std::string& _content)
{
    memepp::variable_buffer buf;
    buf.append(reinterpret_cast<const mmbyte_t*>(_content.data()),
               static_cast<memepp::variable_buffer::size_type>(_content.size()));
    return buf;
}

void r05_require_bytes(const memepp::variable_buffer& _buf, const std::string& _expected)
{
    REQUIRE(_buf.size() == static_cast<memepp::variable_buffer::size_type>(_expected.size()));
    REQUIRE(std::memcmp(_buf.data(), _expected.data(), _expected.size()) == 0);
}

} // namespace

TEST_CASE("variable_buffer prepend first two own bytes (R05)",
          "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf = r05_make_buffer("abcdef");
    REQUIRE(buf.storage_type() == memepp::buffer_storage_t::small);

    buf.prepend(buf.data(), 2);
    r05_require_bytes(buf, "ababcdef");
}

TEST_CASE("variable_buffer prepend middle two own bytes (R05)",
          "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf = r05_make_buffer("abcdef");
    REQUIRE(buf.storage_type() == memepp::buffer_storage_t::small);

    buf.prepend(buf.data() + 2, 2);
    r05_require_bytes(buf, "cdabcdef");
}

TEST_CASE("variable_buffer prepend whole self stays doubling (R05)",
          "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf = r05_make_buffer("abcdef");

    buf.prepend(buf.data(), buf.size());
    r05_require_bytes(buf, "abcdefabcdef");
}

TEST_CASE("variable_buffer prepend first two own bytes at small limit forces growth (R05)",
          "[variable_buffer][prepend]")
{
    const mmint_t limit = MemeStringOption_getStorageSmallLimit();
    REQUIRE(limit > 2);
    const std::string base = r05_pattern(static_cast<size_t>(limit - 1));
    memepp::variable_buffer buf = r05_make_buffer(base);
    REQUIRE(buf.storage_type() == memepp::buffer_storage_t::small);

    buf.prepend(buf.data(), 2);
    REQUIRE(buf.storage_type() == memepp::buffer_storage_t::medium);
    r05_require_bytes(buf, base.substr(0, 2) + base);
}

TEST_CASE("variable_buffer prepend middle two own bytes at small limit forces growth (R05)",
          "[variable_buffer][prepend]")
{
    const mmint_t limit = MemeStringOption_getStorageSmallLimit();
    REQUIRE(limit > 2);
    const std::string base = r05_pattern(static_cast<size_t>(limit - 1));
    memepp::variable_buffer buf = r05_make_buffer(base);
    REQUIRE(buf.storage_type() == memepp::buffer_storage_t::small);

    buf.prepend(buf.data() + 2, 2);
    REQUIRE(buf.storage_type() == memepp::buffer_storage_t::medium);
    r05_require_bytes(buf, base.substr(2, 2) + base);
}

TEST_CASE("variable_buffer prepend first two own bytes in medium storage (R05)",
          "[variable_buffer][prepend]")
{
    const mmint_t limit = MemeStringOption_getStorageSmallLimit();
    const std::string base = r05_pattern(static_cast<size_t>(limit + 9), 'A');
    memepp::variable_buffer buf = r05_make_buffer(base);
    REQUIRE(buf.storage_type() == memepp::buffer_storage_t::medium);

    buf.prepend(buf.data(), 2);
    r05_require_bytes(buf, base.substr(0, 2) + base);
}

TEST_CASE("variable_buffer prepend middle two own bytes in medium storage (R05)",
          "[variable_buffer][prepend]")
{
    const mmint_t limit = MemeStringOption_getStorageSmallLimit();
    const std::string base = r05_pattern(static_cast<size_t>(limit + 9), 'A');
    memepp::variable_buffer buf = r05_make_buffer(base);
    REQUIRE(buf.storage_type() == memepp::buffer_storage_t::medium);

    buf.prepend(buf.data() + 2, 2);
    r05_require_bytes(buf, base.substr(2, 2) + base);
}

TEST_CASE("variable_buffer insert middle own bytes stages the source (R05)",
          "[variable_buffer][prepend]")
{
    memepp::variable_buffer buf = r05_make_buffer("abcdef");
    REQUIRE(buf.storage_type() == memepp::buffer_storage_t::small);

    buf.insert(buf.cbegin(), buf.data() + 2, 2);
    r05_require_bytes(buf, "cdabcdef");
}
