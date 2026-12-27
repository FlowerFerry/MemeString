#include <catch2/catch.hpp>

#include <stdexcept>

#include <memepp/string_builder.hpp>
#include <memepp/string.hpp>
#include <memepp/string_view.hpp>
#include <memepp/rune.hpp>
#include <meme/string.h>

#include <cstring>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// default constructor — empty builder
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder default constructor", "[string_builder]")
{
    memepp::string_builder builder;
    memepp::string result = builder.generate();
    REQUIRE(result.empty());
}

// ---------------------------------------------------------------------------
// operator+= (append)
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder operator+= with const char*", "[string_builder]")
{
    memepp::string_builder builder;
    builder += "Hello";
    builder += ", ";
    builder += "World!";

    memepp::string result = builder.generate();
    REQUIRE(result == "Hello, World!");
}

TEST_CASE("memepp::string_builder operator+= with memepp::string", "[string_builder]")
{
    memepp::string a("foo");
    memepp::string b("bar");

    memepp::string_builder builder;
    builder += a;
    builder += b;

    memepp::string result = builder.generate();
    REQUIRE(result == "foobar");
}

TEST_CASE("memepp::string_builder operator+= with memepp::string_view", "[string_builder]")
{
    memepp::string_view sv("view_part");

    memepp::string_builder builder;
    builder += sv;
    builder += sv;

    memepp::string result = builder.generate();
    REQUIRE(result == "view_partview_part");
}

// ---------------------------------------------------------------------------
// operator+ is intentionally absent.
//
// A `string_builder& operator+(...)` would read as a non-mutating append while
// actually mutating the builder, so the overloads are commented out in
// string_builder_def.hpp. Use operator+= instead. The tests that used to live
// here were removed along with the API and will be restored only if the
// design is settled.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// generate() — non-destructive
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder generate does not clear state", "[string_builder]")
{
    memepp::string_builder builder;
    builder += "persistent";

    memepp::string r1 = builder.generate();
    memepp::string r2 = builder.generate();

    REQUIRE(r1 == "persistent");
    REQUIRE(r2 == "persistent");
}

// ---------------------------------------------------------------------------
// release() — transfers content and clears builder
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder release returns content", "[string_builder]")
{
    memepp::string_builder builder;
    builder += "release_me";

    memepp::string released = builder.release();
    REQUIRE(released == "release_me");
}

TEST_CASE("memepp::string_builder release clears builder", "[string_builder]")
{
    memepp::string_builder builder;
    builder += "before_release";

    builder.release();

    // After release the builder should be empty
    memepp::string after = builder.generate();
    REQUIRE(after.empty());
}

// ---------------------------------------------------------------------------
// copy & move constructors
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder copy constructor", "[string_builder]")
{
    memepp::string_builder src;
    src += "copy_src";

    memepp::string_builder dst(src);

    // Deep copy: dst receives src's content and src is left untouched.
    REQUIRE(dst.generate() == "copy_src");
    REQUIRE(src.generate() == "copy_src");
}

TEST_CASE("memepp::string_builder move constructor", "[string_builder]")
{
    memepp::string_builder src;
    src += "move_src";

    memepp::string_builder dst(std::move(src));
    REQUIRE(dst.generate() == "move_src");
    REQUIRE(src.generate() == "");  // src should be empty after move
}

// ---------------------------------------------------------------------------
// UTF-8 / Chinese content
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder with Chinese characters", "[string_builder]")
{
    memepp::string_builder builder;
    builder += "你好";
    builder += "，";
    builder += "世界！";

    memepp::string result = builder.generate();
    REQUIRE(result == "你好，世界！");
}

// ---------------------------------------------------------------------------
// large content accumulation
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder accumulate many small strings", "[string_builder]")
{
    memepp::string_builder builder;
    for (int i = 0; i < 100; ++i)
        builder += "x";

    memepp::string result = builder.generate();
    REQUIRE(result.size() == 100);
}

// ---------------------------------------------------------------------------
// operator+(const char*, const memepp::string&) — free function, global scope
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder operator+(const char*, const memepp::string&) basic", "[string_builder]")
{
    memepp::string rhs("World!");
    memepp::string_builder builder = "Hello, " + rhs;
    REQUIRE(builder.generate() == "Hello, World!");
}

TEST_CASE("memepp::string_builder operator+(const char*, const memepp::string&) empty lhs", "[string_builder]")
{
    memepp::string rhs("abc");
    memepp::string_builder builder = "" + rhs;
    REQUIRE(builder.generate() == "abc");
}

