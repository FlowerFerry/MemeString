#ifndef TEST_MEME_STRING_INDEX_H_INCLUDED
#define TEST_MEME_STRING_INDEX_H_INCLUDED

#include <minunit.h>
#include "test_shared.h"

static int is_digit_cond(MemeByte_t ch, void* _user_data)
{
    (void)_user_data;
    return (ch >= '0' && ch <= '9') ? 1 : 0;
}

MU_TEST(test_index_of_with_utf8bytes_found)
{
    mmstrstk_t s;
    init_cstr(&s, "hello world");
    mmint_t pos = MemeString_indexOfWithUtf8bytes(AS_MMSTR_C(&s), 0,
        (const mmbyte_t*)"world", 5, MemeFlag_AllSensitive);
    mu_assert(pos == 6, "'world' should be at index 6");
    mmstrstk_uninit(&s);
}

MU_TEST(test_index_of_with_utf8bytes_not_found)
{
    mmstrstk_t s;
    init_cstr(&s, "hello");
    mmint_t pos = MemeString_indexOfWithUtf8bytes(AS_MMSTR_C(&s), 0,
        (const mmbyte_t*)"xyz", 3, MemeFlag_AllSensitive);
    mu_assert(pos < 0, "'xyz' should not be found");
    mmstrstk_uninit(&s);
}

MU_TEST(test_index_of_with_utf8bytes_insensitive)
{
    mmstrstk_t s;
    init_cstr(&s, "Hello World");
    mmint_t pos = MemeString_indexOfWithUtf8bytes(AS_MMSTR_C(&s), 0,
        (const mmbyte_t*)"world", 5, MemeFlag_AllInsensitive);
    mu_assert(pos == 6, "'world' (case insensitive) should be found at index 6");
    mmstrstk_uninit(&s);
}

MU_TEST(test_index_of_with_utf8bytes_case_sensitive_flag)
{
    mmstrstk_t s;
    init_cstr(&s, "Hello World");
    mmint_t pos = MemeString_indexOfWithUtf8bytes(AS_MMSTR_C(&s), 0,
        (const mmbyte_t*)"world", 5, MemeFlag_CaseSensitive);
    mu_assert(pos < 0, "'world' (case sensitive) should NOT match 'World'");
    mmstrstk_uninit(&s);
}

MU_TEST(test_last_index_of_with_utf8bytes_insensitive)
{
    mmstrstk_t s;
    init_cstr(&s, "Hello Hello");
    mmint_t pos = MemeString_lastIndexOfWithUtf8bytes(AS_MMSTR_C(&s), -1,
        (const mmbyte_t*)"hello", 5, MemeFlag_AllInsensitive);
    mu_assert(pos == 6, "last 'hello' (case insensitive) should be at index 6");
    mmstrstk_uninit(&s);
}

MU_TEST(test_match_count_insensitive)
{
    mmstrstk_t s;
    init_cstr(&s, "AbC aBc abc");
    mmint_t cnt = MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 0,
        (const mmbyte_t*)"abc", 3, MemeFlag_AllInsensitive);
    mu_assert(cnt == 3, "there should be 3 case-insensitive 'abc' matches");
    mmstrstk_uninit(&s);
}

MU_TEST(test_starts_match_insensitive)
{
    mmstrstk_t s;
    init_cstr(&s, "Hello World");
    mu_assert(MemeString_startsMatchWithUtf8bytes(AS_MMSTR_C(&s),
        (const mmbyte_t*)"hello", 5, MemeFlag_AllInsensitive) != 0,
        "should start with 'hello' (case insensitive)");
    mmstrstk_uninit(&s);
}

MU_TEST(test_ends_match_insensitive)
{
    mmstrstk_t s;
    init_cstr(&s, "Hello World");
    mu_assert(MemeString_endsMatchWithUtf8bytes(AS_MMSTR_C(&s),
        (const mmbyte_t*)"WORLD", 5, MemeFlag_AllInsensitive) != 0,
        "should end with 'WORLD' (case insensitive)");
    mmstrstk_uninit(&s);
}

