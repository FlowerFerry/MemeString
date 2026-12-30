
#ifndef TEST_MEME_STRING_BASICS_H_INCLUDED
#define TEST_MEME_STRING_BASICS_H_INCLUDED

#include <minunit.h>
#include <meme/string.h>
#include <meme/unsafe/string_view.h>
#include <meme/rune.h>
#include <string.h>
#include <stdlib.h>

/* Cast helper: mmstrstk_t* → mmstr_cptr_t (= const struct _MemeString_t*).
   Both types are layout-compatible, so a pointer cast is safe. */
#define AS_MMSTR_C(ptr) ((mmstr_cptr_t)(void*)(ptr))

/* Helper: initialize a string from a C string literal */
static void init_from_cstr(mmstrstk_t* s, const char* cstr)
{
    int rc = mmstrstk_init_by_u8(s, cstr, (mmint_t)strlen(cstr));
    mu_assert(rc == 0, "mmstrstk_init_by_u8 should succeed");
}

MU_TEST(test_string_init_empty)
{
    mmstrstk_t s;
    int rc = mmstrstk_init(&s);
    mu_assert(rc == 0, "mmstrstk_init should succeed");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_init_by_u8)
{
    mmstrstk_t s;
    int rc = mmstrstk_init_by_u8(&s, "hello", 5);
    mu_assert(rc == 0, "mmstrstk_init_by_u8 should succeed");
    mu_assert(MemeString_byteSize(AS_MMSTR_C(&s)) == 5, "byteSize should be 5");
    mu_assert(memcmp(MemeString_byteData(AS_MMSTR_C(&s)), "hello", 5) == 0, "content should match");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_init_by_u8_null)
{
    mmstrstk_t s;
    int rc = mmstrstk_init_by_u8(&s, NULL, 0);
    mu_assert(rc == 0, "mmstrstk_init_by_u8(NULL) should succeed (empty string)");
    mu_assert(MemeString_isEmpty(AS_MMSTR_C(&s)) != 0, "string should be empty");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_init_by_other)
{
    mmstrstk_t s1, s2;
    init_from_cstr(&s1, "hello");
    int rc = mmstrstk_init_by_other(&s2, AS_MMSTR_C(&s1));
    mu_assert(rc == 0, "mmstrstk_init_by_other should succeed");
    mu_assert(MemeString_byteSize(AS_MMSTR_C(&s2)) == 5, "copied string byteSize should be 5");
    mmstrstk_uninit(&s1);
    mmstrstk_uninit(&s2);
}

MU_TEST(test_string_init_by_other_null)
{
    mmstrstk_t s;
    int rc = mmstrstk_init_by_other(&s, NULL);
    mu_assert(rc == 0, "mmstrstk_init_by_other(NULL) should succeed");
    mu_assert(MemeString_isEmpty(AS_MMSTR_C(&s)) != 0, "string should be empty");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_init_by_rune)
{
    mmstrstk_t s;
    /* U+0041 'A' as a rune */
    mmrune_t r = MemeRune_getInitObject();
    MemeRune_initByByte(&r, 'A');

    int rc = mmstrstk_init_by_rune(&s, 3, r);
    mu_assert(rc == 0, "mmstrstk_init_by_rune should succeed");
    mu_assert(MemeString_byteSize(AS_MMSTR_C(&s)) == 3, "byteSize should be 3 for 'AAA'");
    mu_assert(memcmp(MemeString_byteData(AS_MMSTR_C(&s)), "AAA", 3) == 0,
              "content should be 'AAA'");
    mmstrstk_uninit(&s);
}

/* R03: repeated-rune initialization must fill the result with the rune bytes,
 * not with the zero fill left behind by resize(). */