TEST_CASE("memepp::string_builder operator+(const char*, const memepp::string&) empty rhs", "[string_builder]")
{
    memepp::string rhs("");
    memepp::string_builder builder = "abc" + rhs;
    REQUIRE(builder.generate() == "abc");
}

TEST_CASE("memepp::string_builder operator+(const char*, const memepp::string&) both empty", "[string_builder]")
{
    memepp::string rhs("");
    memepp::string_builder builder = "" + rhs;
    REQUIRE(builder.generate() == "");
}

TEST_CASE("memepp::string_builder operator+(const char*, const memepp::string&) UTF-8 Chinese", "[string_builder]")
{
    memepp::string rhs = "世界";
    memepp::string_builder builder = "你好" + rhs;
    REQUIRE(builder.generate() == "你好世界");
}

// operator+=(char)
TEST_CASE("memepp::string_builder operator+=(char) basic", "[string_builder]")
{
    memepp::string_builder builder;
    builder += 'H';
    builder += 'i';
    REQUIRE(builder.generate() == "Hi");
}

TEST_CASE("memepp::string_builder operator+=(char) mixed with string", "[string_builder]")
{
    memepp::string_builder builder;
    builder += '[';
    builder += memepp::string{"hello"};
    builder += ']';
    REQUIRE(builder.generate() == "[hello]");
}

TEST_CASE("memepp::string_builder operator+=(char) UTF-8 byte append", "[string_builder]")
{
    // Append individual UTF-8 bytes of "你好" (3 bytes each)
    memepp::string_builder builder;
    builder += '\xe4';
    builder += '\xbd';
    builder += '\xa0';
    builder += '\xe5';
    builder += '\xa5';
    builder += '\xbd';
    REQUIRE(builder.generate() == u8"你好");
}

// operator== / operator!=
TEST_CASE("memepp::string_builder operator== with string equal", "[string_builder]")
{
    memepp::string_builder builder;
    builder += "hello";
    builder += " world";
    memepp::string rhs = "hello world";
    REQUIRE(builder == rhs);
    REQUIRE_FALSE(builder != rhs);
}

TEST_CASE("memepp::string_builder operator== with string not equal", "[string_builder]")
{
    memepp::string_builder builder;
    builder += "hello";
    memepp::string rhs = "world";
    REQUIRE_FALSE(builder == rhs);
    REQUIRE(builder != rhs);
}

TEST_CASE("memepp::string_builder operator== reversed (string == builder)", "[string_builder]")
{
    memepp::string_builder builder;
    builder += "test";
    memepp::string lhs = "test";
    REQUIRE(lhs == builder);
    REQUIRE_FALSE(lhs != builder);
}

TEST_CASE("memepp::string_builder operator== with string_view equal", "[string_builder]")
{
    memepp::string_builder builder;
    builder += "abc";
    builder += "def";
    memepp::string_view rhs = "abcdef";
    REQUIRE(builder == rhs);
    REQUIRE_FALSE(builder != rhs);
}

TEST_CASE("memepp::string_builder operator== with string_view not equal", "[string_builder]")
{
    memepp::string_builder builder;
    builder += "abc";
    memepp::string_view rhs = "xyz";
    REQUIRE_FALSE(builder == rhs);
    REQUIRE(builder != rhs);
}

TEST_CASE("memepp::string_builder operator== reversed (string_view == builder)", "[string_builder]")
{
    memepp::string_builder builder;
    builder += "foo";
    memepp::string_view lhs = "foo";
    REQUIRE(lhs == builder);
    REQUIRE_FALSE(lhs != builder);
}

TEST_CASE("memepp::string_builder operator== empty builder equals empty string", "[string_builder]")
{
    memepp::string_builder builder;
    memepp::string empty_str = "";
    REQUIRE(builder == empty_str);
    REQUIRE_FALSE(builder != empty_str);
}

TEST_CASE("memepp::string_builder operator== multi-part content", "[string_builder]")
{
    memepp::string_builder builder;
    builder += "a";
    builder += 'b';
    builder += "c";
    builder += "de";
    builder += 'f';
    REQUIRE(builder == memepp::string{"abcdef"});
    REQUIRE(builder == memepp::string_view{"abcdef"});
}

TEST_CASE("memepp::string_builder operator== length mismatch", "[string_builder]")
{
    memepp::string_builder builder;
    builder += "short";
    REQUIRE_FALSE(builder == memepp::string{"shorter"});
    REQUIRE_FALSE(builder == memepp::string{"sho"});
}