MU_TEST(test_affix_matching_binary_case_flags)
{
    const char text[] = "I\0Z-\xC3\x89-\0Ab";
    mmstrstk_t s, prefix, suffix;
    mu_check(mmstrstk_init_by_u8(&s, text, sizeof(text) - 1) == 0);
    mu_check(mmstrstk_init_by_u8(&prefix, "i\0z", 3) == 0);
    mu_check(mmstrstk_init_by_u8(&suffix, "\0aB", 3) == 0);
    mu_check(MemeString_startsMatchWithOther(AS_MMSTR_C(&s), AS_MMSTR_C(&prefix), MemeFlag_AllInsensitive));
    mu_check(MemeString_endsMatchWithOther(AS_MMSTR_C(&s), AS_MMSTR_C(&suffix), MemeFlag_AllInsensitive));
    mu_check(!MemeString_startsMatchWithOther(AS_MMSTR_C(&s), AS_MMSTR_C(&prefix), MemeFlag_CaseSensitive));
    mu_check(!MemeString_endsMatchWithOther(AS_MMSTR_C(&s), AS_MMSTR_C(&suffix), MemeFlag_AllSensitive));
    /* Folding is ASCII-only and must continue past embedded NULs. */
    mu_check(!MemeString_startsMatchWithUtf8bytes(AS_MMSTR_C(&s),
        (const mmbyte_t*)"i\0x", 3, MemeFlag_AllInsensitive));
    mu_check(!MemeString_endsMatchWithUtf8bytes(AS_MMSTR_C(&s),
        (const mmbyte_t*)"\xC3\xA9-\0aB", 6, MemeFlag_AllInsensitive));
    mmstrstk_uninit(&prefix);
    mmstrstk_uninit(&suffix);
    mmstrstk_uninit(&s);
}

MU_TEST(test_index_of_with_utf8bytes_offset)
{
    mmstrstk_t s;
    init_cstr(&s, "hello hello");
    mmint_t pos = MemeString_indexOfWithUtf8bytes(AS_MMSTR_C(&s), 6,
        (const mmbyte_t*)"hello", 5, MemeFlag_AllSensitive);
    mu_assert(pos == 6, "second 'hello' should be at index 6");
    mmstrstk_uninit(&s);
}

MU_TEST(test_index_of_with_byte)
{
    mmstrstk_t s;
    init_cstr(&s, "hello");
    mmint_t pos = MemeString_indexOfWithByte(AS_MMSTR_C(&s), 0, 'l', MemeFlag_CaseSensitive);
    mu_assert(pos == 2, "'l' should be at index 2");
    mmstrstk_uninit(&s);
}

MU_TEST(test_index_of_with_other)
{
    mmstrstk_t s, needle;
    init_cstr(&s, "hello world");
    init_cstr(&needle, "world");
    mmint_t pos = MemeString_indexOfWithOther(AS_MMSTR_C(&s), 0, AS_MMSTR_C(&needle), MemeFlag_AllSensitive);
    mu_assert(pos == 6, "'world' should be at index 6");
    mmstrstk_uninit(&s);
    mmstrstk_uninit(&needle);
}

MU_TEST(test_last_index_of_with_utf8bytes)
{
    mmstrstk_t s;
    init_cstr(&s, "hello hello");
    mmint_t pos = MemeString_lastIndexOfWithUtf8bytes(AS_MMSTR_C(&s), -1,
        (const mmbyte_t*)"hello", 5, MemeFlag_AllSensitive);
    mu_assert(pos == 6, "last 'hello' should be at index 6");
    mmstrstk_uninit(&s);
}

MU_TEST(test_match_count_with_utf8bytes)
{
    mmstrstk_t s;
    init_cstr(&s, "a,b,c,d");
    mmint_t cnt = MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 0,
        (const mmbyte_t*)",", 1, MemeFlag_CaseSensitive);
    mu_assert(cnt == 3, "there should be 3 commas");
    mmstrstk_uninit(&s);
}