static void assert_repeated_rune_contents(
    const mmbyte_t* _utf8, mmint_t _utf8_len, mmint_t _count)
{
    mmrune_t r = MemeRune_getInitObject();
    mmstrstk_t s;
    const mmint_t expected_len = _count * _utf8_len;
    const mmbyte_t* data = NULL;
    mmint_t i = 0;
    int rune_rc = 0;
    int init_rc = 0;
    int size_ok = 0;
    int content_ok = 0;

    if (_utf8_len == 1)
        rune_rc = MemeRune_initByByte(&r, (char)_utf8[0]);
    else
        rune_rc = MemeRune_initByUtf8Bytes(&r, _utf8, _utf8_len);
    mu_assert(rune_rc == 0, "rune initialization should succeed");

    memset(&s, 0, sizeof(s));
    init_rc = mmstrstk_init_by_rune(&s, _count, r);
    if (init_rc == 0) {
        size_ok = (MemeString_byteSize(AS_MMSTR_C(&s)) == expected_len);
        if (size_ok) {
            content_ok = 1;
            data = MemeString_byteData(AS_MMSTR_C(&s));
            for (i = 0; i < _count; ++i) {
                if (memcmp(data + i * _utf8_len, _utf8, (size_t)_utf8_len) != 0) {
                    content_ok = 0;
                    break;
                }
            }
        }
        mmstrstk_uninit(&s);
    }

    mu_assert(init_rc == 0, "mmstrstk_init_by_rune should succeed");
    mu_assert(size_ok, "repeated rune byteSize should match count * rune size");
    mu_assert(content_ok, "repeated rune byte content should match");
}

MU_TEST(test_string_init_by_rune_ascii_matrix)
{
    const mmbyte_t utf8[] = { 0x41 };   /* 'A' */
    assert_repeated_rune_contents(utf8, 1, 0);
    assert_repeated_rune_contents(utf8, 1, 1);
    assert_repeated_rune_contents(utf8, 1, 2);
    assert_repeated_rune_contents(utf8, 1, 3);
    assert_repeated_rune_contents(utf8, 1, 1000);
}

MU_TEST(test_string_init_by_rune_cjk_matrix)
{
    const mmbyte_t utf8[] = { 0xE4, 0xB8, 0xAD };   /* U+4E2D */
    assert_repeated_rune_contents(utf8, 3, 0);
    assert_repeated_rune_contents(utf8, 3, 1);
    assert_repeated_rune_contents(utf8, 3, 2);
    assert_repeated_rune_contents(utf8, 3, 3);
    assert_repeated_rune_contents(utf8, 3, 1000);
}

MU_TEST(test_string_init_by_rune_emoji_matrix)
{
    const mmbyte_t utf8[] = { 0xF0, 0x9F, 0x98, 0x80 };   /* U+1F600 */
    assert_repeated_rune_contents(utf8, 4, 0);
    assert_repeated_rune_contents(utf8, 4, 1);
    assert_repeated_rune_contents(utf8, 4, 2);
    assert_repeated_rune_contents(utf8, 4, 3);
    assert_repeated_rune_contents(utf8, 4, 1000);
}

MU_TEST(test_string_init_by_rune_oversized_repeat)
{
    const mmbyte_t utf8[] = { 0xF0, 0x9F, 0x98, 0x80 };   /* U+1F600 */
    mmrune_t r = MemeRune_getInitObject();
    mmstrstk_t s;
    int rune_rc = 0;
    int rc = 0;

    rune_rc = MemeRune_initByUtf8Bytes(&r, utf8, 4);
    mu_assert(rune_rc == 0, "rune initialization should succeed");

    memset(&s, 0, sizeof(s));
    rc = mmstrstk_init_by_rune(&s, INTPTR_MAX, r);
    mu_assert(rc == MGEC__2BIG,
              "oversized repeat should fail with MGEC__2BIG without allocating");
    /* _out is not modified on this failure; it stays untouched (no uninit). */
}

