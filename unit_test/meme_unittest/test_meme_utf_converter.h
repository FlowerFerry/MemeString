#ifndef TEST_MEME_UTF_CONVERTER_H_INCLUDED
#define TEST_MEME_UTF_CONVERTER_H_INCLUDED

#include <minunit.h>
#include <meme/utf/converter.h>
#include <meme/utf/u8rune.h>
#include <meme/utf/u16rune.h>
#include <meme/utf/u32rune.h>
#include <mego/err/ec.h>
#include <string.h>

MU_TEST(test_utf_converter_selection)
{
    volatile mmutf_converter_t* active = mmutf_get_best_converter();
    mu_check(active != NULL);
    mu_check(mmutf_set_converter(NULL) == MGEC__INVAL);
    mu_check(mmutf_get_best_converter() == active);
    mu_check(mmutf_set_converter(active) == 0);
    mu_check(mmutf_get_best_converter() == active);
}

MU_TEST(test_utf_converter_mixed_widths)
{
    /* ASCII, embedded NUL, U+00A2, U+4E2D and U+1F600. */
    const mmbyte_t bytes[] = { 'A', 0, 0xC2, 0xA2, 0xE4, 0xB8, 0xAD, 0xF0, 0x9F, 0x98, 0x80 };
    const uint16_t units[] = { 'A', 0, 0xA2, 0x4E2D, 0xD83D, 0xDE00 };
    mmbyte_t out8[12] = { 0 };
    uint16_t out16[7] = { 0 };
    out8[11] = 0xAA;
    out16[6] = 0xAAAA;

    mu_check(mmutf_u8valid(bytes, 11) == 11);
    mu_check(mmutf_u16valid(units, 6) == 6);
    mu_check(mmutf_u8rune_size(bytes, 11) == 5);
    mu_check(mmutf_u16rune_size(units, 6) == 5);
    mu_check(mmutf_char_size_u16from8(bytes, 11) == 6);
    mu_check(mmutf_char_size_u8from16(units, 6) == 11);
    mu_check(mmutf_convert_u8to16(bytes, 11, out16) == 6);
    mu_check(mmutf_convert_u16to8(units, 6, out8) == 11);
    mu_check(memcmp(units, out16, sizeof(units)) == 0 && out16[6] == 0xAAAA);
    mu_check(memcmp(bytes, out8, sizeof(bytes)) == 0 && out8[11] == 0xAA);
}

MU_TEST(test_utf_converter_valid_prefix)
{
    /* A truncated sequence, then the same sequence with a bad continuation. */
    const mmbyte_t bytes[] = { 0xE4, 0xB8, 0xAD, 0xF0, 0x9F, 'x', 'y' };
    const uint16_t units[] = { 0x4E2D, 0xD83D, 'x', 'y' };
    mmbyte_t out8[12];
    uint16_t out16[7];
    memset(out8, 0xAA, sizeof(out8));
    memset(out16, 0xAA, sizeof(out16));

    mu_check(mmutf_u8valid(bytes, 0) == 0);
    mu_check(mmutf_u16valid(units, 0) == 0);
    mu_check(mmutf_convert_u8to16(bytes, 0, out16) == 0 && out16[0] == 0xAAAA);
    mu_check(mmutf_convert_u16to8(units, 0, out8) == 0 && out8[0] == 0xAA);
    for (int n = 4; n <= 7; ++n) {
        mu_check(mmutf_u8valid(bytes, n) == 3);
        mu_check(mmutf_char_size_u16from8(bytes, n) == 1);
        mu_check(mmutf_convert_u8to16(bytes, n, out16) == 1);
        mu_check(out16[0] == 0x4E2D && out16[1] == 0xAAAA);
    }
    for (int n = 2; n <= 4; ++n) {
        mu_check(mmutf_u16valid(units, n) == 1);
        mu_check(mmutf_char_size_u8from16(units, n) == 3);
        mu_check(mmutf_convert_u16to8(units, n, out8) == 3);
        mu_check(memcmp(bytes, out8, 3) == 0 && out8[3] == 0xAA);
    }
}

MU_TEST(test_utf_converter_overlong_nul)
{
    const mmbyte_t leads[] = { 0xC0, 0xE0, 0xF0, 0xF8, 0xFC };
    for (int n = 2; n <= 6; ++n) {
        mmbyte_t bytes[] = { 0, 0x80, 0x80, 0x80, 0x80, 0x80, 0 };
        uint16_t out[8] = { 0 };
        bytes[0] = leads[n - 2];
        bytes[n] = 'Z';
        mu_check(mmutf_u32char_size_from8(bytes, n, NULL) == n);
        mu_check(mmutf_char_size_u16from8(bytes, n + 1) == n + 1);
        mu_check(mmutf_convert_u8to16(bytes, n + 1, out) == n + 1);
        for (int i = 0; i < n; ++i)
            mu_check(out[i] == 0xFFFD);
        mu_check(out[n] == 'Z');
    }
}