MU_TEST(test_alternating_search_probes)
{
    mmbyte_t data[1024];
    mmstrstk_t s;
    /* The first endpoint candidate fails. Every subsequent "ab" passes
     * the interior filter, but only the final window matches the tail. */
    data[0] = data[1] = 'a';
    for (size_t i = 2; i < sizeof(data); ++i)
        data[i] = (i & 1) ? 'b' : 'a';
    data[sizeof(data) - 1] = 'a';
    mu_check(MemeStringStack_initByU8bytes(&s, sizeof(s), data, sizeof(data)) == 0);
    mu_check(MemeString_indexOfWithUtf8bytes(AS_MMSTR_C(&s), 0,
        (const mmbyte_t*)"abaa", 4, MemeFlag_AllSensitive) == 1020);
    mmstrstk_uninit(&s);
}

MU_TEST(test_long_periodic_matches)
{
    const int widths[] = { 64, 65, 128, 129, 257 };
    const mmbyte_t cycle[] = { 'a', 'b', 'a', 0, 0xFF };
    mmbyte_t data[3 + 1020 + 257], pattern[258];
    mmbyte_t* key = pattern + 1;
    for (size_t j = 0; j < sizeof(widths) / sizeof(widths[0]); ++j) {
        const int n = widths[j];
        for (int period = 1; period <= 5; period += 4) {
            mmstrstk_t s;
            mmvbstk_t vb;
            const int len = 3 + 1020 + n;
            memset(data, '#', 3);
            for (int i = 3; i < len; ++i)
                data[i] = cycle[(i - 3) % period];
            memcpy(key, data + 3, n);
            mu_check(MemeStringStack_initByU8bytes(&s, sizeof(s), data, len) == 0);
            mu_check(MemeVariableBufferStack_initByBytes(&vb, sizeof(vb), data, len) == 0);
            /* All legal hits are 3 + k * period, including the last start. */
            mu_check(MemeString_indexOfWithUtf8bytes(AS_MMSTR_C(&s), 4, key, n,
                MemeFlag_CaseSensitive) == 3 + period);
            mu_check(MemeString_lastIndexOfWithUtf8bytes(AS_MMSTR_C(&s), len - 1, key, n,
                MemeFlag_AllSensitive) == len - n - period);
            mu_check(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), -1, key, n,
                MemeFlag_AllSensitive) == 1 + 1020 / period);
            mu_check(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 4, key, n,
                MemeFlag_CaseSensitive) == 1020 / period);
            mu_check(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), len - n + 1,
                key, n, MemeFlag_AllSensitive) == 0);
            /* A buffer greedily skips each entire match, then realigns. */
            const int step = ((n + period - 1) / period) * period;
            mu_check(MemeVariableBuffer_indexOfWithBytes(AS_MMVB_C(&vb), len - n, key, n) == len - n);
            mu_check(MemeVariableBuffer_countWithBytes(AS_MMVB_C(&vb), key, n) == 1 + 1020 / step);
            MemeVariableBufferStack_unInit(&vb, sizeof(vb));
            mmstrstk_uninit(&s);
        }
    }
}