TEST_CASE("memepp::string_builder operator== same size different content", "[string_builder]")
{
    memepp::string_builder builder;
    builder += "abc";
    REQUIRE_FALSE(builder == memepp::string{"xyz"});
}

TEST_CASE("memepp::string_builder operator+(const char*, const memepp::string&) result can be chained", "[string_builder]")
{
    memepp::string rhs("bar");
    memepp::string_builder builder = "foo" + rhs;
    builder += "baz";
    REQUIRE(builder.generate() == "foobarbaz");
}

// ---------------------------------------------------------------------------
// move assignment
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder move assignment transfers content", "[string_builder]")
{
    memepp::string_builder src;
    src += "move_assign_src";

    memepp::string_builder dst;
    dst = std::move(src);

    REQUIRE(dst.generate() == "move_assign_src");
}

TEST_CASE("memepp::string_builder move assignment leaves source empty", "[string_builder]")
{
    memepp::string_builder src;
    src += "src_content";

    memepp::string_builder dst;
    dst += "dst_content";
    dst = std::move(src);

    // src is swapped into dst; src now has dst's old content
    REQUIRE(src.generate() == "dst_content");
    REQUIRE(dst.generate() == "src_content");
}

// ---------------------------------------------------------------------------
// copy assignment
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder copy assignment", "[string_builder]")
{
    memepp::string_builder src;
    src += "src_data";

    memepp::string_builder dst;
    dst += "dst_data";
    dst = src;

    // Deep copy: dst receives src's content and src is left untouched.
    REQUIRE(src.generate() == "src_data");
    REQUIRE(dst.generate() == "src_data");
}

TEST_CASE("memepp::string_builder self-assignment copy", "[string_builder]")
{
    memepp::string_builder b;
    b += "self_assign";

    b = b;

    // state must be unchanged after self-assignment
    REQUIRE(b.generate() == "self_assign");
}

// ---------------------------------------------------------------------------
// native_handle()
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder native_handle returns valid reference", "[string_builder]")
{
    memepp::string_builder b;
    b += "nh_test";

    const auto& nh = b.native_handle();
    // verify content is accessible via generate (the primary public API)
    REQUIRE(b.generate() == "nh_test");
    // native_handle returns a reference to the internal struct
    REQUIRE(sizeof(nh) == sizeof(MemeStringBuilderStack_t));
}

// ---------------------------------------------------------------------------
// operator+(const string&, string_builder&) is intentionally absent.
//
// Returning `string_builder&` from `lhs + rhs` would mean the operator mutates
// its right-hand operand and hands back a reference to it, which contradicts
// the usual expectation that `+` leaves both sides untouched and yields a new
// value. The overload is commented out in string_builder_def.hpp; the rvalue
// form, operator+(const string&, string_builder&&), is the supported one and
// is covered below.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// prepend operator+ — (const string&) + string_builder&&  (rvalue return)
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder operator+(const string&, string_builder&&) prepends and returns", "[string_builder]")
{
    memepp::string s("Hello, ");

    auto result = s + memepp::string_builder{};
    (result += "world!");
    REQUIRE(result.generate() == "Hello, world!");
}

// ---------------------------------------------------------------------------
// prepend — (const string_view&) prepends in place, returns *this
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder prepend(const string_view&) prepends", "[string_builder]")
{
    memepp::string_view sv("sv_prefix_");
    memepp::string_builder b;
    b += "body";

    memepp::string_builder& ref = b.prepend(sv);
    REQUIRE(&ref == &b);
    REQUIRE(b.generate() == "sv_prefix_body");
}

// ---------------------------------------------------------------------------
// prepend operator+ — (const string_view&) + string_builder&&  (rvalue return)
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder operator+(const string_view&, string_builder&&) prepends and returns", "[string_builder]")
{
    memepp::string_view sv("<<");

    auto result = sv + memepp::string_builder{};
    (result += "body");
    REQUIRE(result.generate() == "<<body");
}

// ---------------------------------------------------------------------------
// prepend — (const char*) prepends in place, returns *this
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder prepend(const char*) prepends", "[string_builder]")
{
    memepp::string_builder b;
    b += "tail";

    memepp::string_builder& ref = b.prepend("head_");
    REQUIRE(&ref == &b);
    REQUIRE(b.generate() == "head_tail");
}