MU_TEST(test_string_init_by_u16)
{
    mmstrstk_t s;
    const uint16_t u16[] = { 'h', 'e', 'l', 'l', 'o', 0 };
    int rc = mmstrstk_init_by_u16(&s, u16, 5);
    mu_assert(rc == 0, "mmstrstk_init_by_u16 should succeed");
    mu_assert(MemeString_byteSize(AS_MMSTR_C(&s)) == 5, "byteSize should be 5");
    mu_assert(memcmp(MemeString_byteData(AS_MMSTR_C(&s)), "hello", 5) == 0, "content should match");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_init_by_hex)
{
    mmstrstk_t s;
    const uint8_t data[] = { 0xDE, 0xAD, 0xBE };
    int rc = mmstrstk_init_by_hex(&s, NULL, 0, data, 3);
    mu_assert(rc == 0, "mmstrstk_init_by_hex should succeed");
    mu_assert(MemeString_byteSize(AS_MMSTR_C(&s)) == 6, "hex: 3 bytes -> 6 hex chars");
    const mmbyte_t* d = MemeString_byteData(AS_MMSTR_C(&s));
    mu_assert(d[0] == 'D' && d[1] == 'E' && d[2] == 'A' && d[3] == 'D' && d[4] == 'B' && d[5] == 'E',
        "hex content should be 'DEADBE'");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_init_by_hex_with_sep)
{
    mmstrstk_t s;
    const uint8_t data[] = { 0xDE, 0xAD, 0xBE };
    int rc = mmstrstk_init_by_hex(&s, (const mmbyte_t*)":", 1, data, 3);
    mu_assert(rc == 0, "mmstrstk_init_by_hex with separator should succeed");
    mu_assert(MemeString_byteSize(AS_MMSTR_C(&s)) == 8, "hex: 3 bytes -> 'DE:AD:BE' (8 chars)");
    const mmbyte_t* d = MemeString_byteData(AS_MMSTR_C(&s));
    mu_assert(d[0] == 'D' && d[1] == 'E' && d[2] == ':' && d[3] == 'A' && d[4] == 'D'
        && d[5] == ':' && d[6] == 'B' && d[7] == 'E', "hex content should be 'DE:AD:BE'");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_init_cond_copy)
{
    mmstrstk_t s1, s2;
    init_from_cstr(&s1, "hello");
    int rc = mmstrstk_init_cond_copy(&s2, AS_MMSTR_C(&s1));
    mu_assert(rc == 0, "mmstrstk_init_cond_copy should succeed");
    mu_assert(MemeString_byteSize(AS_MMSTR_C(&s2)) == 5, "copied string byteSize should be 5");
    mmstrstk_uninit(&s1);
    mmstrstk_uninit(&s2);
}

MU_TEST(test_string_c_str)
{
    mmstrstk_t s;
    init_from_cstr(&s, "hello");
    const char* cstr = MemeString_cStr(AS_MMSTR_C(&s));
    mu_assert(cstr != NULL, "cStr should not be NULL");
    mu_assert(strcmp(cstr, "hello") == 0, "cStr content should match");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_storage_type)
{
    mmstrstk_t s;
    mmstrstk_init(&s);
    mmstr_strg_t st = MemeString_storageType(AS_MMSTR_C(&s));
    mu_assert(st == MemeString_StorageType_small, "empty string should be small storage");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_byte_size)
{
    mmstrstk_t s;
    init_from_cstr(&s, "hello");
    mu_assert(MemeString_byteSize(AS_MMSTR_C(&s)) == 5, "byteSize should be 5");
    mu_assert(MemeString_runeSize(AS_MMSTR_C(&s)) == 5, "runeSize should be 5 for ASCII only");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_is_equal)
{
    mmstrstk_t s;
    init_from_cstr(&s, "hello");
    int result = 0;
    int rc = MemeString_isEqual(AS_MMSTR_C(&s), "hello", 5, &result);
    mu_assert(rc == 0, "isEqual should succeed");
    mu_assert(result != 0, "string should equal 'hello'");
    mu_check(MemeString_isEqual(AS_MMSTR_C(&s), "hello", -1, &result) == 0 && result == 1);
    mu_check(MemeString_isEqual(AS_MMSTR_C(&s), "hello!", -1, &result) == 0 && result == 0);

    rc = MemeString_isEqual(AS_MMSTR_C(&s), "world", 5, &result);
    mu_assert(rc == 0, "isEqual should succeed");
    mu_assert(result == 0, "string should not equal 'world'");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_is_empty_nonempty)
{
    mmstrstk_t s;
    mmstrstk_init(&s);
    mu_assert(MemeString_isEmpty(AS_MMSTR_C(&s)) != 0, "empty string should be empty");
    mu_assert(MemeString_isNonempty(AS_MMSTR_C(&s)) == 0, "empty string should not be nonempty");
    mmstrstk_uninit(&s);

    init_from_cstr(&s, "hi");
    mu_assert(MemeString_isNonempty(AS_MMSTR_C(&s)) != 0, "non-empty string should be nonempty");
    mu_assert(MemeString_isEmpty(AS_MMSTR_C(&s)) == 0, "non-empty string should not be empty");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_assign)
{
    mmstrstk_t s;
    mmstrstk_init(&s);

    mmstrstk_t s2;
    init_from_cstr(&s2, "world");

    int rc = mmstrstk_assign(&s, AS_MMSTR_C(&s2));
    mu_assert(rc == 0, "assign should succeed");
    mu_assert(MemeString_byteSize(AS_MMSTR_C(&s)) == 5, "after assign byteSize should be 5");

    mmstrstk_uninit(&s);
    mmstrstk_uninit(&s2);
}