MU_TEST(test_long_match_candidate_boundaries)
{
    const int widths[] = { 64, 65, 128, 129 };
    mmbyte_t data[129 + 512], key[129];
    for (size_t i = 0; i < sizeof(widths) / sizeof(widths[0]); ++i) {
        const int n = widths[i];
        const int len = n + 512;
        mmstrstk_t s;
        memset(data, 'a', len);
        memset(key, 'a', n);
        key[17] = 0;
        key[18] = 0xFF;
        key[19] = 'B';
        memcpy(data + 512, key, n);
        mu_check(MemeStringStack_initByU8bytes(&s, sizeof(s), data, len) == 0);
        for (int start = 0; start <= 1; ++start) { /* 513 and 512 candidate starts */
            mu_check(MemeString_indexOfWithUtf8bytes(AS_MMSTR_C(&s), start, key, n,
                MemeFlag_AllSensitive) == 512);
            mu_check(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), start, key, n,
                MemeFlag_AllSensitive) == 1);
            mu_check(MemeString_indexOfWithUtf8bytesAndSizeLimit(AS_MMSTR_C(&s), start,
                len - start - 1, key, n, MemeFlag_AllSensitive) == -1);
        }
        mmstrstk_uninit(&s);

        /* Two earlier hits share a 17-byte border. Only the first and
         * the final hit are non-overlapping. Each NUL fixes one start. */
        mmvbstk_t vb;
        memcpy(data + 5, key, n);
        memcpy(data + 5 + n - 17, key, n);
        mu_check(MemeStringStack_initByU8bytes(&s, sizeof(s), data, len) == 0);
        mu_check(MemeVariableBufferStack_initByBytes(&vb, sizeof(vb), data, len) == 0);
        mu_check(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 0, key, n,
            MemeFlag_AllSensitive) == 3);
        mu_check(MemeVariableBuffer_countWithBytes(AS_MMVB_C(&vb), key, n) == 2);
        key[19] = 'b';
        mu_check(MemeString_indexOfWithUtf8bytes(AS_MMSTR_C(&s), 6, key, n,
            MemeFlag_AllInsensitive) == 5 + n - 17);
        mu_check(MemeString_lastIndexOfWithUtf8bytes(AS_MMSTR_C(&s), 512, key, n,
            MemeFlag_AllInsensitive) == 5 + n - 17);
        mu_check(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 0, key, n,
            MemeFlag_AllInsensitive) == 3);
        mu_check(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 0, key, n,
            MemeFlag_CaseSensitive) == 0);
        MemeVariableBufferStack_unInit(&vb, sizeof(vb));
        mmstrstk_uninit(&s);
    }
}

MU_TEST(test_single_byte_count_boundaries)
{
    /* 255 full AVX2 vectors fit in the byte counters before a reduction. */
    const mmint_t lengths[] = { 0, 1, 8, 9, 21, 22, 31, 32, 33, 63, 64, 65,
        127, 128, 129, 199, 200, 201, 511, 512, 513, 8159, 8160, 8161, 8192, 16320, 16385 };
    const mmbyte_t keys[] = { 0, 0xff, 'x' };
    mmbyte_t data[16385];
    for (int pass = 0; pass < 2; ++pass) {
        for (mmint_t i = 0; i < (mmint_t)sizeof(data); ++i)
            data[i] = pass && (i % 7 == 0 || i % 32 == 31) ? 0xff : 0;
        for (size_t j = 0; j < sizeof(lengths) / sizeof(lengths[0]); ++j) {
            const mmint_t len = lengths[j];
            mmstrstk_t s;
            mmvbstk_t vb;
            mu_check(MemeStringStack_initByU8bytes(&s, MMSTR__OBJ_SIZE, data, len) == 0);
            mu_check(MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, data, len) == 0);
            for (size_t k = 0; k < sizeof(keys); ++k) {
                mmint_t expected = 0;
                for (mmint_t i = 0; i < len; ++i)
                    expected += data[i] == keys[k];
                mu_check(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 0,
                    &keys[k], 1, MemeFlag_AllSensitive) == expected);
                mu_check(MemeVariableBuffer_countWithByte(AS_MMVB_C(&vb), keys[k]) == expected);
                mu_check(MemeVariableBuffer_countWithBytes(AS_MMVB_C(&vb), &keys[k], 1) == expected);
                mu_check(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 1,
                    &keys[k], 1, MemeFlag_CaseSensitive) == expected - (len && data[0] == keys[k]));
            }
            MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
            mmstrstk_uninit(&s);
        }
    }
}