// ---------------------------------------------------------------------------
// prepend operator+ — (const char*) + string_builder&&  (rvalue return)
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder operator+(const char*, string_builder&&) prepends and returns", "[string_builder]")
{
    auto result = "rvalue_head_" + memepp::string_builder{};
    (result += "rvalue_tail");
    REQUIRE(result.generate() == "rvalue_head_rvalue_tail");
}

// ---------------------------------------------------------------------------
// prepend operator+ — chain multiple prepends and appends
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder prepend + append mixed chaining", "[string_builder]")
{
    memepp::string s1("one");
    memepp::string s2("two");
    memepp::string_builder b;
    b += "three";

    // prepend s2, then prepend s1 (order: s1 then s2 then "three")
    b.prepend(s2).prepend(s1);
    REQUIRE(b.generate() == "onetwothree");
}

TEST_CASE("memepp::string_builder prepend rvalue chain", "[string_builder]")
{
    memepp::string s1("-P1");
    memepp::string_view sv("-P2");

    // prepend with move: s1 prepends, then sv prepends before everything
    auto result = sv + (s1 + memepp::string_builder{});
    result += "core";
    REQUIRE(result.generate() == "-P2-P1core");
}

// ---------------------------------------------------------------------------
// destructor — verify proper cleanup after release (indirect)
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder destructor after release re-init", "[string_builder]")
{
    // After release, builder's internal state is reset.
    // Verify that generate() returns empty.
    memepp::string_builder b;
    b += "temp";
    b.release();

    REQUIRE(b.generate().empty());
}

TEST_CASE("memepp::string_builder reuse after release", "[string_builder]")
{
    memepp::string_builder b;
    b += "first";

    b.release();

    // After release, builder should be reusable
    b += "second";
    REQUIRE(b.generate() == "second");
}

// ---------------------------------------------------------------------------
// size() — total UTF-8 byte length across all parts
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder size default is 0", "[string_builder]")
{
    memepp::string_builder b;
    REQUIRE(b.size() == 0);
}

TEST_CASE("memepp::string_builder size single append", "[string_builder]")
{
    memepp::string_builder b;
    b += "abc";
    REQUIRE(b.size() == 3);
}

TEST_CASE("memepp::string_builder size sums all parts", "[string_builder]")
{
    memepp::string_builder b;
    b += "Hello, ";
    b += "World!";

    REQUIRE(b.size() == 13);
    REQUIRE(b.part_count() == 2);
}

TEST_CASE("memepp::string_builder each prefix has its exact byte length", "[string_builder]")
{
    const memepp::string a("a"), bb("bb");
    memepp::string_builder b;
    b.reserve_parts(16385);
    std::string expected;
    for (int i = 0; i < 16384; ++i) {
        b += (i % 2 ? bb : a);
        expected += (i % 2 ? "bb" : "a");
        if (b.size() != static_cast<mmint_t>(expected.size()))
            FAIL("incorrect byte length at prefix " << i + 1);
    }
    REQUIRE(b.part_count() == 16384);
    const auto result = b.release();
    REQUIRE(result.size() == static_cast<mmint_t>(expected.size()));
    REQUIRE(std::memcmp(result.data(), expected.data(), expected.size()) == 0);
    REQUIRE(b.size() == 0);
}

TEST_CASE("memepp::string_builder size uses user storage length without callbacks", "[string_builder]")
{
    struct Source {
        std::string bytes = std::string(128, 's');
        mutable int reads = 0;
        mutable int lengths = 0;
        int releases = 0;
    } src;
    mmstrstk_t handle;
    REQUIRE(MemeStringStack_initTakeOverUserObject(&handle, sizeof(handle), &src,
        [](void* p) { ++static_cast<Source*>(p)->releases; },
        [](const void* p) {
            auto& s = *static_cast<const Source*>(p);
            ++s.reads;
            return s.bytes.c_str();
        },
        [](const void* p) {
            auto& s = *static_cast<const Source*>(p);
            ++s.lengths;
            return s.bytes.size();
        }) == 0);
    {
        memepp::string_builder b;
        b += memepp::string(handle);
        // A zero size means the destination already owns a reference.
        mmsbldrstk_t other;
        REQUIRE(MemeStringBuilderStack_init(&other, sizeof(other)) == 0);
        REQUIRE(MemeStringBuilder_appendArgByByte(reinterpret_cast<mmsbldr_ptr_t>(&other), 'x') == 0);
        REQUIRE(MemeStringBuilderStack_release(&other, sizeof(other), &handle, 0) == 0);
        REQUIRE(src.releases == 0);
        REQUIRE(MemeString_byteSize(reinterpret_cast<mmstr_cptr_t>(&handle)) == 1);
        REQUIRE(MemeStringBuilder_size(reinterpret_cast<mmsbldr_cptr_t>(&other)) == 0);
        REQUIRE(MemeStringBuilderStack_unInit(&other, sizeof(other)) == 0);
        REQUIRE(MemeStringStack_unInit(&handle, sizeof(handle)) == 0);
        const auto copy = b;
        b += '!';
        REQUIRE(copy.size() == 128);
        REQUIRE(b.size() == 129);
        REQUIRE(src.lengths == 1);
        REQUIRE(src.reads == 0);
        b.clear();
        REQUIRE(src.releases == 0);
        REQUIRE(copy.generate().size() == 128);
        REQUIRE(src.reads == 1);
    }
    REQUIRE(src.releases == 1);
}