MU_TEST(test_string_assign_null)
{
    mmstrstk_t s;
    init_from_cstr(&s, "hello");

    int rc = mmstrstk_assign(&s, NULL);
    mu_assert(rc == 0, "assign(NULL) should succeed (reset to empty)");
    mu_assert(MemeString_isEmpty(AS_MMSTR_C(&s)) != 0, "after NULL assign, string should be empty");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_assign_by_utf8)
{
    mmstrstk_t s;
    mmstrstk_init(&s);
    int rc = mmstrstk_assign_by_utf8(&s, (const mmbyte_t*)"test", 4);
    mu_assert(rc == 0, "assign_by_utf8 should succeed");
    mu_assert(MemeString_byteSize(AS_MMSTR_C(&s)) == 4, "byteSize should be 4");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_reset)
{
    mmstrstk_t s;
    init_from_cstr(&s, "hello");
    int rc = mmstrstk_reset(&s);
    mu_assert(rc == 0, "reset should succeed");
    mu_assert(MemeString_isEmpty(AS_MMSTR_C(&s)) != 0, "after reset string should be empty");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_swap)
{
    mmstrstk_t a, b;
    init_from_cstr(&a, "hello");
    init_from_cstr(&b, "world");

    int rc = MemeString_swap((mmstr_ptr_t)(void*)&a, (mmstr_ptr_t)(void*)&b);
    mu_assert(rc == 0, "swap should succeed");
    mu_assert(MemeString_byteSize(AS_MMSTR_C(&a)) == 5, "after swap a byteSize should be 5");

    mmstrstk_uninit(&a);
    mmstrstk_uninit(&b);
}