MU_TEST(test_utf_rune_consumed_units)
{
    const mmbyte_t bytes[] = { 0xF0, 0x9F, 0x98, 0x80 };
    const uint16_t pair[] = { 0xD83D, 0xDE00 };
    const uint32_t value = 0x1F600;
    int consumed = 0;
    mu_check(mmutf_u8char_size_from16(pair, 2, &consumed) == 4 && consumed == 2);
    mu_check(mmutf_u16char_size_from8(bytes, 4, &consumed) == 2 && consumed == 4);
    mu_check(mmutf_u16char_size_from32(&value, 1, &consumed) == 2 && consumed == 1);
    mu_check(mmutf_u32char_size_from16(pair, 2, &consumed) == 1 && consumed == 2);
    mu_check(mmutf_u32char_size_from8(bytes, 4, &consumed) == 1 && consumed == 4);
    mu_check(mmutf_u8char_size_from32(&value, 1, &consumed) == 4 && consumed == 1);
    mu_check(mmutf_u8char_size_from16(pair, 1, NULL) == -1);
    mu_check(mmutf_u16char_size_from8(bytes, 3, NULL) == -1);
    mu_check(mmutf_u32char_size_from8(bytes, 3, NULL) == -1);
}

MU_TEST(test_utf_rune_capacity_and_width)
{
    /* The library deliberately supports 5- and 6-byte sequences. */
    static const struct {
        uint32_t value;
        int width;
        mmbyte_t bytes[6];
    } cases[] = {
        { 0x7F,       1, { 0x7F } },
        { 0x80,       2, { 0xC2, 0x80 } },
        { 0x800,      3, { 0xE0, 0xA0, 0x80 } },
        { 0x10000,    4, { 0xF0, 0x90, 0x80, 0x80 } },
        { 0x200000,   5, { 0xF8, 0x88, 0x80, 0x80, 0x80 } },
        { 0x4000000,  6, { 0xFC, 0x84, 0x80, 0x80, 0x80, 0x80 } },
        { 0x7FFFFFFF, 6, { 0xFD, 0xBF, 0xBF, 0xBF, 0xBF, 0xBF } }
    };
    mmbyte_t buf[7];
    uint16_t pair[2] = { 0xAAAA, 0xAAAA };
    uint32_t decoded = 0;
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
        const int n = cases[i].width;
        memset(buf, 0xAA, sizeof(buf));
        mu_check(mmutf_u8rune_char_size(cases[i].bytes[0]) == n);
        mu_check(mmutf_u8char_size_from32(&cases[i].value, 1, NULL) == n);
        mu_check(mmutf_u8rune_set_u32(buf, n - 1, cases[i].value) == -1);
        mu_check(buf[0] == 0xAA && buf[n - 1] == 0xAA);
        mu_check(mmutf_u8rune_set_u32(buf, n, cases[i].value) == n);
        mu_check(memcmp(buf, cases[i].bytes, n) == 0 && buf[n] == 0xAA);
        mu_check(mmutf_u8rune_valid(buf, n) == n);
        mu_check(mmutf_u8rune_prev_char_size(buf, buf + n) == n);
        mu_check(mmutf_u8rune_get_u32(buf, n, &decoded) == n);
        mu_check(decoded == cases[i].value);
        mu_check(mmutf_u8rune_valid(buf, n - 1) == -1);
        mu_check(mmutf_u8rune_get_u32(buf, n - 1, &decoded) == -1);
        buf[n - 1] = 0xFF;
        mu_check(mmutf_u8rune_valid(buf, n) == -1);
        mu_check(mmutf_u8rune_get_u32(buf, n, &decoded) == -1);
    }
    mu_check(mmutf_u8rune_set_u32(buf, 6, 0x80000000u) == -1);
    mu_check(mmutf_u16rune_set_u32(pair, 1, 0x10000) == -1);
    mu_check(pair[0] == 0xAAAA && pair[1] == 0xAAAA);
    mu_check(mmutf_u16rune_set_u32(pair, 2, 0x110000) == -1);
}

MU_TEST_SUITE(test_meme_utf_converter)
{
    MU_RUN_TEST(test_utf_converter_selection);
    MU_RUN_TEST(test_utf_converter_mixed_widths);
    MU_RUN_TEST(test_utf_converter_valid_prefix);
    MU_RUN_TEST(test_utf_converter_overlong_nul);
    MU_RUN_TEST(test_utf_rune_consumed_units);
    MU_RUN_TEST(test_utf_rune_capacity_and_width);
}

#endif