MU_TEST(test_single_byte_count_fallbacks)
{
    const mmbyte_t needle[] = "aa";
    mmstrstk_t s;
    mmvbstk_t vb;
    init_cstr(&s, "aaaA");
    mu_check(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 0,
        needle, 1, MemeFlag_AllInsensitive) == 4);
    mu_check(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 0,
        (const mmbyte_t*)"a", -1, MemeFlag_AllSensitive) == 3);
    mu_check(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 0,
        NULL, 1, MemeFlag_AllSensitive) == 0);
    mu_check(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 0,
        needle, 2, MemeFlag_AllSensitive) == 2);
    mu_check(MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"aaaA", 4) == 0);
    mu_check(MemeVariableBuffer_countWithBytes(AS_MMVB_C(&vb), needle, 2) == 1);
    mu_check(MemeVariableBuffer_countWithBytes(AS_MMVB_C(&vb), needle, -1) == 0);
    mu_check(MemeVariableBuffer_countWithBytes(AS_MMVB_C(&vb), NULL, 1) == 0);
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
    mmstrstk_uninit(&s);
}

struct count_user_source {
    const char* text;
    int* reads;
    int* releases;
};

static const char* count_user_data(const void* obj)
{
    const struct count_user_source* source = (const struct count_user_source*)obj;
    ++*source->reads;
    return source->text;
}

static size_t count_user_size(const void* obj)
{
    return strlen(((const struct count_user_source*)obj)->text);
}

static void count_user_release(void* obj)
{
    ++*((struct count_user_source*)obj)->releases;
}

MU_TEST(test_single_byte_count_user_callbacks)
{
    int reads = 0, releases = 0;
    struct count_user_source source = { "x012345678901234567890123456789x", &reads, &releases };
    mmstrstk_t s;
    mu_check(MemeStringStack_initTakeOverUserObject(&s, MMSTR__OBJ_SIZE,
        &source, count_user_release, count_user_data, count_user_size) == 0);
    const int before = reads;
    mu_check(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), MemeString_byteSize(AS_MMSTR_C(&s)),
        (const mmbyte_t*)"x", 1, MemeFlag_AllSensitive) == 0);
    mu_check(reads == before);
    mu_check(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 0,
        (const mmbyte_t*)"x", 1, MemeFlag_AllSensitive) == 2);
    /* The original search reads once per match plus one final lookup. */
    mu_check(reads - before == 3);
    mu_check(releases == 0);
    mmstrstk_uninit(&s);
    mu_check(releases == 1);
}

MU_TEST(test_long_count_user_callbacks)
{
    int reads = 0, releases = 0;
    char text[650];
    memset(text, 'a', sizeof(text) - 1);
    text[sizeof(text) - 1] = 0;
    struct count_user_source source = { text, &reads, &releases };
    mmstrstk_t s;
    mu_check(MemeStringStack_initTakeOverUserObject(&s, MMSTR__OBJ_SIZE,
        &source, count_user_release, count_user_data, count_user_size) == 0);
    const int before = reads;
    mu_check(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 0,
        (const mmbyte_t*)text, 129, MemeFlag_AllSensitive) == 521);
    mu_check(reads - before == 522);
    mmstrstk_uninit(&s);
    mu_check(releases == 1);
}