TEST_CASE("memepp::string_builder size UTF-8 multibyte", "[string_builder]")
{
    // hex escapes: fixed UTF-8 bytes (ni hao), independent of the
    // execution charset the compiler applies to source literals
    memepp::string_view sv("\xE4\xBD\xA0\xE5\xA5\xBD", 6);

    memepp::string_builder b;
    b += sv;

    REQUIRE(b.size() == 6);
    REQUIRE(b.generate().size() == 6);
}

// ---------------------------------------------------------------------------
// empty()
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder empty default constructor", "[string_builder]")
{
    memepp::string_builder b;
    REQUIRE(b.empty());
}

TEST_CASE("memepp::string_builder empty after append", "[string_builder]")
{
    memepp::string_builder b;
    REQUIRE(b.empty());

    b += "x";
    REQUIRE_FALSE(b.empty());
}

TEST_CASE("memepp::string_builder empty after clear", "[string_builder]")
{
    memepp::string_builder b;
    b += "content";
    REQUIRE_FALSE(b.empty());

    b.clear();
    REQUIRE(b.empty());
    REQUIRE(b.size() == 0);
}

// ---------------------------------------------------------------------------
// part_count() / part_capacity()
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder part_count tracks appends", "[string_builder]")
{
    memepp::string_builder b;
    REQUIRE(b.part_count() == 0);

    b += "a";
    b += "b";
    b += "c";
    REQUIRE(b.part_count() == 3);
}

TEST_CASE("memepp::string_builder part_capacity holds part_count", "[string_builder]")
{
    memepp::string_builder b;
    for (int i = 0; i < 10; ++i)
        b += "x";

    REQUIRE(b.part_capacity() >= b.part_count());
    REQUIRE(b.part_count() == 10);
}

// ---------------------------------------------------------------------------
// reserve_parts()
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder reserve_parts grows capacity", "[string_builder]")
{
    memepp::string_builder b;
    b.reserve_parts(16);
    REQUIRE(b.part_capacity() >= 16);
    REQUIRE(b.part_count() == 0);

    for (int i = 0; i < 16; ++i)
        b += "x";

    REQUIRE(b.part_count() == 16);
    REQUIRE(b.size() == 16);
    REQUIRE(b.generate().size() == 16);
}

#if !MMOPT__EXCEPTION_DISABLED
TEST_CASE("memepp::string_builder reserve_parts negative throws", "[string_builder]")
{
    memepp::string_builder b;
    REQUIRE_THROWS_AS(b.reserve_parts(-1), std::runtime_error);
}
#endif

// ---------------------------------------------------------------------------
// clear() — resets content, builder stays reusable
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder clear resets all state", "[string_builder]")
{
    memepp::string_builder b;
    b += "one";
    b += "two";

    b.clear();

    REQUIRE(b.empty());
    REQUIRE(b.size() == 0);
    REQUIRE(b.part_count() == 0);
    REQUIRE(b.generate().empty());
}

TEST_CASE("memepp::string_builder clear keeps builder usable", "[string_builder]")
{
    memepp::string_builder b;
    b += "first";
    b.clear();
    b += "second";

    REQUIRE(b.generate() == "second");
}

TEST_CASE("memepp::string_builder clear on empty builder is a no-op", "[string_builder]")
{
    memepp::string_builder b;
    b.clear();
    REQUIRE(b.empty());
    REQUIRE(b.part_count() == 0);
}

// ---------------------------------------------------------------------------
// new interfaces x release() interaction — queries reset to zero
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder queries reset after release", "[string_builder]")
{
    memepp::string_builder b;
    b += "abc";
    b += "def";
    REQUIRE(b.size() == 6);
    REQUIRE(b.part_count() == 2);

    b.release();

    REQUIRE(b.size() == 0);
    REQUIRE(b.part_count() == 0);
    REQUIRE(b.empty());
}