MU_TEST(test_string_is_only_ascii)
{
    mmstrstk_t s;
    int result;
    init_from_cstr(&s, "hello123");
    int rc = MemeString_isOnlyAscii(AS_MMSTR_C(&s), &result);
    mu_assert(rc == 0, "isOnlyAscii should succeed");
    mu_assert(result != 0, "'hello123' should be only ASCII");
    mmstrstk_uninit(&s);

    /* UTF-8 multi-byte sequence (Chinese character) */
    init_from_cstr(&s, "\xe4\xb8\xad"); /* U+4E2D: 中 */
    rc = MemeString_isOnlyAscii(AS_MMSTR_C(&s), &result);
    mu_assert(rc == 0, "isOnlyAscii for Chinese should succeed");
    mu_assert(result == 0, "Chinese character should NOT be only ASCII");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_contains_only_ascii)
{
    mmstrstk_t s;
    int result;
    init_from_cstr(&s, "hello");
    int rc = MemeString_containsOnlyAscii(AS_MMSTR_C(&s), &result);
    mu_assert(rc == 0, "containsOnlyAscii should succeed");
    mu_assert(result != 0, "'hello' should contain only ASCII");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_is_only_ascii_null_result)
{
    mmstrstk_t s;
    init_from_cstr(&s, "hello");
    
    /* C API: _result == NULL should return MGEC__INVAL */
    int rc = MemeString_isOnlyAscii(AS_MMSTR_C(&s), NULL);
    mu_assert(rc == MGEC__INVAL, "isOnlyAscii with NULL result should return MGEC__INVAL");
    
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_is_only_ascii_boundary_bytes)
{
    mmstrstk_t s;
    int result;
    
    /* 0x7F (127) should be ASCII */
    mmbyte_t data_7f[] = { 0x7F };
    int rc = mmstrstk_init_by_u8(&s, (const char*)data_7f, 1);
    mu_assert(rc == 0, "init 0x7F should succeed");
    rc = MemeString_isOnlyAscii(AS_MMSTR_C(&s), &result);
    mu_assert(rc == 0, "isOnlyAscii for 0x7F should succeed");
    mu_assert(result != 0, "0x7F should be ASCII");
    mmstrstk_uninit(&s);
    
    /* 0x80 (128) should NOT be ASCII */
    mmbyte_t data_80[] = { 0x80 };
    rc = mmstrstk_init_by_u8(&s, (const char*)data_80, 1);
    mu_assert(rc == 0, "init 0x80 should succeed");
    rc = MemeString_isOnlyAscii(AS_MMSTR_C(&s), &result);
    mu_assert(rc == 0, "isOnlyAscii for 0x80 should succeed");
    mu_assert(result == 0, "0x80 should NOT be ASCII");
    mmstrstk_uninit(&s);
    
    /* 0xFF (255, invalid UTF-8) should NOT be ASCII */
    mmbyte_t data_ff[] = { 0xFF };
    rc = mmstrstk_init_by_u8(&s, (const char*)data_ff, 1);
    mu_assert(rc == 0, "init 0xFF should succeed");
    rc = MemeString_isOnlyAscii(AS_MMSTR_C(&s), &result);
    mu_assert(rc == 0, "isOnlyAscii for 0xFF should succeed");
    mu_assert(result == 0, "0xFF should NOT be ASCII");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_is_only_ascii_embedded_nul)
{
    mmstrstk_t s;
    int result;
    
    /* Embedded NUL should still be ASCII */
    mmbyte_t data[] = { 'h', 'e', 'l', 'l', 'o', 0x00, 'w', 'o', 'r', 'l', 'd' };
    int rc = mmstrstk_init_by_u8(&s, (const char*)data, 11);
    mu_assert(rc == 0, "init with embedded NUL should succeed");
    rc = MemeString_isOnlyAscii(AS_MMSTR_C(&s), &result);
    mu_assert(rc == 0, "isOnlyAscii with embedded NUL should succeed");
    mu_assert(result != 0, "embedded NUL should be ASCII");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_is_only_ascii_large_storage)
{
    mmstrstk_t s;
    int result;
    
    /* Create large storage string (> medium limit) */
    mmbyte_t* large_data = (mmbyte_t*)malloc(1000);
    memset(large_data, 'a', 1000);
    
    int rc = mmstrstk_init_by_u8(&s, (const char*)large_data, 1000);
    mu_assert(rc == 0, "init large string should succeed");
    rc = MemeString_isOnlyAscii(AS_MMSTR_C(&s), &result);
    mu_assert(rc == 0, "isOnlyAscii for large string should succeed");
    mu_assert(result != 0, "large ASCII string should be only ASCII");
    mmstrstk_uninit(&s);
    
    /* Large with non-ASCII */
    large_data[500] = 0x80;
    rc = mmstrstk_init_by_u8(&s, (const char*)large_data, 1000);
    mu_assert(rc == 0, "init large non-ASCII should succeed");
    rc = MemeString_isOnlyAscii(AS_MMSTR_C(&s), &result);
    mu_assert(rc == 0, "isOnlyAscii for large non-ASCII should succeed");
    mu_assert(result == 0, "large string with non-ASCII should NOT be only ASCII");
    mmstrstk_uninit(&s);
    
    free(large_data);
}

MU_TEST(test_string_front_back)
{
    mmstrstk_t s;
    init_from_cstr(&s, "hello");
    const mmbyte_t* f = MemeString_front(AS_MMSTR_C(&s));
    mu_assert(f != NULL && *f == 'h', "front should be 'h'");
    const mmbyte_t* b = MemeString_back(AS_MMSTR_C(&s));
    mu_assert(b != NULL && *b == 'o', "back should be 'o'");
    mmstrstk_uninit(&s);
}

static const int scan_lengths[] = { 0, 1, 7, 8, 9, 15, 16, 17, 21, 22, 31, 32, 33,
    63, 64, 65, 79, 80, 81, 127, 128, 129, 159, 160, 161, 199, 200, 201, 255, 256, 257,
    511, 512, 513, 4097 };