MU_TEST(test_match_count_offset_bounds)
{
    mmstrstk_t s, empty;

    init_cstr(&s, "abc");
    init_cstr(&empty, "");

    /* Offset at the last byte still searches from there. */
    mu_assert(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 2,
        (const mmbyte_t*)"c", 1, MemeFlag_AllSensitive) == 1,
        "offset at the last byte must still count 'c'");

    /* Offset at/past the end counts nothing and agrees with indexOf (-1). */
    mu_assert(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 3,
        (const mmbyte_t*)"c", 1, MemeFlag_AllSensitive) == 0,
        "offset == count must return 0 matches");
    mu_assert(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 4,
        (const mmbyte_t*)"c", 1, MemeFlag_AllSensitive) == 0,
        "offset > count must return 0 matches");
    mu_assert(MemeString_indexOfWithUtf8bytes(AS_MMSTR_C(&s), 3,
        (const mmbyte_t*)"c", 1, MemeFlag_AllSensitive) == -1,
        "indexOf at offset == count must be -1");
    mu_assert(MemeString_indexOfWithUtf8bytes(AS_MMSTR_C(&s), 4,
        (const mmbyte_t*)"c", 1, MemeFlag_AllSensitive) == -1,
        "indexOf past the end must be -1");
    mu_assert(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), MMINT_MAX,
        (const mmbyte_t*)"c", 1, MemeFlag_AllSensitive) == 0,
        "offset at MMINT_MAX must return 0 matches");

    /* Non-matching needle returns 0 at both valid and out-of-range offsets. */
    mu_assert(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 0,
        (const mmbyte_t*)"z", 1, MemeFlag_AllSensitive) == 0,
        "absent needle must count 0");
    mu_assert(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), 4,
        (const mmbyte_t*)"z", 1, MemeFlag_AllSensitive) == 0,
        "absent needle at out-of-range offset must count 0");

    /* Negative offset clamps to 0. */
    mu_assert(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&s), -1,
        (const mmbyte_t*)"c", 1, MemeFlag_AllSensitive) == 1,
        "negative offset must clamp to 0");

    /* Empty string returns 0 for every offset. */
    mu_assert(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&empty), 0,
        (const mmbyte_t*)"c", 1, MemeFlag_AllSensitive) == 0,
        "empty string must count 0 at offset 0");
    mu_assert(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&empty), 1,
        (const mmbyte_t*)"c", 1, MemeFlag_AllSensitive) == 0,
        "empty string must count 0 at offset 1");

    /* Overlapping matches keep the existing rule. */
    init_cstr(&empty, "aaaa");
    mu_assert(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&empty), 0,
        (const mmbyte_t*)"aa", 2, MemeFlag_AllSensitive) == 3,
        "'aaaa' must count 3 overlapping 'aa' matches");
    mu_assert(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&empty), 3,
        (const mmbyte_t*)"aa", 2, MemeFlag_AllSensitive) == 0,
        "offset 3 on 'aaaa' must count 0 matches");
    mu_assert(MemeString_matchCountWithUtf8bytes(AS_MMSTR_C(&empty), 4,
        (const mmbyte_t*)"aa", 2, MemeFlag_AllSensitive) == 0,
        "offset 4 on 'aaaa' must count 0 matches");

    mmstrstk_uninit(&s);
    mmstrstk_uninit(&empty);
}

MU_TEST(test_starts_match_with_utf8bytes)
{
    mmstrstk_t s;
    init_cstr(&s, "hello world");
    mu_assert(MemeString_startsMatchWithUtf8bytes(AS_MMSTR_C(&s),
        (const mmbyte_t*)"hello", 5, MemeFlag_CaseSensitive) != 0,
        "should start with 'hello'");
    mu_assert(MemeString_startsMatchWithUtf8bytes(AS_MMSTR_C(&s),
        (const mmbyte_t*)"world", 5, MemeFlag_CaseSensitive) == 0,
        "should not start with 'world'");
    mmstrstk_uninit(&s);
}

MU_TEST(test_ends_match_with_utf8bytes)
{
    mmstrstk_t s;
    init_cstr(&s, "hello world");
    mu_assert(MemeString_endsMatchWithUtf8bytes(AS_MMSTR_C(&s),
        (const mmbyte_t*)"world", 5, MemeFlag_CaseSensitive) != 0,
        "should end with 'world'");
    mu_assert(MemeString_endsMatchWithUtf8bytes(AS_MMSTR_C(&s),
        (const mmbyte_t*)"hello", 5, MemeFlag_CaseSensitive) == 0,
        "should not end with 'hello'");
    mmstrstk_uninit(&s);
}