// ---------------------------------------------------------------------------
// empty-string append — part semantics
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder empty append counts as part", "[string_builder]")
{
    memepp::string_builder b;
    b += "";
    REQUIRE(b.size() == 0);          // empty part contributes no bytes
    REQUIRE(b.part_count() == 1);    // but occupies a part slot
    REQUIRE(b.generate().empty());

    b += "x";
    REQUIRE(b.size() == 1);
    REQUIRE(b.part_count() == 2);
}

// ---------------------------------------------------------------------------
// reserve_parts() — zero count boundary
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder reserve_parts zero is no-op", "[string_builder]")
{
    memepp::string_builder b;
    b.reserve_parts(0);              // legal, no growth, no error
    REQUIRE(b.part_count() == 0);
    REQUIRE(b.empty());
}

// ---------------------------------------------------------------------------
// clear() after reserve_parts() — parts fully released
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder clear after reserve_parts", "[string_builder]")
{
    memepp::string_builder b;
    b.reserve_parts(32);
    b += "data";

    b.clear();

    REQUIRE(b.part_count() == 0);    // clear re-inits, all parts released
    REQUIRE(b.empty());
    // part_capacity() exact value after re-init is an implementation detail
}

// ---------------------------------------------------------------------------
// operator=(const string&) — clear + append semantics
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder operator=(const string&) replaces content", "[string_builder]")
{
    memepp::string_builder b;
    b += "old_content";

    memepp::string s("new_content");
    b = s;

    REQUIRE(b.generate() == "new_content");
    REQUIRE(b.size() == 11);
}

TEST_CASE("memepp::string_builder operator=(const string&) returns *this", "[string_builder]")
{
    memepp::string_builder b;
    memepp::string s("value");

    memepp::string_builder& ref = (b = s);
    REQUIRE(&ref == &b);
}

TEST_CASE("memepp::string_builder operator=(const string&) into empty builder", "[string_builder]")
{
    memepp::string_builder b;
    memepp::string s("abc");
    b = s;
    REQUIRE(b.generate() == "abc");
    REQUIRE(b.part_count() == 1);
}

TEST_CASE("memepp::string_builder operator=(const string&) with empty string", "[string_builder]")
{
    memepp::string_builder b;
    b += "to_be_erased";

    memepp::string empty_s("");
    b = empty_s;

    REQUIRE(b.empty());
    REQUIRE(b.size() == 0);
}

TEST_CASE("memepp::string_builder operator=(const string&) UTF-8", "[string_builder]")
{
    memepp::string_builder b;
    b += "junk";

    memepp::string s(u8"你好，世界");
    b = s;

    REQUIRE(b.generate() == u8"你好，世界");
}

TEST_CASE("memepp::string_builder operator=(const string&) repeated assignment", "[string_builder]")
{
    memepp::string_builder b;
    b = memepp::string("first");
    REQUIRE(b.generate() == "first");

    b = memepp::string("second");
    REQUIRE(b.generate() == "second");
    REQUIRE(b.part_count() == 1);
}

// ---------------------------------------------------------------------------
// operator=(const char*) — clear + append semantics
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder operator=(const char*) replaces content", "[string_builder]")
{
    memepp::string_builder b;
    b += "old_content";

    b = "new_content";

    REQUIRE(b.generate() == "new_content");
    REQUIRE(b.size() == 11);
}

TEST_CASE("memepp::string_builder operator=(const char*) returns *this", "[string_builder]")
{
    memepp::string_builder b;
    memepp::string_builder& ref = (b = "value");
    REQUIRE(&ref == &b);
    REQUIRE(b.generate() == "value");
}

TEST_CASE("memepp::string_builder operator=(const char*) with empty string", "[string_builder]")
{
    memepp::string_builder b;
    b += "to_be_erased";

    b = "";

    REQUIRE(b.empty());
    REQUIRE(b.size() == 0);
}

TEST_CASE("memepp::string_builder operator=(const char*) UTF-8", "[string_builder]")
{
    memepp::string_builder b;
    b += "junk";
    b = u8"你好，世界";
    REQUIRE(b.generate() == u8"你好，世界");
}

TEST_CASE("memepp::string_builder operator=(const char*) resets part count", "[string_builder]")
{
    memepp::string_builder b;
    b += "a";
    b += "b";
    b += "c";
    REQUIRE(b.part_count() == 3);

    b = "single";

    REQUIRE(b.generate() == "single");
    REQUIRE(b.part_count() == 1);
}