MU_TEST(test_string_ascii_view_boundaries)
{
    mmbyte_t buf[4099], *data = buf + 1;
    mmstrstk_t view;
    for (size_t i = 0; i < sizeof(scan_lengths) / sizeof(scan_lengths[0]); ++i) {
        const int n = scan_lengths[i];
        int j, result = -1;
        /* Non-ASCII sentinels outside the unaligned, unterminated view. */
        memset(buf, 0xff, sizeof(buf));
        memset(data, 0x7f, n);
        if (n) data[0] = 0;
        mu_check(MemeStringViewUnsafeStack_init(&view, sizeof(view), data, n) == 0);
        mu_check(MemeString_isOnlyAscii(AS_MMSTR_C(&view), &result) == 0 && result == 1);
        for (j = 0; j < n; ++j) {
            data[j] |= 0x80;
            int a = -1, b = -1;
            if (MemeString_isOnlyAscii(AS_MMSTR_C(&view), &a) != 0 || a != 0 ||
                MemeString_containsOnlyAscii(AS_MMSTR_C(&view), &b) != 0 || b != 0)
                break;
            data[j] &= 0x7f;
        }
        mmstrstk_uninit(&view);
        mu_assert_int_eq(n, j);
    }
}

MU_TEST(test_string_equal_byte_ranges)
{
    mmbyte_t buf[4099], *data = buf + 1;
    mmstrstk_t s, view;
    memset(buf, 'a', sizeof(buf));
    data[0] = 0;
    data[1] = 0xff;
    for (size_t i = 0; i < sizeof(scan_lengths) / sizeof(scan_lengths[0]); ++i) {
        const int n = scan_lengths[i];
        int j, result = -1;
        mu_check(MemeStringStack_initByU8bytes(&s, sizeof(s), data, n) == 0);
        mu_check(MemeStringViewUnsafeStack_init(&view, sizeof(view), data, n) == 0);
        mu_check(MemeString_isEqualWithOther(AS_MMSTR_C(&s), AS_MMSTR_C(&view), &result) == 0 && result == 1);
        mu_check(MemeString_isEqual(AS_MMSTR_C(&s), (const char*)data, n, &result) == 0 && result == 1);
        /* A shared address cannot bypass the length check or a C-string NUL. */
        mu_check(MemeString_isEqual(AS_MMSTR_C(&view), (const char*)data, -1, &result) == 0 && result == (n == 0));
        mu_check(MemeString_isEqual(AS_MMSTR_C(&view), (const char*)data, n + 1, &result) == 0 && result == 0);
        /* Exercise every byte, including both sides of the 90% probe. */
        for (j = 0; j < n; ++j) {
            int a = -1, b = -1;
            data[j] ^= 0x20;
            if (MemeString_isEqualWithOther(AS_MMSTR_C(&s), AS_MMSTR_C(&view), &a) != 0 || a != 0 ||
                MemeString_isEqual(AS_MMSTR_C(&s), (const char*)data, n, &b) != 0 || b != 0)
                break;
            data[j] ^= 0x20;
        }
        mmstrstk_uninit(&view);
        mmstrstk_uninit(&s);
        mu_assert_int_eq(n, j);
    }
}

MU_TEST(test_string_equal_overlapping_views)
{
    mmbyte_t data[514];
    mmstrstk_t a, b, shorter;
    int result = -1;
    memset(data, 'x', sizeof(data));
    mu_check(MemeStringViewUnsafeStack_init(&a, sizeof(a), data, 513) == 0);
    mu_check(MemeStringViewUnsafeStack_init(&b, sizeof(b), data + 1, 513) == 0);
    mu_check(MemeStringViewUnsafeStack_init(&shorter, sizeof(shorter), data, 512) == 0);
    mu_check(MemeString_isEqualWithOther(AS_MMSTR_C(&a), AS_MMSTR_C(&shorter), &result) == 0 && result == 0);
    mu_check(MemeString_compare(AS_MMSTR_C(&a), AS_MMSTR_C(&shorter)) == 1);
    mu_check(MemeString_compare(AS_MMSTR_C(&shorter), AS_MMSTR_C(&a)) == -1);
    mu_check(MemeString_compareByUtf8bytes(AS_MMSTR_C(&a), data, 512) == 1);
    mu_check(MemeString_compareByUtf8bytes(AS_MMSTR_C(&shorter), data, 513) == -1);
    mu_check(MemeString_isEqualWithOther(AS_MMSTR_C(&a), AS_MMSTR_C(&b), &result) == 0 && result == 1);
    data[513] = 'X';
    mu_check(MemeString_isEqualWithOther(AS_MMSTR_C(&a), AS_MMSTR_C(&b), &result) == 0 && result == 0);
    mu_check(MemeString_compare(AS_MMSTR_C(&a), AS_MMSTR_C(&b)) == 1);
    mu_check(MemeString_compareByUtf8bytes(AS_MMSTR_C(&a), data + 1, 513) > 0);
    mmstrstk_uninit(&shorter);
    mmstrstk_uninit(&b);
    mmstrstk_uninit(&a);
}