MU_TEST(test_starts_match_with_other)
{
    mmstrstk_t s, prefix;
    init_cstr(&s, "hello world");
    init_cstr(&prefix, "hello");
    mu_assert(MemeString_startsMatchWithOther(AS_MMSTR_C(&s), AS_MMSTR_C(&prefix), MemeFlag_CaseSensitive) != 0,
        "should start with 'hello'");
    mmstrstk_uninit(&s);
    mmstrstk_uninit(&prefix);
}

MU_TEST(test_ends_match_with_other)
{
    mmstrstk_t s, suffix;
    init_cstr(&s, "hello world");
    init_cstr(&suffix, "world");
    mu_assert(MemeString_endsMatchWithOther(AS_MMSTR_C(&s), AS_MMSTR_C(&suffix), MemeFlag_CaseSensitive) != 0,
        "should end with 'world'");
    mmstrstk_uninit(&s);
    mmstrstk_uninit(&suffix);
}

MU_TEST(test_index_by_cond_byte_func)
{
    mmstrstk_t s;
    init_cstr(&s, "abc123");

    mmint_t pos = MemeString_indexByCondByteFunc(AS_MMSTR_C(&s), 0,
        is_digit_cond, NULL);
    mu_assert(pos == 3, "first digit should be at index 3");
    mmstrstk_uninit(&s);
}

MU_TEST(test_index_of_utf8bytes_size_limit)
{
    mmstrstk_t s;
    init_cstr(&s, "hello world");
    mmint_t pos = MemeString_indexOfWithUtf8bytesAndSizeLimit(AS_MMSTR_C(&s), 0, 5,
        (const mmbyte_t*)"o", 1, MemeFlag_CaseSensitive);
    mu_assert(pos == 4, "'o' in first 5 bytes should be at index 4");
    mmstrstk_uninit(&s);
}

MU_TEST_SUITE(test_meme_string_index)
{
    MU_RUN_TEST(test_index_of_with_utf8bytes_found);
    MU_RUN_TEST(test_index_of_with_utf8bytes_not_found);
    MU_RUN_TEST(test_index_of_with_utf8bytes_insensitive);
    MU_RUN_TEST(test_index_of_with_utf8bytes_case_sensitive_flag);
    MU_RUN_TEST(test_index_of_with_utf8bytes_offset);
    MU_RUN_TEST(test_index_of_with_byte);
    MU_RUN_TEST(test_index_of_with_other);
    MU_RUN_TEST(test_last_index_of_with_utf8bytes);
    MU_RUN_TEST(test_last_index_of_with_utf8bytes_insensitive);
    MU_RUN_TEST(test_match_count_with_utf8bytes);
    MU_RUN_TEST(test_alternating_search_probes);
    MU_RUN_TEST(test_long_periodic_matches);
    MU_RUN_TEST(test_long_match_candidate_boundaries);
    MU_RUN_TEST(test_single_byte_count_boundaries);
    MU_RUN_TEST(test_single_byte_count_fallbacks);
    MU_RUN_TEST(test_single_byte_count_user_callbacks);
    MU_RUN_TEST(test_long_count_user_callbacks);
    MU_RUN_TEST(test_match_count_insensitive);
    MU_RUN_TEST(test_match_count_offset_bounds);
    MU_RUN_TEST(test_starts_match_insensitive);
    MU_RUN_TEST(test_ends_match_insensitive);
    MU_RUN_TEST(test_affix_matching_binary_case_flags);
    MU_RUN_TEST(test_starts_match_with_utf8bytes);
    MU_RUN_TEST(test_ends_match_with_utf8bytes);
    MU_RUN_TEST(test_starts_match_with_other);
    MU_RUN_TEST(test_ends_match_with_other);
    MU_RUN_TEST(test_index_by_cond_byte_func);
    MU_RUN_TEST(test_index_of_utf8bytes_size_limit);
}

#endif // TEST_MEME_STRING_INDEX_H_INCLUDED