TEST_CASE("memepp::string_builder operator=(const char*) then append", "[string_builder]")
{
    memepp::string_builder b;
    b = "base";
    b += "_suffix";
    REQUIRE(b.generate() == "base_suffix");
}

// ---------------------------------------------------------------------------
// operator+=(const rune&) / append(const rune&)
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder append(const rune&) single ASCII rune", "[string_builder]")
{
    memepp::string_builder b;
    memepp::rune r('A');

    memepp::string_builder& ref = b.append(r);
    REQUIRE(&ref == &b);
    REQUIRE(b.generate() == "A");
    REQUIRE(b.size() == 1);
}

TEST_CASE("memepp::string_builder append(const rune&) multi-byte rune", "[string_builder]")
{
    memepp::string_builder b;
    // "你" in UTF-8 is 3 bytes
    memepp::string_view sv(u8"你");
    memepp::rune r(reinterpret_cast<const memepp::rune::value_type*>(sv.data()), sv.size());

    b.append(r);

    REQUIRE(b.generate() == u8"你");
    REQUIRE(b.size() == 3);
}

TEST_CASE("memepp::string_builder append(const rune&) accumulates parts", "[string_builder]")
{
    memepp::string_builder b;
    b.append(memepp::rune('a'));
    b.append(memepp::rune('b'));
    b.append(memepp::rune('c'));

    REQUIRE(b.generate() == "abc");
    REQUIRE(b.part_count() == 3);
}

TEST_CASE("memepp::string_builder append(const rune&) mixes with string append", "[string_builder]")
{
    memepp::string_builder b;
    b += "Hello";
    b.append(memepp::rune(','));
    b += " World";
    b.append(memepp::rune('!'));

    REQUIRE(b.generate() == "Hello, World!");
}

TEST_CASE("memepp::string_builder append(const rune&) UTF-8 sequence", "[string_builder]")
{
    memepp::string_builder b;
    memepp::string_view ni(u8"你");
    memepp::string_view hao(u8"好");

    b.append(memepp::rune(reinterpret_cast<const memepp::rune::value_type*>(ni.data()), ni.size()));
    b.append(memepp::rune(reinterpret_cast<const memepp::rune::value_type*>(hao.data()), hao.size()));

    REQUIRE(b.generate() == u8"你好");
}

TEST_CASE("memepp::string_builder append(const rune&) empty rune is no-op", "[string_builder]")
{
    memepp::string_builder b;
    b += "keep";

    memepp::rune empty_rune;
    b.append(empty_rune);

    REQUIRE(b.generate() == "keep");
    REQUIRE(b.part_count() == 1);   // empty rune adds no part
}

TEST_CASE("memepp::string_builder append(const rune&) from_codepoint", "[string_builder]")
{
    memepp::string_builder b;
    // U+4E16 is "世"
    b.append(memepp::rune::from_codepoint(0x4E16));
    REQUIRE(b.generate() == u8"世");
}

// ---------------------------------------------------------------------------
// operator+=(const rune&)
// ---------------------------------------------------------------------------

TEST_CASE("memepp::string_builder operator+=(const rune&) single ASCII rune", "[string_builder]")
{
    memepp::string_builder b;
    memepp::rune r('A');

    memepp::string_builder& ref = (b += r);
    REQUIRE(&ref == &b);
    REQUIRE(b.generate() == "A");
    REQUIRE(b.size() == 1);
}

TEST_CASE("memepp::string_builder operator+=(const rune&) multi-byte rune", "[string_builder]")
{
    memepp::string_builder b;
    memepp::string_view sv(u8"你");
    memepp::rune r(reinterpret_cast<const memepp::rune::value_type*>(sv.data()), sv.size());

    b += r;

    REQUIRE(b.generate() == u8"你");
    REQUIRE(b.size() == 3);
}

TEST_CASE("memepp::string_builder operator+=(const rune&) accumulates parts", "[string_builder]")
{
    memepp::string_builder b;
    b += memepp::rune('a');
    b += memepp::rune('b');
    b += memepp::rune('c');

    REQUIRE(b.generate() == "abc");
    REQUIRE(b.part_count() == 3);
}

TEST_CASE("memepp::string_builder operator+=(const rune&) mixes with other overloads", "[string_builder]")
{
    memepp::string_builder b;
    b += "Hello";
    b += memepp::rune(',');
    b += memepp::string(" World");
    b += memepp::rune('!');

    REQUIRE(b.generate() == "Hello, World!");
}