struct equal_user_source {
    const char* data;
    unsigned id, *reads;
};

static const char* equal_user_data(const void* obj)
{
    const struct equal_user_source* s = (const struct equal_user_source*)obj;
    *s->reads = *s->reads * 10 + s->id;
    return s->data;
}

static size_t equal_user_size(const void* obj)
{
    return strlen(((const struct equal_user_source*)obj)->data);
}

static void equal_user_release(void* obj)
{
    ((struct equal_user_source*)obj)->data = NULL;
}

MU_TEST(test_string_equal_user_callbacks)
{
    const char text[] = "same backing bytes for both user objects";
    unsigned reads = 0;
    struct equal_user_source left = { text, 1, &reads }, right = { text, 2, &reads };
    mmstrstk_t a, b;
    int result = -1;
    mu_check(MemeStringStack_initTakeOverUserObject(&a, sizeof(a), &left,
        equal_user_release, equal_user_data, equal_user_size) == 0);
    mu_check(MemeStringStack_initTakeOverUserObject(&b, sizeof(b), &right,
        equal_user_release, equal_user_data, equal_user_size) == 0);
    reads = 0;
    mu_check(MemeString_isEqualWithOther(AS_MMSTR_C(&a), AS_MMSTR_C(&b), NULL) == MGEC__INVAL);
    mu_check(MemeString_isEqual(AS_MMSTR_C(&a), text, -1, NULL) == MGEC__INVAL);
    mu_check(MemeString_isEqual(AS_MMSTR_C(&a), text, 2, &result) == 0 && result == 0);
    mu_check(reads == 0);
    mu_check(MemeString_isEqualWithOther(AS_MMSTR_C(&a), AS_MMSTR_C(&b), &result) == 0 && result == 1);
    mu_check(reads == 12);
    reads = 0;
    mu_check(MemeString_isEqualWithOther(AS_MMSTR_C(&a), AS_MMSTR_C(&a), &result) == 0 && result == 1);
    mu_check(reads == 11);
    reads = 0;
    mu_check(MemeString_compare(AS_MMSTR_C(&a), AS_MMSTR_C(&a)) == 0 && reads == 0);
    mu_check(MemeString_compare(AS_MMSTR_C(&b), AS_MMSTR_C(&a)) == 0 && reads == 21);
    reads = 0;
    mu_check(MemeString_compareByUtf8bytes(AS_MMSTR_C(&a), (const mmbyte_t*)text, -1) == 0);
    mu_check(reads == 1);
    reads = 0;
    mu_check(MemeString_isOnlyAscii(AS_MMSTR_C(&b), &result) == 0 && result == 1);
    mu_check(reads == 2);
    mmstrstk_uninit(&a);
    mmstrstk_uninit(&b);
    mu_check(left.data == NULL && right.data == NULL);
}

MU_TEST(test_string_is_equal_other)
{
    mmstrstk_t a, b;
    init_from_cstr(&a, "hello");
    init_from_cstr(&b, "hello");
    int result;
    int rc = MemeString_isEqualWithOther(AS_MMSTR_C(&a), AS_MMSTR_C(&b), &result);
    mu_assert(rc == 0, "isEqualWithOther should succeed");
    mu_assert(result != 0, "'hello' == 'hello'");

    init_from_cstr(&b, "world");
    rc = MemeString_isEqualWithOther(AS_MMSTR_C(&a), AS_MMSTR_C(&b), &result);
    mu_assert(rc == 0, "isEqualWithOther should succeed");
    mu_assert(result == 0, "'hello' != 'world'");
    mmstrstk_uninit(&a);
    mmstrstk_uninit(&b);
}