TEST_CASE("memepp::string_builder operator+=(const rune&) UTF-8 sequence", "[string_builder]")
{
    memepp::string_builder b;
    memepp::string_view ni(u8"你");
    memepp::string_view hao(u8"好");

    b += memepp::rune(reinterpret_cast<const memepp::rune::value_type*>(ni.data()), ni.size());
    b += memepp::rune(reinterpret_cast<const memepp::rune::value_type*>(hao.data()), hao.size());

    REQUIRE(b.generate() == u8"你好");
}

TEST_CASE("memepp::string_builder operator+=(const rune&) empty rune is no-op", "[string_builder]")
{
    memepp::string_builder b;
    b += "keep";

    memepp::rune empty_rune;
    b += empty_rune;

    REQUIRE(b.generate() == "keep");
    REQUIRE(b.part_count() == 1);   // empty rune adds no part
}

// ---------------------------------------------------------------------------
// large-storage result / reuse after move
// ---------------------------------------------------------------------------

// A builder holding enough content to exceed the medium threshold must produce
// a large-storage string from generate(), and must stay usable afterwards.
TEST_CASE("memepp::string_builder generates large-storage string", "[string_builder]")
{
    memepp::string_builder b;
    for (int i = 0; i < 50; ++i)
        b += "abcdefghijklmnopqrstuvwxyz";   // 50 * 26 = 1300 bytes

    memepp::string result = b.generate();
    REQUIRE(result.size() == 1300);
    REQUIRE(result.storage_type() == memepp::string_storage_t::large);

    // builder keeps its parts after generate()
    b += "!";
    REQUIRE(b.size() == 1301);
    REQUIRE(b.generate().storage_type() == memepp::string_storage_t::large);
}

// After a move the source builder is left empty by the swap, but must remain a
// valid object that can be appended to again.
TEST_CASE("memepp::string_builder reuse after move", "[string_builder]")
{
    memepp::string_builder src;
    src += "before_move";

    memepp::string_builder dst(std::move(src));
    REQUIRE(dst.generate() == "before_move");
    REQUIRE(src.empty());

    src += "after_move";
    REQUIRE(src.generate() == "after_move");
}

// ============================================================================
// R06: string_builder::generate must preserve trailing NUL bytes
// ============================================================================

namespace {

std::string r06_builder_pattern(size_t _size)
{
    std::string s;
    for (size_t i = 0; i < _size; ++i)
        s.push_back(static_cast<char>('a' + (i % 26)));
    return s;
}

std::vector<std::string> r06_builder_cases(long _small_limit)
{
    std::vector<std::string> cases;
    cases.push_back(std::string("A\0", 2));
    cases.push_back(std::string("A\0B\0", 4));
    cases.push_back(std::string(4, '\0'));
    cases.push_back(std::string("AB\0\0\0", 5));

    std::string small = r06_builder_pattern(static_cast<size_t>(_small_limit - 1));
    small[small.size() - 1] = '\0';
    small[small.size() - 2] = '\0';
    cases.push_back(small);

    std::string medium = r06_builder_pattern(static_cast<size_t>(_small_limit + 10));
    medium[5] = '\0';
    medium[medium.size() - 1] = '\0';
    medium[medium.size() - 2] = '\0';
    cases.push_back(medium);
    return cases;
}

} // namespace

TEST_CASE("memepp::string_builder generate preserves trailing NUL bytes (R06)",
          "[string_builder]")
{
    const long limit = static_cast<long>(MemeStringOption_getStorageSmallLimit());
    const std::vector<std::string> cases = r06_builder_cases(limit);

    for (size_t i = 0; i < cases.size(); ++i)
    {
        const std::string& content = cases[i];
        const std::string expected = content + content;

        INFO("R06 builder case " << i << " (content size=" << content.size() << ")");
        memepp::string_builder builder;
        builder += memepp::string_view(content.data(),
            static_cast<memepp::string_view::size_type>(content.size()));
        builder += memepp::string_view(content.data(),
            static_cast<memepp::string_view::size_type>(content.size()));

        CHECK(builder.size() == static_cast<memepp::string_builder::size_type>(expected.size()));

        memepp::string generated = builder.generate();
        CHECK(generated.size() == static_cast<memepp::string::size_type>(expected.size()));
        if (generated.size() == static_cast<memepp::string::size_type>(expected.size()))
            CHECK(std::memcmp(generated.data(), expected.data(), expected.size()) == 0);
    }
}