MU_TEST(test_string_compare)
{
    mmstrstk_t a, b;
    init_from_cstr(&a, "abc");
    init_from_cstr(&b, "abd");
    int cmp = MemeString_compare(AS_MMSTR_C(&a), AS_MMSTR_C(&b));
    mu_assert(cmp < 0, "'abc' < 'abd'");

    cmp = MemeString_compare(AS_MMSTR_C(&b), AS_MMSTR_C(&a));
    mu_assert(cmp > 0, "'abd' > 'abc'");

    init_from_cstr(&b, "abc");
    cmp = MemeString_compare(AS_MMSTR_C(&a), AS_MMSTR_C(&b));
    mu_assert(cmp == 0, "'abc' == 'abc'");
    mmstrstk_uninit(&a);
    mmstrstk_uninit(&b);
}

MU_TEST(test_string_compare_by_utf8)
{
    mmstrstk_t a;
    init_from_cstr(&a, "abc");
    int cmp = MemeString_compareByUtf8bytes(AS_MMSTR_C(&a), (const mmbyte_t*)"abd", 3);
    mu_assert(cmp < 0, "'abc' < 'abd'");
    mmstrstk_uninit(&a);
}

MU_TEST(test_string_shared_storage_types)
{
    mmstrstk_t s;
    mmstrstk_init(&s);
    mu_assert(MemeString_isSharedStorageTypes(AS_MMSTR_C(&s)) == 0, "small storage is not shared");
    mmstrstk_uninit(&s);
}

MU_TEST(test_string_storage_limit)
{
    mmint_t small_limit = MemeStringOption_getStorageSmallLimit();
    mu_assert(small_limit > 0, "small storage limit should be > 0");

    mmint_t medium_limit = MemeStringOption_getStorageMediumLimit();
    mu_assert(medium_limit >= 0, "medium storage limit should be >= 0");
}

MU_TEST_SUITE(test_meme_string_basics)
{
    MU_RUN_TEST(test_string_init_empty);
    MU_RUN_TEST(test_string_init_by_u8);
    MU_RUN_TEST(test_string_init_by_u8_null);
    MU_RUN_TEST(test_string_init_by_other);
    MU_RUN_TEST(test_string_init_by_other_null);
    MU_RUN_TEST(test_string_init_by_rune);
    MU_RUN_TEST(test_string_init_by_rune_ascii_matrix);
    MU_RUN_TEST(test_string_init_by_rune_cjk_matrix);
    MU_RUN_TEST(test_string_init_by_rune_emoji_matrix);
    MU_RUN_TEST(test_string_init_by_rune_oversized_repeat);
    MU_RUN_TEST(test_string_init_by_u16);
    MU_RUN_TEST(test_string_init_by_hex);
    MU_RUN_TEST(test_string_init_by_hex_with_sep);
    MU_RUN_TEST(test_string_init_cond_copy);
    MU_RUN_TEST(test_string_c_str);
    MU_RUN_TEST(test_string_storage_type);
    MU_RUN_TEST(test_string_byte_size);
    MU_RUN_TEST(test_string_is_empty_nonempty);
    MU_RUN_TEST(test_string_assign);
    MU_RUN_TEST(test_string_assign_null);
    MU_RUN_TEST(test_string_assign_by_utf8);
    MU_RUN_TEST(test_string_reset);
    MU_RUN_TEST(test_string_swap);
    MU_RUN_TEST(test_string_is_only_ascii);
    MU_RUN_TEST(test_string_contains_only_ascii);
    MU_RUN_TEST(test_string_is_only_ascii_null_result);
    MU_RUN_TEST(test_string_is_only_ascii_boundary_bytes);
    MU_RUN_TEST(test_string_is_only_ascii_embedded_nul);
    MU_RUN_TEST(test_string_is_only_ascii_large_storage);
    MU_RUN_TEST(test_string_ascii_view_boundaries);
    MU_RUN_TEST(test_string_front_back);
    MU_RUN_TEST(test_string_is_equal);
    MU_RUN_TEST(test_string_is_equal_other);
    MU_RUN_TEST(test_string_equal_byte_ranges);
    MU_RUN_TEST(test_string_equal_overlapping_views);
    MU_RUN_TEST(test_string_equal_user_callbacks);
    MU_RUN_TEST(test_string_compare);
    MU_RUN_TEST(test_string_compare_by_utf8);
    MU_RUN_TEST(test_string_shared_storage_types);
    MU_RUN_TEST(test_string_storage_limit);
}

#endif // TEST_MEME_STRING_BASICS_H_INCLUDED
