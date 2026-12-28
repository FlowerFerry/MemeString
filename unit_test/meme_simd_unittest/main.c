
#include <minunit.h>
#include <meme/simd/simd.h>
#include <string.h>

MU_TEST(ctest_mmsimd_i8_add_001) 
{
    int8_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int8_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int8_t c[15] = { 0 };
    int8_t d[15] = { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30 };
    mmsimd_i8_add(a, b, c, 15);
    mu_assert(memcmp(c, d, 15) == 0, "Error: memcmp(c, d, 16) == 0 failed");
}

MU_TEST(ctest_mmsimd_i8_add_002)
{
    int8_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int8_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int8_t c[32] = { 0 };
    int8_t d[32] = { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32,
        34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62, 64 };
    mmsimd_i8_add(a, b, c, 32);
    mu_assert(memcmp(c, d, 32) == 0, "Error: memcmp(c, d, 32) == 0 failed");
}

MU_TEST(ctest_mmsimd_i8_add_003)
{
    int8_t a[63];
    int8_t b[63];
    int8_t c[63] = { 0 };
    int8_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (int8_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (int8_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = 64;
    }

    mmsimd_i8_add(a, b, c, 63);
    mu_assert(memcmp(c, d, 63) == 0, "Error: memcmp(c, d, 63) == 0 failed");
}

MU_TEST(ctest_mmsimd_i8_add_004)
{
    int8_t a[65] = { 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76,
        77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93,
        94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108,
        109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122,
        123, 124, 125, 126, 127 };
    int8_t b[65] = { 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 
        77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 
        94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 
        109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 
        123, 124, 125, 126, 127 };
    int8_t c[65] = { 0 };
    int8_t d[65] = { 126, 128, 130, 132, 134, 136, 138, 140, 142, 144, 146, 148, 
        150, 152, 154, 156, 158, 160, 162, 164, 166, 168, 170, 172, 174, 176, 178, 
        180, 182, 184, 186, 188, 190, 192, 194, 196, 198, 200, 202, 204, 206, 208, 
        210, 212, 214, 216, 218, 220, 222, 224, 226, 228, 230, 232, 234, 236, 238, 
        240, 242, 244, 246, 248, 250, 252, 254 };
    
    mmsimd_i8_add(a, b, c, 65);
    mu_assert(memcmp(c, d, 65) == 0, "Error: memcmp(c, d, 65) == 0 failed");
}

MU_TEST(ctest_mmsimd_u8_add_001)
{
    uint8_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint8_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint8_t c[15] = { 0 };
    uint8_t d[15] = { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30 };
    mmsimd_u8_add(a, b, c, 15);
    mu_assert(memcmp(c, d, 15) == 0, "Error: memcmp(c, d, 16) == 0 failed");
} 

MU_TEST(ctest_mmsimd_u8_add_002)
{
    uint8_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint8_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint8_t c[32] = { 0 };
    uint8_t d[32] = { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32,
        34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62, 64 };
    mmsimd_u8_add(a, b, c, 32);
    mu_assert(memcmp(c, d, 32) == 0, "Error: memcmp(c, d, 32) == 0 failed");
}

MU_TEST(ctest_mmsimd_u8_add_003)
{
    uint8_t a[63];
    uint8_t b[63];
    uint8_t c[63] = { 0 };
    uint8_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (uint8_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (uint8_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = 64;
    }

    mmsimd_u8_add(a, b, c, 63);
    mu_assert(memcmp(c, d, 63) == 0, "Error: memcmp(c, d, 63) == 0 failed");
}

MU_TEST(ctest_mmsimd_u8_add_004)
{
    uint8_t a[65];
    uint8_t b[65];
    uint8_t c[65] = { 0 };
    uint8_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint8_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (uint8_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 2 * i + 126;
    }

    mmsimd_u8_add(a, b, c, 65);

    mu_assert(memcmp(c, d, 65) == 0, "Error: memcmp(c, d, 65) == 0 failed");

}

MU_TEST(ctest_mmsimd_i16_add_001)
{
    int16_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int16_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int16_t c[15] = { 0 };
    int16_t d[15] = { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30 };
    mmsimd_i16_add(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i16_add_002)
{
    int16_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int16_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int16_t c[32] = { 0 };
    int16_t d[32] = { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32,
        34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62, 64 };
    mmsimd_i16_add(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i16_add_003)
{
    int16_t a[63];
    int16_t b[63];
    int16_t c[63] = { 0 };
    int16_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (int16_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (int16_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = 64;
    }

    mmsimd_i16_add(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i16_add_004)
{
    int16_t a[65];
    int16_t b[65];
    int16_t c[65] = { 0 };
    int16_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (int16_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (int16_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 2 * i + 126;
    }

    mmsimd_i16_add(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_u16_add_001)
{
    uint16_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint16_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint16_t c[15] = { 0 };
    uint16_t d[15] = { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30 };
    mmsimd_u16_add(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u16_add_002)
{
    uint16_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint16_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint16_t c[32] = { 0 };
    uint16_t d[32] = { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32,
        34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62, 64 };
    mmsimd_u16_add(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u16_add_003)
{
    uint16_t a[63];
    uint16_t b[63];
    uint16_t c[63] = { 0 };
    uint16_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (uint16_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (uint16_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = 64;
    }

    mmsimd_u16_add(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u16_add_004)
{
    uint16_t a[65];
    uint16_t b[65];
    uint16_t c[65] = { 0 };
    uint16_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint16_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (uint16_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 2 * i + 126;
    }

    mmsimd_u16_add(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_i32_add_001)
{
    int32_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int32_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int32_t c[15] = { 0 };
    int32_t d[15] = { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30 };
    mmsimd_i32_add(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i32_add_002)
{
    int32_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int32_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int32_t c[32] = { 0 };
    int32_t d[32] = { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32,
        34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62, 64 };
    mmsimd_i32_add(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i32_add_003)
{
    int32_t a[63];
    int32_t b[63];
    int32_t c[63] = { 0 };
    int32_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (int32_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (int32_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = 64;
    }

    mmsimd_i32_add(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i32_add_004)
{
    int32_t a[65];
    int32_t b[65];
    int32_t c[65] = { 0 };
    int32_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (int32_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (int32_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 2 * i + 126;
    }

    mmsimd_i32_add(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_u32_add_001)
{
    uint32_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint32_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint32_t c[15] = { 0 };
    uint32_t d[15] = { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30 };
    mmsimd_u32_add(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u32_add_002)
{
    uint32_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint32_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint32_t c[32] = { 0 };
    uint32_t d[32] = { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32,
        34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62, 64 };
    mmsimd_u32_add(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u32_add_003)
{
    uint32_t a[63];
    uint32_t b[63];
    uint32_t c[63] = { 0 };
    uint32_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (uint32_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (uint32_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = 64;
    }

    mmsimd_u32_add(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u32_add_004)
{
    uint32_t a[65];
    uint32_t b[65];
    uint32_t c[65] = { 0 };
    uint32_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint32_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (uint32_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 2 * i + 126;
    }

    mmsimd_u32_add(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_i64_add_001)
{
    int64_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int64_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int64_t c[15] = { 0 };
    int64_t d[15] = { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30 };
    mmsimd_i64_add(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i64_add_002)
{
    int64_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int64_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int64_t c[32] = { 0 };
    int64_t d[32] = { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32,
        34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62, 64 };
    mmsimd_i64_add(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i64_add_003)
{
    int64_t a[63];
    int64_t b[63];
    int64_t c[63] = { 0 };
    int64_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (int64_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (int64_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = 64;
    }

    mmsimd_i64_add(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i64_add_004)
{
    int64_t a[65];
    int64_t b[65];
    int64_t c[65] = { 0 };
    int64_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (int64_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (int64_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 2 * i + 126;
    }

    mmsimd_i64_add(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_u64_add_001)
{
    uint64_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint64_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint64_t c[15] = { 0 };
    uint64_t d[15] = { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30 };
    mmsimd_u64_add(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u64_add_002)
{
    uint64_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint64_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint64_t c[32] = { 0 };
    uint64_t d[32] = { 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32,
        34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62, 64 };
    mmsimd_u64_add(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u64_add_003)
{
    uint64_t a[63];
    uint64_t b[63];
    uint64_t c[63] = { 0 };
    uint64_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (uint64_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (uint64_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = 64;
    }

    mmsimd_u64_add(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u64_add_004)
{
    uint64_t a[65];
    uint64_t b[65];
    uint64_t c[65] = { 0 };
    uint64_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint64_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (uint64_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 2 * i + 126;
    }

    mmsimd_u64_add(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_i8_sub_001)
{
    int8_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int8_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int8_t c[15] = { 0 };
    int8_t d[15] = { 0 };
    mmsimd_i8_sub(a, b, c, 15);
    mu_assert(memcmp(c, d, 15) == 0, "Error: memcmp(c, d, 16) == 0 failed");
}

MU_TEST(ctest_mmsimd_i8_sub_002)
{
    int8_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int8_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int8_t c[32] = { 0 };
    int8_t d[32] = { 0 };
    mmsimd_i8_sub(a, b, c, 32);
    mu_assert(memcmp(c, d, 32) == 0, "Error: memcmp(c, d, 32) == 0 failed");
}

MU_TEST(ctest_mmsimd_i8_sub_003)
{
    int8_t a[63];
    int8_t b[63];
    int8_t c[63] = { 0 };
    int8_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (int8_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (int8_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = -62 + 2 * i;
    }

    mmsimd_i8_sub(a, b, c, 63);
    mu_assert(memcmp(c, d, 63) == 0, "Error: memcmp(c, d, 63) == 0 failed");
}

MU_TEST(ctest_mmsimd_i8_sub_004)
{
    int8_t a[65];
    int8_t b[65];
    int8_t c[65] = { 0 };
    int8_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (int8_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (int8_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 0;
    }

    mmsimd_i8_sub(a, b, c, 65);

    mu_assert(memcmp(c, d, 65) == 0, "Error: memcmp(c, d, 65) == 0 failed");

}

MU_TEST(ctest_mmsimd_u8_sub_001)
{
    uint8_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint8_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint8_t c[15] = { 0 };
    uint8_t d[15] = { 0 };
    mmsimd_u8_sub(a, b, c, 15);
    mu_assert(memcmp(c, d, 15) == 0, "Error: memcmp(c, d, 16) == 0 failed");
}

MU_TEST(ctest_mmsimd_u8_sub_002)
{
    uint8_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint8_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint8_t c[32] = { 0 };
    uint8_t d[32] = { 0 };
    mmsimd_u8_sub(a, b, c, 32);
    mu_assert(memcmp(c, d, 32) == 0, "Error: memcmp(c, d, 32) == 0 failed");
}

MU_TEST(ctest_mmsimd_u8_sub_003)
{
    uint8_t a[63];
    uint8_t b[63];
    uint8_t c[63] = { 0 };
    uint8_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (uint8_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (uint8_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (uint8_t)(i + 1) - (uint8_t)(63 - i);
    }

    mmsimd_u8_sub(a, b, c, 63);
    mu_assert(memcmp(c, d, 63) == 0, "Error: memcmp(c, d, 63) == 0 failed");
}

MU_TEST(ctest_mmsimd_u8_sub_004)
{
    uint8_t a[65];
    uint8_t b[65];
    uint8_t c[65] = { 0 };
    uint8_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint8_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (uint8_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 0;
    }

    mmsimd_u8_sub(a, b, c, 65);

    mu_assert(memcmp(c, d, 65) == 0, "Error: memcmp(c, d, 65) == 0 failed");

}

MU_TEST(ctest_mmsimd_i16_sub_001)
{
    int16_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int16_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int16_t c[15] = { 0 };
    int16_t d[15] = { 0 };
    mmsimd_i16_sub(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i16_sub_002)
{
    int16_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int16_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int16_t c[32] = { 0 };
    int16_t d[32] = { 0 };
    mmsimd_i16_sub(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i16_sub_003)
{
    int16_t a[63];
    int16_t b[63];
    int16_t c[63] = { 0 };
    int16_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (int16_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (int16_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (int16_t)(i + 1) - (int16_t)(63 - i);
    }

    mmsimd_i16_sub(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i16_sub_004)
{
    int16_t a[65];
    int16_t b[65];
    int16_t c[65] = { 0 };
    int16_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (int16_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (int16_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 0;
    }

    mmsimd_i16_sub(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_u16_sub_001)
{
    uint16_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint16_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint16_t c[15] = { 0 };
    uint16_t d[15] = { 0 };
    mmsimd_u16_sub(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u16_sub_002)
{
    uint16_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint16_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint16_t c[32] = { 0 };
    uint16_t d[32] = { 0 };
    mmsimd_u16_sub(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u16_sub_003)
{
    uint16_t a[63];
    uint16_t b[63];
    uint16_t c[63] = { 0 };
    uint16_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (uint16_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (uint16_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (uint16_t)(i + 1) - (uint16_t)(63 - i);
    }

    mmsimd_u16_sub(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u16_sub_004)
{
    uint16_t a[65];
    uint16_t b[65];
    uint16_t c[65] = { 0 };
    uint16_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint16_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (uint16_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 0;
    }

    mmsimd_u16_sub(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_i32_sub_001)
{
    int32_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int32_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int32_t c[15] = { 0 };
    int32_t d[15] = { 0 };
    mmsimd_i32_sub(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i32_sub_002)
{
    int32_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int32_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int32_t c[32] = { 0 };
    int32_t d[32] = { 0 };
    mmsimd_i32_sub(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i32_sub_003)
{
    int32_t a[63];
    int32_t b[63];
    int32_t c[63] = { 0 };
    int32_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (int32_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (int32_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (int32_t)(i + 1) - (int32_t)(63 - i);
    }

    mmsimd_i32_sub(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i32_sub_004)
{
    int32_t a[65];
    int32_t b[65];
    int32_t c[65] = { 0 };
    int32_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (int32_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (int32_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 0;
    }

    mmsimd_i32_sub(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_u32_sub_001)
{
    uint32_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint32_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint32_t c[15] = { 0 };
    uint32_t d[15] = { 0 };
    mmsimd_u32_sub(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u32_sub_002)
{
    uint32_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint32_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint32_t c[32] = { 0 };
    uint32_t d[32] = { 0 };
    mmsimd_u32_sub(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u32_sub_003)
{
    uint32_t a[63];
    uint32_t b[63];
    uint32_t c[63] = { 0 };
    uint32_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (uint32_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (uint32_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (uint32_t)(i + 1) - (uint32_t)(63 - i);
    }

    mmsimd_u32_sub(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u32_sub_004)
{
    uint32_t a[65];
    uint32_t b[65];
    uint32_t c[65] = { 0 };
    uint32_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint32_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (uint32_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 0;
    }

    mmsimd_u32_sub(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_i64_sub_001)
{
    int64_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int64_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int64_t c[15] = { 0 };
    int64_t d[15] = { 0 };
    mmsimd_i64_sub(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i64_sub_002)
{
    int64_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int64_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int64_t c[32] = { 0 };
    int64_t d[32] = { 0 };
    mmsimd_i64_sub(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i64_sub_003)
{
    int64_t a[63];
    int64_t b[63];
    int64_t c[63] = { 0 };
    int64_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (int64_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (int64_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (int64_t)(i + 1) - (int64_t)(63 - i);
    }

    mmsimd_i64_sub(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i64_sub_004)
{
    int64_t a[65];
    int64_t b[65];
    int64_t c[65] = { 0 };
    int64_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (int64_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (int64_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 0;
    }

    mmsimd_i64_sub(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_u64_sub_001)
{
    uint64_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint64_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint64_t c[15] = { 0 };
    uint64_t d[15] = { 0 };
    mmsimd_u64_sub(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u64_sub_002)
{
    uint64_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint64_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint64_t c[32] = { 0 };
    uint64_t d[32] = { 0 };
    mmsimd_u64_sub(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u64_sub_003)
{
    uint64_t a[63];
    uint64_t b[63];
    uint64_t c[63] = { 0 };
    uint64_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (uint64_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (uint64_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (uint64_t)(i + 1) - (uint64_t)(63 - i);
    }

    mmsimd_u64_sub(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u64_sub_004)
{
    uint64_t a[65];
    uint64_t b[65];
    uint64_t c[65] = { 0 };
    uint64_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint64_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (uint64_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 0;
    }

    mmsimd_u64_sub(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_i8_mul_001)
{
    int8_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int8_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int8_t c[15] = { 0 };
    int8_t d[15] = { 1, 4, 9, 16, 25, 36, 49, 64, 81, 100, 121, 144, 169, 196, 225 };
    mmsimd_i8_mul(a, b, c, 15);
    mu_assert(memcmp(c, d, 15) == 0, "Error: memcmp(c, d, 16) == 0 failed");
}

MU_TEST(ctest_mmsimd_i8_mul_002)
{
    int8_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int8_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int8_t c[32] = { 0 };
    int8_t d[32] = { 1, 4, 9, 16, 25, 36, 49, 64, 81, 100, 121, 144, 169, 196, 225, 256,
        289, 324, 361, 400, 441, 484, 529, 576, 625, 676, 729, 784, 841, 900, 961, 1024 };
    mmsimd_i8_mul(a, b, c, 32);
    mu_assert(memcmp(c, d, 32) == 0, "Error: memcmp(c, d, 32) == 0 failed");
}

MU_TEST(ctest_mmsimd_i8_mul_003)
{
    int8_t a[63];
    int8_t b[63];
    int8_t c[63] = { 0 };
    int8_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (int8_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (int8_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (int8_t)((i + 1) * (63 - i));
    }

    mmsimd_i8_mul(a, b, c, 63);
    mu_assert(memcmp(c, d, 63) == 0, "Error: memcmp(c, d, 63) == 0 failed");
}

MU_TEST(ctest_mmsimd_i8_mul_004)
{
    int8_t a[65];
    int8_t b[65];
    int8_t c[65] = { 0 };
    int8_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (int8_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (int8_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = (int8_t)((i + 63) * (i + 63));
    }

    mmsimd_i8_mul(a, b, c, 65);

    mu_assert(memcmp(c, d, 65) == 0, "Error: memcmp(c, d, 65) == 0 failed");

}

MU_TEST(ctest_mmsimd_u8_mul_001)
{
    uint8_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint8_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint8_t c[15] = { 0 };
    uint8_t d[15] = { 1, 4, 9, 16, 25, 36, 49, 64, 81, 100, 121, 144, 169, 196, 225 };
    mmsimd_u8_mul(a, b, c, 15);
    mu_assert(memcmp(c, d, 15) == 0, "Error: memcmp(c, d, 16) == 0 failed");
}

MU_TEST(ctest_mmsimd_u8_mul_002)
{
    uint8_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint8_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint8_t c[32] = { 0 };
    uint8_t d[32];

    for (int i = 0; i < 32; ++i) {
        d[i] = (uint8_t)((i + 1) * (i + 1));
    }

    mmsimd_u8_mul(a, b, c, 32);
    mu_assert(memcmp(c, d, 32) == 0, "Error: memcmp(c, d, 32) == 0 failed");
}

MU_TEST(ctest_mmsimd_u8_mul_003)
{
    uint8_t a[63];
    uint8_t b[63];
    uint8_t c[63] = { 0 };
    uint8_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (uint8_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (uint8_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (uint8_t)((i + 1) * (63 - i));
    }

    mmsimd_u8_mul(a, b, c, 63);
    mu_assert(memcmp(c, d, 63) == 0, "Error: memcmp(c, d, 63) == 0 failed");
}

MU_TEST(ctest_mmsimd_u8_mul_004)
{
    uint8_t a[65];
    uint8_t b[65];
    uint8_t c[65] = { 0 };
    uint8_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint8_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (uint8_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = (uint8_t)((i + 63) * (i + 63));
    }

    mmsimd_u8_mul(a, b, c, 65);

    mu_assert(memcmp(c, d, 65) == 0, "Error: memcmp(c, d, 65) == 0 failed");

}

MU_TEST(ctest_mmsimd_i16_mul_001)
{
    int16_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int16_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int16_t c[15] = { 0 };
    int16_t d[15] = { 1, 4, 9, 16, 25, 36, 49, 64, 81, 100, 121, 144, 169, 196, 225 };
    mmsimd_i16_mul(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i16_mul_002)
{
    int16_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int16_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int16_t c[32] = { 0 };
    int16_t d[32] = { 1, 4, 9, 16, 25, 36, 49, 64, 81, 100, 121, 144, 169, 196, 225, 256,
        289, 324, 361, 400, 441, 484, 529, 576, 625, 676, 729, 784, 841, 900, 961, 1024 };
    mmsimd_i16_mul(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i16_mul_003)
{
    int16_t a[63];
    int16_t b[63];
    int16_t c[63] = { 0 };
    int16_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (int16_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (int16_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (int16_t)((i + 1) * (63 - i));
    }

    mmsimd_i16_mul(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i16_mul_004)
{
    int16_t a[65];
    int16_t b[65];
    int16_t c[65] = { 0 };
    int16_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (int16_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (int16_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = (int16_t)((i + 63) * (i + 63));
    }

    mmsimd_i16_mul(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_u16_mul_001)
{
    uint16_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint16_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint16_t c[15] = { 0 };
    uint16_t d[15] = { 1, 4, 9, 16, 25, 36, 49, 64, 81, 100, 121, 144, 169, 196, 225 };
    mmsimd_u16_mul(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u16_mul_002)
{
    uint16_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint16_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint16_t c[32] = { 0 };
    uint16_t d[32] = { 1, 4, 9, 16, 25, 36, 49, 64, 81, 100, 121, 144, 169, 196, 225, 256,
        289, 324, 361, 400, 441, 484, 529, 576, 625, 676, 729, 784, 841, 900, 961, 1024 };
    mmsimd_u16_mul(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u16_mul_003)
{
    uint16_t a[63];
    uint16_t b[63];
    uint16_t c[63] = { 0 };
    uint16_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (uint16_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (uint16_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (uint16_t)((i + 1) * (63 - i));
    }

    mmsimd_u16_mul(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u16_mul_004)
{
    uint16_t a[65];
    uint16_t b[65];
    uint16_t c[65] = { 0 };
    uint16_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint16_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (uint16_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = (uint16_t)((i + 63) * (i + 63));
    }

    mmsimd_u16_mul(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_i32_mul_001)
{
    int32_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int32_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int32_t c[15] = { 0 };
    int32_t d[15];

    for (int i = 0; i < 15; ++i) {
        d[i] = (int32_t)((i + 1) * (i + 1));
    }

    mmsimd_i32_mul(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i32_mul_002)
{
    int32_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int32_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int32_t c[32] = { 0 };
    int32_t d[32] = { 1, 4, 9, 16, 25, 36, 49, 64, 81, 100, 121, 144, 169, 196, 225, 256,
        289, 324, 361, 400, 441, 484, 529, 576, 625, 676, 729, 784, 841, 900, 961, 1024 };
    mmsimd_i32_mul(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i32_mul_003)
{
    int32_t a[63];
    int32_t b[63];
    int32_t c[63] = { 0 };
    int32_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (int32_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (int32_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (int32_t)((i + 1) * (63 - i));
    }

    mmsimd_i32_mul(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i32_mul_004)
{
    int32_t a[65];
    int32_t b[65];
    int32_t c[65] = { 0 };
    int32_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (int32_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (int32_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = (int32_t)((i + 63) * (i + 63));
    }

    mmsimd_i32_mul(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_u32_mul_001)
{
    uint32_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint32_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint32_t c[15] = { 0 };
    uint32_t d[15] = { 1, 4, 9, 16, 25, 36, 49, 64, 81, 100, 121, 144, 169, 196, 225 };
    mmsimd_u32_mul(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u32_mul_002)
{
    uint32_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint32_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint32_t c[32] = { 0 };
    uint32_t d[32] = { 1, 4, 9, 16, 25, 36, 49, 64, 81, 100, 121, 144, 169, 196, 225, 256,
        289, 324, 361, 400, 441, 484, 529, 576, 625, 676, 729, 784, 841, 900, 961, 1024 };
    mmsimd_u32_mul(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u32_mul_003)
{
    uint32_t a[63];
    uint32_t b[63];
    uint32_t c[63] = { 0 };
    uint32_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (uint32_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (uint32_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (uint32_t)((i + 1) * (63 - i));
    }

    mmsimd_u32_mul(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u32_mul_004)
{
    uint32_t a[65];
    uint32_t b[65];
    uint32_t c[65] = { 0 };
    uint32_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint32_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (uint32_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = (uint32_t)((i + 63) * (i + 63));
    }

    mmsimd_u32_mul(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_i64_mul_001)
{
    int64_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int64_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int64_t c[15] = { 0 };
    int64_t d[15] = { 1, 4, 9, 16, 25, 36, 49, 64, 81, 100, 121, 144, 169, 196, 225 };
    mmsimd_i64_mul(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i64_mul_002)
{
    int64_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int64_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int64_t c[32] = { 0 };
    int64_t d[32] = { 1, 4, 9, 16, 25, 36, 49, 64, 81, 100, 121, 144, 169, 196, 225, 256,
        289, 324, 361, 400, 441, 484, 529, 576, 625, 676, 729, 784, 841, 900, 961, 1024 };
    mmsimd_i64_mul(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i64_mul_003)
{
    int64_t a[63];
    int64_t b[63];
    int64_t c[63] = { 0 };
    int64_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (int64_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (int64_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (int64_t)((i + 1) * (63 - i));
    }

    mmsimd_i64_mul(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i64_mul_004)
{
    int64_t a[65];
    int64_t b[65];
    int64_t c[65] = { 0 };
    int64_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (int64_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (int64_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = (int64_t)((i + 63) * (i + 63));
    }

    mmsimd_i64_mul(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_u64_mul_001)
{
    uint64_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint64_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint64_t c[15] = { 0 };
    uint64_t d[15] = { 1, 4, 9, 16, 25, 36, 49, 64, 81, 100, 121, 144, 169, 196, 225 };
    mmsimd_u64_mul(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u64_mul_002)
{
    uint64_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint64_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint64_t c[32] = { 0 };
    uint64_t d[32] = { 1, 4, 9, 16, 25, 36, 49, 64, 81, 100, 121, 144, 169, 196, 225, 256,
        289, 324, 361, 400, 441, 484, 529, 576, 625, 676, 729, 784, 841, 900, 961, 1024 };
    mmsimd_u64_mul(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u64_mul_003)
{
    uint64_t a[63];
    uint64_t b[63];
    uint64_t c[63] = { 0 };
    uint64_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (uint64_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (uint64_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (uint64_t)((i + 1) * (63 - i));
    }

    mmsimd_u64_mul(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u64_mul_004)
{
    uint64_t a[65];
    uint64_t b[65];
    uint64_t c[65] = { 0 };
    uint64_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint64_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (uint64_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = (uint64_t)((i + 63) * (i + 63));
    }

    mmsimd_u64_mul(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_i8_div_001)
{
    int8_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int8_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int8_t c[15] = { 0 };
    int8_t d[15] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };

    mmsimd_i8_div(a, b, c, 15);
    mu_assert(memcmp(c, d, 15) == 0, "Error: memcmp(c, d, 16) == 0 failed");

}

MU_TEST(ctest_mmsimd_i8_div_002)
{
    int8_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int8_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int8_t c[32] = { 0 };
    int8_t d[32];
    
    for (int i = 0; i < 32; ++i) {
        d[i] = 1;
    }

    mmsimd_i8_div(a, b, c, 32);
    mu_assert(memcmp(c, d, 32) == 0, "Error: memcmp(c, d, 32) == 0 failed");

}

MU_TEST(ctest_mmsimd_i8_div_003)
{
    int8_t a[63];
    int8_t b[63];
    int8_t c[63] = { 0 };
    int8_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (int8_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (int8_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (int8_t)(i + 1) / (int8_t)(63 - i);
    }

    mmsimd_i8_div(a, b, c, 63);
    mu_assert(memcmp(c, d, 63) == 0, "Error: memcmp(c, d, 63) == 0 failed");
}

MU_TEST(ctest_mmsimd_i8_div_004)
{
    int8_t a[65];
    int8_t b[65];
    int8_t c[65] = { 0 };
    int8_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (int8_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (int8_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 1;
    }

    mmsimd_i8_div(a, b, c, 65);

    mu_assert(memcmp(c, d, 65) == 0, "Error: memcmp(c, d, 65) == 0 failed");

}

MU_TEST(ctest_mmsimd_u8_div_001)
{
    uint8_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint8_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint8_t c[15] = { 0 };
    uint8_t d[15];

    for (int i = 0; i < 15; ++i) {
        d[i] = 1;
    }

    mmsimd_u8_div(a, b, c, 15);
    mu_assert(memcmp(c, d, 15) == 0, "Error: memcmp(c, d, 16) == 0 failed");

}

MU_TEST(ctest_mmsimd_u8_div_002)
{
    uint8_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint8_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint8_t c[32] = { 0 };
    uint8_t d[32];
    
    for (int i = 0; i < 32; ++i) {
        d[i] = 1;
    }

    mmsimd_u8_div(a, b, c, 32);
    mu_assert(memcmp(c, d, 32) == 0, "Error: memcmp(c, d, 32) == 0 failed");

}

MU_TEST(ctest_mmsimd_u8_div_003)
{
    uint8_t a[63];
    uint8_t b[63];
    uint8_t c[63] = { 0 };
    uint8_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (uint8_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (uint8_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (uint8_t)(i + 1) / (uint8_t)(63 - i);
    }

    mmsimd_u8_div(a, b, c, 63);
    mu_assert(memcmp(c, d, 63) == 0, "Error: memcmp(c, d, 63) == 0 failed");
}

MU_TEST(ctest_mmsimd_u8_div_004)
{
    uint8_t a[65];
    uint8_t b[65];
    uint8_t c[65] = { 0 };
    uint8_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint8_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (uint8_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 1;
    }

    mmsimd_u8_div(a, b, c, 65);

    mu_assert(memcmp(c, d, 65) == 0, "Error: memcmp(c, d, 65) == 0 failed");

}

MU_TEST(ctest_mmsimd_i16_div_001)
{
    int16_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int16_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int16_t c[15] = { 0 };
    int16_t d[15];

    for (int i = 0; i < 15; ++i) {
        d[i] = 1;
    }

    mmsimd_i16_div(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_i16_div_002)
{
    int16_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int16_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int16_t c[32] = { 0 };
    int16_t d[32];
    
    for (int i = 0; i < 32; ++i) {
        d[i] = 1;
    }

    mmsimd_i16_div(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_i16_div_003)
{
    int16_t a[63];
    int16_t b[63];
    int16_t c[63] = { 0 };
    int16_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (int16_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (int16_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (int16_t)(i + 1) / (int16_t)(63 - i);
    }

    mmsimd_i16_div(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i16_div_004)
{
    int16_t a[65];
    int16_t b[65];
    int16_t c[65] = { 0 };
    int16_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (int16_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (int16_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 1;
    }

    mmsimd_i16_div(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_u16_div_001)
{
    uint16_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint16_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint16_t c[15] = { 0 };
    uint16_t d[15];

    for (int i = 0; i < 15; ++i) {
        d[i] = 1;
    }

    mmsimd_u16_div(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_u16_div_002)
{
    uint16_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint16_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint16_t c[32] = { 0 };
    uint16_t d[32];
    
    for (int i = 0; i < 32; ++i) {
        d[i] = 1;
    }

    mmsimd_u16_div(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_u16_div_003)
{
    uint16_t a[63];
    uint16_t b[63];
    uint16_t c[63] = { 0 };
    uint16_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (uint16_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (uint16_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (uint16_t)(i + 1) / (uint16_t)(63 - i);
    }

    mmsimd_u16_div(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u16_div_004)
{
    uint16_t a[65];
    uint16_t b[65];
    uint16_t c[65] = { 0 };
    uint16_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint16_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (uint16_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 1;
    }

    mmsimd_u16_div(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_i32_div_001)
{
    int32_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int32_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int32_t c[15] = { 0 };
    int32_t d[15];

    for (int i = 0; i < 15; ++i) {
        d[i] = 1;
    }

    mmsimd_i32_div(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_i32_div_002)
{
    int32_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int32_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int32_t c[32] = { 0 };
    int32_t d[32];
    
    for (int i = 0; i < 32; ++i) {
        d[i] = 1;
    }

    mmsimd_i32_div(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_i32_div_003)
{
    int32_t a[63];
    int32_t b[63];
    int32_t c[63] = { 0 };
    int32_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (int32_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (int32_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (int32_t)(i + 1) / (int32_t)(63 - i);
    }

    mmsimd_i32_div(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i32_div_004)
{
    int32_t a[65];
    int32_t b[65];
    int32_t c[65] = { 0 };
    int32_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (int32_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (int32_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 1;
    }

    mmsimd_i32_div(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_u32_div_001)
{
    uint32_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint32_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint32_t c[15] = { 0 };
    uint32_t d[15];

    for (int i = 0; i < 15; ++i) {
        d[i] = 1;
    }

    mmsimd_u32_div(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_u32_div_002)
{
    uint32_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint32_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint32_t c[32] = { 0 };
    uint32_t d[32];
    
    for (int i = 0; i < 32; ++i) {
        d[i] = 1;
    }

    mmsimd_u32_div(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_u32_div_003)
{
    uint32_t a[63];
    uint32_t b[63];
    uint32_t c[63] = { 0 };
    uint32_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (uint32_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (uint32_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (uint32_t)(i + 1) / (uint32_t)(63 - i);
    }

    mmsimd_u32_div(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u32_div_004)
{
    uint32_t a[65];
    uint32_t b[65];
    uint32_t c[65] = { 0 };
    uint32_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint32_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (uint32_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 1;
    }

    mmsimd_u32_div(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_i64_div_001)
{
    int64_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int64_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    int64_t c[15] = { 0 };
    int64_t d[15];

    for (int i = 0; i < 15; ++i) {
        d[i] = 1;
    }

    mmsimd_i64_div(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i64_div_002)
{
    int64_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int64_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    int64_t c[32] = { 0 };
    int64_t d[32];
    
    for (int i = 0; i < 32; ++i) {
        d[i] = 1;
    }

    mmsimd_i64_div(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i64_div_003)
{
    int64_t a[63];
    int64_t b[63];
    int64_t c[63] = { 0 };
    int64_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (int64_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (int64_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (int64_t)(i + 1) / (int64_t)(63 - i);
    }

    mmsimd_i64_div(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_i64_div_004)
{
    int64_t a[65];
    int64_t b[65];
    int64_t c[65] = { 0 };
    int64_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (int64_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (int64_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 1;
    }

    mmsimd_i64_div(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

MU_TEST(ctest_mmsimd_u64_div_001)
{
    uint64_t a[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint64_t b[15] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
    uint64_t c[15] = { 0 };
    uint64_t d[15];

    for (int i = 0; i < 15; ++i) {
        d[i] = 1;
    }

    mmsimd_u64_div(a, b, c, 15);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u64_div_002)
{
    uint64_t a[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint64_t b[32] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 };
    uint64_t c[32] = { 0 };
    uint64_t d[32];
    
    for (int i = 0; i < 32; ++i) {
        d[i] = 1;
    }

    mmsimd_u64_div(a, b, c, 32);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u64_div_003)
{
    uint64_t a[63];
    uint64_t b[63];
    uint64_t c[63] = { 0 };
    uint64_t d[63];

    for (int i = 0; i < 63; ++i) {
        a[i] = (uint64_t)i + 1;
    }

    for (int i = 0; i < 63; ++i) {
        b[i] = (uint64_t)(63 - i);
    }

    for (int i = 0; i < 63; ++i) {
        d[i] = (uint64_t)(i + 1) / (uint64_t)(63 - i);
    }

    mmsimd_u64_div(a, b, c, 63);
    mu_check(memcmp(c, d, sizeof(c)) == 0);
}

MU_TEST(ctest_mmsimd_u64_div_004)
{
    uint64_t a[65];
    uint64_t b[65];
    uint64_t c[65] = { 0 };
    uint64_t d[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint64_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        b[i] = (uint64_t)i + 63;
    }

    for (int i = 0; i < 65; ++i) {
        d[i] = 1;
    }

    mmsimd_u64_div(a, b, c, 65);

    mu_check(memcmp(c, d, sizeof(c)) == 0);

}

/* The same right operand, supplied as an array or as a scalar. The last
   element falls outside the full vectors, and halves are exact in binary. */
#define CHECK_OPERATION(name, op, symbol) do { \
    mmsimd_##name##_##op(left, right, vector, 33); \
    mmsimd_##name##_##op##_scalar(left, 2, scalar, 33); \
    for (int i = 0; i < 33; ++i) { \
        mu_assert(vector[i] == (left[i] symbol 2), #name " " #op); \
        mu_assert(scalar[i] == (left[i] symbol 2), #name " " #op " scalar"); \
    } \
} while (0)

#define CHECK_ARITHMETIC(name, type) do { \
    type left[33], right[33], vector[33] = { 0 }, scalar[33] = { 0 }; \
    for (int i = 0; i < 33; ++i) { \
        left[i] = (type)(i + 3); \
        right[i] = 2; \
    } \
    CHECK_OPERATION(name, add, +); \
    CHECK_OPERATION(name, sub, -); \
    CHECK_OPERATION(name, mul, *); \
    CHECK_OPERATION(name, div, /); \
} while (0)

MU_TEST(test_simd_scalar_and_vector_arithmetic)
{
    CHECK_ARITHMETIC(i8, int8_t);
    CHECK_ARITHMETIC(u8, uint8_t);
    CHECK_ARITHMETIC(i16, int16_t);
    CHECK_ARITHMETIC(u16, uint16_t);
    CHECK_ARITHMETIC(i32, int32_t);
    CHECK_ARITHMETIC(u32, uint32_t);
    CHECK_ARITHMETIC(i64, int64_t);
    CHECK_ARITHMETIC(u64, uint64_t);
    CHECK_ARITHMETIC(f32, float);
    CHECK_ARITHMETIC(f64, double);
}

#undef CHECK_ARITHMETIC
#undef CHECK_OPERATION

MU_TEST(ctest_mmsimd_i8_to_i16_001)
{
    int8_t  a[65];
    int16_t b[65];

    for (int i = 0; i < 65; ++i) {
        a[i] = (int8_t)i + 63;
    }

    mmsimd_i8_to_i16(a, b, 65);
    for (int i = 0; i < 65; ++i) {
        mu_assert(b[i] == a[i], "Error: b[i] == a[i] failed");
    }
}

/* Compare each dispatch entry with a scalar cast. Use values representable
   even by the narrowest signed destination, and guard both output ends. */
#define CHECK_CONVERSION(src, dst, type) do { \
    enum { count = sizeof(src) / sizeof(src[0]) }; \
    type out[count + 2] = { 0 }; \
    out[0] = out[count + 1] = 42; \
    mmsimd_##src##_to_##dst(src, out + 1, count); \
    mu_assert(out[0] == 42 && out[count + 1] == 42, #src " to " #dst " bounds"); \
    for (int i = 0; i < count; ++i) \
        mu_assert(out[i + 1] == (type)src[i], #src " to " #dst " result"); \
} while (0)

#define CHECK_INTEGER_OUTPUTS(src, bits) \
    CHECK_CONVERSION(src, i##bits, int##bits##_t); \
    CHECK_CONVERSION(src, u##bits, uint##bits##_t)

#define CHECK_INTEGER_SOURCE(src, a, b, c) \
    CHECK_INTEGER_OUTPUTS(src, a); \
    CHECK_INTEGER_OUTPUTS(src, b); \
    CHECK_INTEGER_OUTPUTS(src, c); \
    CHECK_CONVERSION(src, f32, float); \
    CHECK_CONVERSION(src, f64, double)

MU_TEST(test_simd_integer_conversions)
{
    const int8_t   i8[]  = { -128, -1, 0, 127 };
    const uint8_t  u8[]  = { 0, 127, 128, 255 };
    const int16_t  i16[] = { -128, -1, 0, 127 };
    const uint16_t u16[] = { 0, 1, 42, 127 };
    const int32_t  i32[] = { -128, -1, 0, 127 };
    const uint32_t u32[] = { 0, 1, 42, 127 };
    const int64_t  i64[] = { -128, -1, 0, 127 };
    const uint64_t u64[] = { 0, 1, 42, 127 };
    CHECK_INTEGER_SOURCE(i8, 16, 32, 64);
    CHECK_INTEGER_SOURCE(u8, 16, 32, 64);
    CHECK_INTEGER_SOURCE(i16, 8, 32, 64);
    CHECK_INTEGER_SOURCE(u16, 8, 32, 64);
    CHECK_INTEGER_SOURCE(i32, 8, 16, 64);
    CHECK_INTEGER_SOURCE(u32, 8, 16, 64);
    CHECK_INTEGER_SOURCE(i64, 8, 16, 32);
    CHECK_INTEGER_SOURCE(u64, 8, 16, 32);
}

MU_TEST(test_simd_floating_conversions)
{
    const float  f32[] = { 0.0f, 1.75f, 63.5f, 127.25f };
    const double f64[] = { 0.0, 1.75, 63.5, 127.25 };
    CHECK_INTEGER_OUTPUTS(f32, 8);
    CHECK_INTEGER_OUTPUTS(f32, 16);
    CHECK_INTEGER_OUTPUTS(f32, 32);
    CHECK_INTEGER_OUTPUTS(f32, 64);
    CHECK_CONVERSION(f32, f64, double);
    CHECK_INTEGER_OUTPUTS(f64, 8);
    CHECK_INTEGER_OUTPUTS(f64, 16);
    CHECK_INTEGER_OUTPUTS(f64, 32);
    CHECK_INTEGER_OUTPUTS(f64, 64);
    CHECK_CONVERSION(f64, f32, float);
}

#undef CHECK_INTEGER_SOURCE
#undef CHECK_INTEGER_OUTPUTS
#undef CHECK_CONVERSION

MU_TEST(test_simd_sign_extension_tails)
{
    int8_t in[66];
    int16_t out[67], expected[67];
    for (int i = 0; i < 66; ++i)
        in[i] = (int8_t)((i * 37) % 256 - 128);
    for (int n = 0; n <= 65; ++n) {
        memset(out, 0x55, sizeof(out));
        memset(expected, 0x55, sizeof(expected));
        for (int i = 1; i <= n; ++i)
            expected[i] = in[i];
        mmsimd_i8_to_i16(in + 1, out + 1, n);
        mu_check(memcmp(out, expected, sizeof(out)) == 0);
    }
}

MU_TEST(ctest_mmsimd_i16_fill_001)
{
    int16_t a[65];
    int16_t b = 1;
    int16_t c[65];

    for (int i = 0; i < 65; ++i) {
        c[i] = 1;
    }
    
    mmsimd_i16_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(int16_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(int16_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_i16_fill_002)
{
    int16_t a[65];
    int16_t b = -1;
    int16_t c[65];
    
    for (int i = 0; i < 65; ++i) {
        c[i] = -1;
    }

    mmsimd_i16_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(int16_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(int16_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_i16_fill_003)
{
    int16_t a[65];
    int16_t b = 0;
    int16_t c[65] = { 0 };

    mmsimd_i16_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(int16_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(int16_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_u16_fill_001)
{
    uint16_t a[65];
    uint16_t b = UINT16_MAX;
    uint16_t c[65];
    memset(c, 0xFF, 65 * sizeof(uint16_t));

    mmsimd_u16_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(uint16_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(uint16_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_u16_fill_002)
{
    uint16_t a[65];
    uint16_t b = 0;
    uint16_t c[65] = { 0 };

    mmsimd_u16_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(uint16_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(uint16_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_u16_fill_003)
{
    uint16_t a[65];
    uint16_t b = 1;
    uint16_t c[65];
    
    for (int i = 0; i < 65; ++i) {
        c[i] = 1;
    }

    mmsimd_u16_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(uint16_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(uint16_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_i32_fill_001)
{
    int32_t a[65];
    int32_t b = 0;
    int32_t c[65] = { 0 };

    mmsimd_i32_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(int32_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(int32_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_i32_fill_002)
{
    int32_t a[65];
    int32_t b = 1;
    int32_t c[65];
    
    for (int i = 0; i < 65; ++i) {
        c[i] = 1;
    }

    mmsimd_i32_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(int32_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(int32_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_i32_fill_003)
{
    int32_t a[65];
    int32_t b = INT32_MIN;
    int32_t c[65];
    
    for (int i = 0; i < 65; ++i) {
        c[i] = INT32_MIN;
    }

    mmsimd_i32_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(int32_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(int32_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_i32_fill_004)
{
    int32_t a[65];
    int32_t b = INT32_MAX;
    int32_t c[65];
    
    for (int i = 0; i < 65; ++i) {
        c[i] = INT32_MAX;
    }

    mmsimd_i32_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(int32_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(int32_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_u32_fill_001)
{
    uint32_t a[65];
    uint32_t b = 0;
    uint32_t c[65] = { 0 };

    mmsimd_u32_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(uint32_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(uint32_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_u32_fill_002)
{
    uint32_t a[65];
    uint32_t b = 1;
    uint32_t c[65];
    
    for (int i = 0; i < 65; ++i) {
        c[i] = 1;
    }

    mmsimd_u32_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(uint32_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(uint32_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_u32_fill_003)
{
    uint32_t a[65];
    uint32_t b = UINT32_MAX;
    uint32_t c[65];
    
    for (int i = 0; i < 65; ++i) {
        c[i] = UINT32_MAX;
    }

    mmsimd_u32_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(uint32_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(uint32_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_i64_fill_001)
{
    int64_t a[65];
    int64_t b = 0;
    int64_t c[65] = { 0 };

    mmsimd_i64_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(int64_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(int64_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_i64_fill_002)
{
    int64_t a[65];
    int64_t b = 1;
    int64_t c[65];
    
    for (int i = 0; i < 65; ++i) {
        c[i] = 1;
    }

    mmsimd_i64_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(int64_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(int64_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_i64_fill_003)
{
    int64_t a[65];
    int64_t b = INT64_MIN;
    int64_t c[65];
    
    for (int i = 0; i < 65; ++i) {
        c[i] = INT64_MIN;
    }

    mmsimd_i64_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(int64_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(int64_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_i64_fill_004)
{
    int64_t a[65];
    int64_t b = INT64_MAX;
    int64_t c[65];
    
    for (int i = 0; i < 65; ++i) {
        c[i] = INT64_MAX;
    }

    mmsimd_i64_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(int64_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(int64_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_u64_fill_001)
{
    uint64_t a[65];
    uint64_t b = 0;
    uint64_t c[65] = { 0 };

    mmsimd_u64_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(uint64_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(uint64_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_u64_fill_002)
{
    uint64_t a[65];
    uint64_t b = 1;
    uint64_t c[65];
    
    for (int i = 0; i < 65; ++i) {
        c[i] = 1;
    }

    mmsimd_u64_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(uint64_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(uint64_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_u64_fill_003)
{
    uint64_t a[65];
    uint64_t b = UINT64_MAX;
    uint64_t c[65];
    
    for (int i = 0; i < 65; ++i) {
        c[i] = UINT64_MAX;
    }

    mmsimd_u64_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(uint64_t)) == 0, "Error: memcmp(a, c, 65 * sizeof(uint64_t)) == 0 failed");
}

MU_TEST(ctest_mmsimd_f32_fill_001)
{
    float a[65];
    float b = 0.0f;
    float c[65] = { 0.0f };

    mmsimd_f32_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(float)) == 0, "Error: memcmp(a, c, 65 * sizeof(float)) == 0 failed");
}

#include <float.h>

MU_TEST(ctest_mmsimd_f32_fill_002)
{
    float a[65];
    float b = 1.1f;
    float c[65];
    
    for (int i = 0; i < 65; ++i) {
        c[i] = 1.1f;
    }

    mmsimd_f32_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(float)) == 0, "Error: memcmp(a, c, 65 * sizeof(float)) == 0 failed");
}

MU_TEST(ctest_mmsimd_f32_fill_003)
{
    float a[65];
    float b = -1.1f;
    float c[65];
    
    for (int i = 0; i < 65; ++i) {
        c[i] = -1.1f;
    }

    mmsimd_f32_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(float)) == 0, "Error: memcmp(a, c, 65 * sizeof(float)) == 0 failed");
}

MU_TEST(ctest_mmsimd_f32_fill_004)
{
    float a[65];
    float b = FLT_MAX;
    float c[65];

    for (int i = 0; i < 65; ++i) {
        c[i] = FLT_MAX;
    }

    mmsimd_f32_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(float)) == 0, "Error: memcmp(a, c, 65 * sizeof(float)) == 0 failed");
}

MU_TEST(ctest_mmsimd_f64_fill_001)
{
    double a[65];
    double b = 0.0;
    double c[65] = { 0.0 };

    mmsimd_f64_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(double)) == 0, "Error: memcmp(a, c, 65 * sizeof(double)) == 0 failed");
}

MU_TEST(ctest_mmsimd_f64_fill_002)
{
    double a[65];
    double b = 1.1;
    double c[65];
    
    for (int i = 0; i < 65; ++i) {
        c[i] = 1.1;
    }

    mmsimd_f64_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(double)) == 0, "Error: memcmp(a, c, 65 * sizeof(double)) == 0 failed");
}

MU_TEST(ctest_mmsimd_f64_fill_003)
{
    double a[65];
    double b = -1.1;
    double c[65];
    
    for (int i = 0; i < 65; ++i) {
        c[i] = -1.1;
    }

    mmsimd_f64_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(double)) == 0, "Error: memcmp(a, c, 65 * sizeof(double)) == 0 failed");
}

MU_TEST(ctest_mmsimd_f64_fill_004)
{
    double a[65];
    double b = DBL_MAX;
    double c[65];

    for (int i = 0; i < 65; ++i) {
        c[i] = DBL_MAX;
    }

    mmsimd_f64_fill(a, 65, b);

    mu_assert(memcmp(a, c, 65 * sizeof(double)) == 0, "Error: memcmp(a, c, 65 * sizeof(double)) == 0 failed");
}

MU_TEST(ctest_mmsimd_i8_find_001)
{
    int8_t a[65];
    int8_t b = 0;
    mmint_t c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (int8_t)i;
    }

    c = mmsimd_i8_find(a, 65, b);

    mu_assert(c == 0, "Error: c == 0 failed");
    
    b = 64;
    c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (int8_t)i;
    }

    c = mmsimd_i8_find(a, 65, b);

    mu_assert(c == 64, "Error: c == 64 failed");

    b = 31;
    c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (int8_t)i;
    }

    c = mmsimd_i8_find(a, 65, b);

    mu_assert(c == 31, "Error: c == 64 failed");
}

MU_TEST(ctest_mmsimd_i8_find_002)
{
    int8_t a[65];
    int8_t b = -1;
    mmint_t c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (int8_t)i;
    }

    c = mmsimd_i8_find(a, 65, b);

    mu_assert(c == -1, "Error: c == -1 failed");
}

MU_TEST(ctest_mmsimd_u8_find_001)
{
    uint8_t a[65];
    uint8_t b = 0;
    mmint_t c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint8_t)i;
    }

    c = mmsimd_u8_find(a, 65, b);

    mu_assert(c == 0, "Error: c == 0 failed");
    
    b = 64;
    c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint8_t)i;
    }

    c = mmsimd_u8_find(a, 65, b);

    mu_assert(c == 64, "Error: c == 64 failed");

    b = 31;
    c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint8_t)i;
    }

    c = mmsimd_u8_find(a, 65, b);

    mu_assert(c == 31, "Error: c == 64 failed");
}

MU_TEST(ctest_mmsimd_u8_find_002)
{
    uint8_t a[65];
    uint8_t b = UINT8_MAX;
    mmint_t c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint8_t)i;
    }

    c = mmsimd_u8_find(a, 65, b);

    mu_assert(c == -1, "Error: c == -1 failed");
}

MU_TEST(ctest_mmsimd_u8_find_dual_val_001)
{
    /* basic: v1 hit, v2 hit, neither present */
    uint8_t a[65];
    for (int i = 0; i < 65; ++i)
        a[i] = (uint8_t)('0' + (i % 10));

    mu_assert(mmsimd_u8_find_dual_val(a, 65, '3', 'X') == 3,  "Error: v1 hit failed");
    mu_assert(mmsimd_u8_find_dual_val(a, 65, 'X', '3') == 3,  "Error: v2 hit failed");
    mu_assert(mmsimd_u8_find_dual_val(a, 65, 'X', 'Y') == -1, "Error: no hit failed");
}

MU_TEST(ctest_mmsimd_u8_find_dual_val_002)
{
    /* v1 == v2 must degrade to the single-key behaviour */
    uint8_t a[65];
    for (int i = 0; i < 65; ++i)
        a[i] = (uint8_t)i;

    mu_assert(mmsimd_u8_find_dual_val(a, 65, 31, 31) == 31, "Error: same key failed");
    mu_assert(mmsimd_u8_find_dual_val(a, 65, 31, 31) == mmsimd_u8_find(a, 65, 31),
        "Error: same key != u8_find");
}

MU_TEST(ctest_mmsimd_u8_find_dual_val_003)
{
    /* lowest index wins: v2 occurs first, v1 later */
    uint8_t a[8] = { 'z','z','z','z','A','z','a','z' };

    mu_assert(mmsimd_u8_find_dual_val(a, 8, 'a', 'A') == 4, "Error: lowest index failed");
    mu_assert(mmsimd_u8_find_dual_val(a, 8, 'A', 'a') == 4, "Error: argument order changed result");
}

MU_TEST(ctest_mmsimd_u8_find_dual_val_004)
{
    /* AVX2 32-byte block boundary and scalar tail */
    uint8_t a[70];
    for (int i = 0; i < 70; ++i)
        a[i] = 'x';

    mu_assert(mmsimd_u8_find_dual_val(a, 70, 'A', 'a') == -1, "Error: full scan failed");

    a[31] = 'A';
    mu_assert(mmsimd_u8_find_dual_val(a, 70, 'A', 'a') == 31, "Error: block boundary failed");

    a[31] = 'x';
    a[69] = 'a';
    mu_assert(mmsimd_u8_find_dual_val(a, 70, 'A', 'a') == 69, "Error: scalar tail failed");
}

MU_TEST(ctest_mmsimd_u8_find_dual_val_005)
{
    /* non-positive length must not read out of bounds */
    uint8_t a[4] = { 'A','B','C','D' };

    mu_assert(mmsimd_u8_find_dual_val(a, 0,  'A', 'a') == -1, "Error: len 0 failed");
    mu_assert(mmsimd_u8_find_dual_val(a, -1, 'A', 'a') == -1, "Error: len -1 failed");
}

MU_TEST(test_simd_dual_position_and_reverse_search)
{
    uint8_t buf[70] = { 0 };
    buf[2] = 0xFE; /* Only the first position matches. */
    buf[33] = buf[66] = 0xFE;
    buf[36] = buf[69] = 0x80;
    mu_check(mmsimd_u8_find_dual_pos(buf, 5, 0xFE, 2, 0x80, 5) == -1);
    mu_check(mmsimd_u8_find_dual_pos(buf, 36, 0xFE, 2, 0x80, 5) == -1);
    mu_check(mmsimd_u8_find_dual_pos(buf, 37, 0xFE, 2, 0x80, 5) == 31);
    mu_check(mmsimd_u8_find_dual_pos(buf, 70, 0x80, 5, 0xFE, 2) == 31);
    mu_check(mmsimd_u8_rfind_dual_val(buf, 0, 0x80, 0xFE) == -1);
    mu_check(mmsimd_u8_rfind_dual_val(buf, 70, 'a', 'b') == -1);
    mu_check(mmsimd_u8_rfind_dual_val(buf, 70, 0xFE, 0x80) == 69);
    mu_check(mmsimd_u8_rfind_dual_val(buf, 69, 0xFE, 0x80) == 66);
    mu_check(mmsimd_u8_rfind_dual_val(buf, 70, 0xFE, 0xFE) == 66);
    buf[36] = 0;
    mu_check(mmsimd_u8_find_dual_pos(buf, 70, 0xFE, 2, 0x80, 5) == 64);
    /* Lane 31 in the first block precedes lane 0 in the second. */
    buf[36] = buf[37] = 0x80;
    buf[34] = 0xFE;
    mu_check(mmsimd_u8_find_dual_pos(buf, 69, 0xFE, 2, 0x80, 5) == 31);
    buf[36] = 0;
    mu_check(mmsimd_u8_find_dual_pos(buf, 69, 0xFE, 2, 0x80, 5) == 32);
    buf[37] = 0;
    buf[65] = 0xFE;
    buf[68] = 0x80;
    mu_check(mmsimd_u8_find_dual_pos(buf, 68, 0x80, 5, 0xFE, 2) == -1);
    mu_check(mmsimd_u8_find_dual_pos(buf, 69, 0x80, 5, 0xFE, 2) == 63);
}

#define CHECK_RFIND(name, type, key) do { \
    type buf[65] = { 0 }; \
    buf[0] = buf[31] = buf[32] = buf[64] = key; \
    mu_check(mmsimd_##name##_rfind(buf, 0, key) == -1); \
    mu_check(mmsimd_##name##_rfind(buf, 65, 1) == -1); \
    mu_check(mmsimd_##name##_rfind(buf, 31, key) == 0); \
    mu_check(mmsimd_##name##_rfind(buf, 32, key) == 31); \
    mu_check(mmsimd_##name##_rfind(buf, 64, key) == 32); \
    mu_check(mmsimd_##name##_rfind(buf, 65, key) == 64); \
} while (0)

MU_TEST(test_simd_reverse_search)
{
    CHECK_RFIND(i8, int8_t, INT8_MIN);
    CHECK_RFIND(u8, uint8_t, UINT8_MAX);
    CHECK_RFIND(i16, int16_t, INT16_MIN);
    CHECK_RFIND(u16, uint16_t, UINT16_MAX);
    CHECK_RFIND(i32, int32_t, INT32_MIN);
    CHECK_RFIND(u32, uint32_t, UINT32_MAX);
    CHECK_RFIND(i64, int64_t, INT64_MIN);
    CHECK_RFIND(u64, uint64_t, UINT64_MAX);
}
#undef CHECK_RFIND

MU_TEST(ctest_mmsimd_i16_find_001)
{
    int16_t a[65];
    int16_t b = 0;
    mmint_t c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (int16_t)i;
    }

    c = mmsimd_i16_find(a, 65, b);

    mu_assert(c == 0, "Error: c == 0 failed");
    
    b = 64;
    c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (int16_t)i;
    }

    c = mmsimd_i16_find(a, 65, b);

    mu_assert(c == 64, "Error: c == 64 failed");

    b = 31;
    c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (int16_t)i;
    }

    c = mmsimd_i16_find(a, 65, b);

    mu_assert(c == 31, "Error: c == 64 failed");
}

MU_TEST(ctest_mmsimd_i16_find_002)
{
    int16_t a[65];
    int16_t b = -1;
    mmint_t c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (int16_t)i;
    }

    c = mmsimd_i16_find(a, 65, b);

    mu_assert(c == -1, "Error: c == -1 failed");
}

MU_TEST(ctest_mmsimd_u16_find_001)
{
    uint16_t a[65];
    uint16_t b = 0;
    mmint_t c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint16_t)i;
    }

    c = mmsimd_u16_find(a, 65, b);

    mu_assert(c == 0, "Error: c == 0 failed");
    
    b = 64;
    c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint16_t)i;
    }

    c = mmsimd_u16_find(a, 65, b);

    mu_assert(c == 64, "Error: c == 64 failed");

    b = 31;
    c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint16_t)i;
    }

    c = mmsimd_u16_find(a, 65, b);

    mu_assert(c == 31, "Error: c == 64 failed");   
}

MU_TEST(ctest_mmsimd_u16_find_002)
{
    uint16_t a[65];
    uint16_t b = UINT16_MAX;
    mmint_t c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint16_t)i;
    }

    c = mmsimd_u16_find(a, 65, b);

    mu_assert(c == -1, "Error: c == -1 failed");
}

MU_TEST(ctest_mmsimd_i32_find_001)
{
    int32_t a[65];
    int32_t b = 0;
    mmint_t c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (int32_t)i;
    }

    c = mmsimd_i32_find(a, 65, b);

    mu_assert(c == 0, "Error: c == 0 failed");
    
    b = 64;
    c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (int32_t)i;
    }

    c = mmsimd_i32_find(a, 65, b);

    mu_assert(c == 64, "Error: c == 64 failed");

    b = 31;
    c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (int32_t)i;
    }

    c = mmsimd_i32_find(a, 65, b);

    mu_assert(c == 31, "Error: c == 64 failed");
}

MU_TEST(ctest_mmsimd_i32_find_002)
{
    int32_t a[65];
    int32_t b = -1;
    mmint_t c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (int32_t)i;
    }

    c = mmsimd_i32_find(a, 65, b);

    mu_assert(c == -1, "Error: c == -1 failed");
}

MU_TEST(ctest_mmsimd_u32_find_001)
{
    uint32_t a[65];
    uint32_t b = 0;
    mmint_t c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint32_t)i;
    }

    c = mmsimd_u32_find(a, 65, b);

    mu_assert(c == 0, "Error: c == 0 failed");
    
    b = 64;
    c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint32_t)i;
    }

    c = mmsimd_u32_find(a, 65, b);

    mu_assert(c == 64, "Error: c == 64 failed");

    b = 31;
    c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint32_t)i;
    }

    c = mmsimd_u32_find(a, 65, b);

    mu_assert(c == 31, "Error: c == 64 failed");   
}

MU_TEST(ctest_mmsimd_u32_find_002)
{
    uint32_t a[65];
    uint32_t b = UINT32_MAX;
    mmint_t c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint32_t)i;
    }

    c = mmsimd_u32_find(a, 65, b);

    mu_assert(c == -1, "Error: c == -1 failed");
}

MU_TEST(ctest_mmsimd_i64_find_001)
{
    int64_t a[65];
    int64_t b = 0;
    mmint_t c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (int64_t)i;
    }

    c = mmsimd_i64_find(a, 65, b);

    mu_assert(c == 0, "Error: c == 0 failed");
    
    b = 64;
    c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (int64_t)i;
    }

    c = mmsimd_i64_find(a, 65, b);

    mu_assert(c == 64, "Error: c == 64 failed");

    b = 31;
    c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (int64_t)i;
    }

    c = mmsimd_i64_find(a, 65, b);

    mu_assert(c == 31, "Error: c == 64 failed");
}

MU_TEST(ctest_mmsimd_i64_find_002)
{
    int64_t a[65];
    int64_t b = -1;
    mmint_t c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (int64_t)i;
    }

    c = mmsimd_i64_find(a, 65, b);

    mu_assert(c == -1, "Error: c == -1 failed");
}

MU_TEST(ctest_mmsimd_u64_find_001)
{
    uint64_t a[65];
    uint64_t b = 0;
    mmint_t c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint64_t)i;
    }

    c = mmsimd_u64_find(a, 65, b);

    mu_assert(c == 0, "Error: c == 0 failed");
    
    b = 64;
    c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint64_t)i;
    }

    c = mmsimd_u64_find(a, 65, b);

    mu_assert(c == 64, "Error: c == 64 failed");

    b = 31;
    c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint64_t)i;
    }

    c = mmsimd_u64_find(a, 65, b);

    mu_assert(c == 31, "Error: c == 64 failed");   
}

MU_TEST(ctest_mmsimd_u64_find_002)
{
    uint64_t a[65];
    uint64_t b = UINT64_MAX;
    mmint_t c = -1;

    for (int i = 0; i < 65; ++i) {
        a[i] = (uint64_t)i;
    }

    c = mmsimd_u64_find(a, 65, b);

    mu_assert(c == -1, "Error: c == -1 failed");
}

// 检查数组辅助函数
#define CHECK_ARRAY(type, expect, result, len) \
    for(size_t i = 0; i < (len); ++i) { \
        mu_check((expect)[i] == (result)[i]); \
    }

#define CHECK_ARRAY_FLOAT(expect, result, len) \
    for(size_t i = 0; i < (len); ++i) { \
        mu_assert_double_eq((expect)[i], (result)[i]); \
    }

// -------------------- 各类型clamp函数的测试用例 --------------------

MU_TEST(test_i8_clamp_basic_001) {
    int8_t in[] = {-128, -10, 0, 10, 127};
    int8_t expect[] = {-10, -10, 0, 10, 10};
    int8_t out[5] = {0};
    mmsimd_i8_clamp(in, -10, 10, out, 5);
    CHECK_ARRAY(int8_t, expect, out, 5);
}

MU_TEST(test_u8_clamp_basic_001) {
    uint8_t in[] = {0, 5, 100, 200, 255};
    uint8_t expect[] = {5, 5, 100, 200, 200};
    uint8_t out[5] = {0};
    mmsimd_u8_clamp(in, 5, 200, out, 5);
    CHECK_ARRAY(uint8_t, expect, out, 5);
}

MU_TEST(test_i16_clamp_basic_001) {
    int16_t in[] = {-32000, -100, 0, 100, 32000};
    int16_t expect[] = {-100, -100, 0, 100, 100};
    int16_t out[5] = {0};
    mmsimd_i16_clamp(in, -100, 100, out, 5);
    CHECK_ARRAY(int16_t, expect, out, 5);
}

MU_TEST(test_u16_clamp_basic_001) {
    uint16_t in[] = {0, 100, 1000, 60000, 65535};
    uint16_t expect[] = {100, 100, 1000, 6000, 6000};
    uint16_t out[5] = {0};
    mmsimd_u16_clamp(in, 100, 6000, out, 5);
    CHECK_ARRAY(uint16_t, expect, out, 5);
}

MU_TEST(test_i32_clamp_basic_001) {
    int32_t in[] = {-100000, -50, 0, 50, 100000};
    int32_t expect[] = {-50, -50, 0, 50, 50};
    int32_t out[5] = {0};
    mmsimd_i32_clamp(in, -50, 50, out, 5);
    CHECK_ARRAY(int32_t, expect, out, 5);
}

MU_TEST(test_u32_clamp_basic_001) {
    uint32_t in[] = {0, 100, 1000, 70000, 100000};
    uint32_t expect[] = {100, 100, 1000, 7000, 7000};
    uint32_t out[5] = {0};
    mmsimd_u32_clamp(in, 100, 7000, out, 5);
    CHECK_ARRAY(uint32_t, expect, out, 5);
}

MU_TEST(test_i64_clamp_basic_001) {
    int64_t in[] = {-10000000000LL, -100, 0, 100, 10000000000LL};
    int64_t expect[] = {-100, -100, 0, 100, 100};
    int64_t out[5] = {0};
    mmsimd_i64_clamp(in, -100, 100, out, 5);
    CHECK_ARRAY(int64_t, expect, out, 5);
}

MU_TEST(test_u64_clamp_basic_001) {
    uint64_t in[] = {0, 100, 10000, 200000, 100000000000ULL};
    uint64_t expect[] = {100, 100, 10000, 50000, 50000};
    uint64_t out[5] = {0};
    mmsimd_u64_clamp(in, 100, 50000, out, 5);
    CHECK_ARRAY(uint64_t, expect, out, 5);
}

MU_TEST(test_f32_clamp_basic_001) {
    float in[] = {-10.5f, 0.0f, 2.5f, 10.0f, 20.0f};
    float expect[] = {0.0f, 0.0f, 2.5f, 10.0f, 10.0f};
    float out[5] = {0};
    mmsimd_f32_clamp(in, 0.0f, 10.0f, out, 5);
    CHECK_ARRAY_FLOAT(expect, out, 5);
}

MU_TEST(test_f64_clamp_basic_001) {
    double in[] = {-1.0, 0.0, 1.5, 2.0, 3.0};
    double expect[] = {0.0, 0.0, 1.5, 2.0, 2.0};
    double out[5] = {0};
    mmsimd_f64_clamp(in, 0.0, 2.0, out, 5);
    CHECK_ARRAY_FLOAT(expect, out, 5);
}

// 0长度、边界、全等等特殊情况
MU_TEST(test_clamp_zero_length_001) {
    int8_t in[] = { 2 }, out[] = { 42 };
    mmsimd_i8_clamp(in, -1, 1, out, 0);
    mu_check(out[0] == 42);
}

MU_TEST(test_clamp_min_eq_max_001) {
    int16_t in[] = {1, 2, 3};
    int16_t expect[] = {2, 2, 2};
    int16_t out[3] = {0};
    mmsimd_i16_clamp(in, 2, 2, out, 3);
    CHECK_ARRAY(int16_t, expect, out, 3);
}

MU_TEST(test_clamp_all_within_range_001) {
    int32_t in[] = {1, 2, 3};
    int32_t expect[] = {1, 2, 3};
    int32_t out[3] = {0};
    mmsimd_i32_clamp(in, 0, 10, out, 3);
    CHECK_ARRAY(int32_t, expect, out, 3);
}

MU_TEST(test_i8_clamp_large_001) {
    int8_t in[256];
    int8_t out[256];
    int8_t expect[256];
    int8_t min = -50, max = 50;

    // 填充输入数据，范围覆盖[-128, 127]
    for (size_t i = 0; i < 256; ++i) {
        in[i] = (int8_t)((i * 2) - 128); // -128, -126, ..., 126
        if (in[i] < min)
            expect[i] = min;
        else if (in[i] > max)
            expect[i] = max;
        else
            expect[i] = in[i];
    }
    mmsimd_i8_clamp(in, min, max, out, 256);
    for (size_t i = 0; i < 256; ++i) {
        mu_assert_int_eq(expect[i], out[i]);
    }
}

MU_TEST(test_u8_clamp_large_001) {
    uint8_t in[256];
    uint8_t out[256];
    uint8_t expect[256];
    uint8_t min = 64, max = 192;

    for (size_t i = 0; i < 256; ++i) {
        in[i] = (uint8_t)i; // 0~255
        if (in[i] < min)
            expect[i] = min;
        else if (in[i] > max)
            expect[i] = max;
        else
            expect[i] = in[i];
    }
    mmsimd_u8_clamp(in, min, max, out, 256);
    for (size_t i = 0; i < 256; ++i) {
        mu_assert_int_eq(expect[i], out[i]);
    }
}

MU_TEST(test_i16_clamp_large_001) {
    int16_t in[256];
    int16_t out[256];
    int16_t expect[256];
    int16_t min = -1000, max = 1000;
    for (size_t i = 0; i < 256; ++i) {
        in[i] = (int16_t)((i - 128) * 10); // -1280, -1270, ..., 1270
        if (in[i] < min)
            expect[i] = min;
        else if (in[i] > max)
            expect[i] = max;
        else
            expect[i] = in[i];
    }
    mmsimd_i16_clamp(in, min, max, out, 256);
    for (size_t i = 0; i < 256; ++i) {
        mu_assert_int_eq(expect[i], out[i]);
    }
}

MU_TEST(test_f32_clamp_large_001) {
    float in[256];
    float out[256];
    float expect[256];
    float min = -5.5f, max = 7.75f;
    for (size_t i = 0; i < 256; ++i) {
        in[i] = ((float)i - 128.0f) / 10.0f; // -12.8 ~ 12.7
        if (in[i] < min)
            expect[i] = min;
        else if (in[i] > max)
            expect[i] = max;
        else
            expect[i] = in[i];
    }
    mmsimd_f32_clamp(in, min, max, out, 256);
    for (size_t i = 0; i < 256; ++i) {
        mu_assert_double_eq(expect[i], out[i]);
    }
}

MU_TEST(test_u16_clamp_large_001) {
    uint16_t in[256];
    uint16_t out[256];
    uint16_t expect[256];
    uint16_t min = 1000, max = 50000;
    for (size_t i = 0; i < 256; ++i) {
        in[i] = (uint16_t)(i * 300); // 0, 300, ..., 300*255
        if (in[i] < min)
            expect[i] = min;
        else if (in[i] > max)
            expect[i] = max;
        else
            expect[i] = in[i];
    }
    mmsimd_u16_clamp(in, min, max, out, 256);
    for (size_t i = 0; i < 256; ++i) {
        mu_assert_int_eq(expect[i], out[i]);
    }
}

MU_TEST(test_i32_clamp_large_001) {
    int32_t in[256];
    int32_t out[256];
    int32_t expect[256];
    int32_t min = -1234567, max = 654321;
    for (size_t i = 0; i < 256; ++i) {
        in[i] = (int32_t)((int32_t)i * 10000 - 1500000); // -1,500,000 ... 1,110,000
        if (in[i] < min)
            expect[i] = min;
        else if (in[i] > max)
            expect[i] = max;
        else
            expect[i] = in[i];
    }
    mmsimd_i32_clamp(in, min, max, out, 256);
    for (size_t i = 0; i < 256; ++i) {
        mu_assert_int_eq(expect[i], out[i]);
    }
}

MU_TEST(test_u32_clamp_large_001) {
    uint32_t in[256];
    uint32_t out[256];
    uint32_t expect[256];
    uint32_t min = 12345, max = 7654321;
    for (size_t i = 0; i < 256; ++i) {
        in[i] = (uint32_t)(i * 70000); // 0, 70000, ..., 70000*255
        if (in[i] < min)
            expect[i] = min;
        else if (in[i] > max)
            expect[i] = max;
        else
            expect[i] = in[i];
    }
    mmsimd_u32_clamp(in, min, max, out, 256);
    for (size_t i = 0; i < 256; ++i) {
        mu_assert_int_eq(expect[i], out[i]);
    }
}

MU_TEST(test_i64_clamp_large_001) {
    int64_t in[256];
    int64_t out[256];
    int64_t expect[256];
    int64_t min = -10000000000LL, max = 20000000000LL;
    for (size_t i = 0; i < 256; ++i) {
        in[i] = (int64_t)i * 100000000 - 12000000000LL; // -12e9, -11.9e9, ..., 13.4e9
        if (in[i] < min)
            expect[i] = min;
        else if (in[i] > max)
            expect[i] = max;
        else
            expect[i] = in[i];
    }
    mmsimd_i64_clamp(in, min, max, out, 256);
    for (size_t i = 0; i < 256; ++i) {
        mu_check(expect[i] == out[i]);
    }
}

MU_TEST(test_u64_clamp_large_001) {
    uint64_t in[256];
    uint64_t out[256];
    uint64_t expect[256];
    uint64_t min = 4000000000ULL, max = 90000000000ULL;
    for (size_t i = 0; i < 256; ++i) {
        in[i] = (uint64_t)i * 500000000ULL; // 0, 5e8, ..., 1.275e11
        if (in[i] < min)
            expect[i] = min;
        else if (in[i] > max)
            expect[i] = max;
        else
            expect[i] = in[i];
    }
    mmsimd_u64_clamp(in, min, max, out, 256);
    for (size_t i = 0; i < 256; ++i) {
        mu_check(expect[i] == out[i]);
    }
}

MU_TEST(test_f64_clamp_large_001) {
    double in[256];
    double out[256];
    double expect[256];
    double min = -123.456, max = 789.123;
    for (size_t i = 0; i < 256; ++i) {
        in[i] = (double)i * 10.1 - 400.0; // -400.0, -389.9, ..., 2185.5
        if (in[i] < min)
            expect[i] = min;
        else if (in[i] > max)
            expect[i] = max;
        else
            expect[i] = in[i];
    }
    mmsimd_f64_clamp(in, min, max, out, 256);
    for (size_t i = 0; i < 256; ++i) {
        mu_assert_double_eq(expect[i], out[i]);
    }
}

MU_TEST_SUITE(ctest_suite) {
    MU_RUN_TEST(ctest_mmsimd_i8_add_001);
    MU_RUN_TEST(ctest_mmsimd_i8_add_002);
    MU_RUN_TEST(ctest_mmsimd_i8_add_003);
    MU_RUN_TEST(ctest_mmsimd_i8_add_004);
    MU_RUN_TEST(ctest_mmsimd_u8_add_001);
    MU_RUN_TEST(ctest_mmsimd_u8_add_002);
    MU_RUN_TEST(ctest_mmsimd_u8_add_003);
    MU_RUN_TEST(ctest_mmsimd_u8_add_004);

    MU_RUN_TEST(ctest_mmsimd_i16_add_001);
    MU_RUN_TEST(ctest_mmsimd_i16_add_002);
    MU_RUN_TEST(ctest_mmsimd_i16_add_003);
    MU_RUN_TEST(ctest_mmsimd_i16_add_004);
    MU_RUN_TEST(ctest_mmsimd_u16_add_001);
    MU_RUN_TEST(ctest_mmsimd_u16_add_002);
    MU_RUN_TEST(ctest_mmsimd_u16_add_003);
    MU_RUN_TEST(ctest_mmsimd_u16_add_004);

    MU_RUN_TEST(ctest_mmsimd_i32_add_001);
    MU_RUN_TEST(ctest_mmsimd_i32_add_002);
    MU_RUN_TEST(ctest_mmsimd_i32_add_003);
    MU_RUN_TEST(ctest_mmsimd_i32_add_004);
    MU_RUN_TEST(ctest_mmsimd_u32_add_001);
    MU_RUN_TEST(ctest_mmsimd_u32_add_002);
    MU_RUN_TEST(ctest_mmsimd_u32_add_003);
    MU_RUN_TEST(ctest_mmsimd_u32_add_004);

    MU_RUN_TEST(ctest_mmsimd_i64_add_001);
    MU_RUN_TEST(ctest_mmsimd_i64_add_002);
    MU_RUN_TEST(ctest_mmsimd_i64_add_003);
    MU_RUN_TEST(ctest_mmsimd_i64_add_004);
    MU_RUN_TEST(ctest_mmsimd_u64_add_001);
    MU_RUN_TEST(ctest_mmsimd_u64_add_002);
    MU_RUN_TEST(ctest_mmsimd_u64_add_003);
    MU_RUN_TEST(ctest_mmsimd_u64_add_004);

    MU_RUN_TEST(ctest_mmsimd_i8_sub_001);
    MU_RUN_TEST(ctest_mmsimd_i8_sub_002);
    MU_RUN_TEST(ctest_mmsimd_i8_sub_003);
    MU_RUN_TEST(ctest_mmsimd_i8_sub_004);
    MU_RUN_TEST(ctest_mmsimd_u8_sub_001);
    MU_RUN_TEST(ctest_mmsimd_u8_sub_002);
    MU_RUN_TEST(ctest_mmsimd_u8_sub_003);
    MU_RUN_TEST(ctest_mmsimd_u8_sub_004);

    MU_RUN_TEST(ctest_mmsimd_i16_sub_001);
    MU_RUN_TEST(ctest_mmsimd_i16_sub_002);
    MU_RUN_TEST(ctest_mmsimd_i16_sub_003);
    MU_RUN_TEST(ctest_mmsimd_i16_sub_004);
    MU_RUN_TEST(ctest_mmsimd_u16_sub_001);
    MU_RUN_TEST(ctest_mmsimd_u16_sub_002);
    MU_RUN_TEST(ctest_mmsimd_u16_sub_003);
    MU_RUN_TEST(ctest_mmsimd_u16_sub_004);

    MU_RUN_TEST(ctest_mmsimd_i32_sub_001);
    MU_RUN_TEST(ctest_mmsimd_i32_sub_002);
    MU_RUN_TEST(ctest_mmsimd_i32_sub_003);
    MU_RUN_TEST(ctest_mmsimd_i32_sub_004);
    MU_RUN_TEST(ctest_mmsimd_u32_sub_001);
    MU_RUN_TEST(ctest_mmsimd_u32_sub_002);
    MU_RUN_TEST(ctest_mmsimd_u32_sub_003);
    MU_RUN_TEST(ctest_mmsimd_u32_sub_004);

    MU_RUN_TEST(ctest_mmsimd_i64_sub_001);
    MU_RUN_TEST(ctest_mmsimd_i64_sub_002);
    MU_RUN_TEST(ctest_mmsimd_i64_sub_003);
    MU_RUN_TEST(ctest_mmsimd_i64_sub_004);
    MU_RUN_TEST(ctest_mmsimd_u64_sub_001);
    MU_RUN_TEST(ctest_mmsimd_u64_sub_002);
    MU_RUN_TEST(ctest_mmsimd_u64_sub_003);
    MU_RUN_TEST(ctest_mmsimd_u64_sub_004);

    MU_RUN_TEST(ctest_mmsimd_i8_mul_001);
    MU_RUN_TEST(ctest_mmsimd_i8_mul_002);
    MU_RUN_TEST(ctest_mmsimd_i8_mul_003);
    MU_RUN_TEST(ctest_mmsimd_i8_mul_004);
    MU_RUN_TEST(ctest_mmsimd_u8_mul_001);
    MU_RUN_TEST(ctest_mmsimd_u8_mul_002);
    MU_RUN_TEST(ctest_mmsimd_u8_mul_003);
    MU_RUN_TEST(ctest_mmsimd_u8_mul_004);
    
    MU_RUN_TEST(ctest_mmsimd_i16_mul_001);
    MU_RUN_TEST(ctest_mmsimd_i16_mul_002);
    MU_RUN_TEST(ctest_mmsimd_i16_mul_003);
    MU_RUN_TEST(ctest_mmsimd_i16_mul_004);
    MU_RUN_TEST(ctest_mmsimd_u16_mul_001);
    MU_RUN_TEST(ctest_mmsimd_u16_mul_002);
    MU_RUN_TEST(ctest_mmsimd_u16_mul_003);
    MU_RUN_TEST(ctest_mmsimd_u16_mul_004);

    MU_RUN_TEST(ctest_mmsimd_i32_mul_001);
    MU_RUN_TEST(ctest_mmsimd_i32_mul_002);
    MU_RUN_TEST(ctest_mmsimd_i32_mul_003);
    MU_RUN_TEST(ctest_mmsimd_i32_mul_004);
    MU_RUN_TEST(ctest_mmsimd_u32_mul_001);
    MU_RUN_TEST(ctest_mmsimd_u32_mul_002);
    MU_RUN_TEST(ctest_mmsimd_u32_mul_003);
    MU_RUN_TEST(ctest_mmsimd_u32_mul_004);

    MU_RUN_TEST(ctest_mmsimd_i64_mul_001);
    MU_RUN_TEST(ctest_mmsimd_i64_mul_002);
    MU_RUN_TEST(ctest_mmsimd_i64_mul_003);
    MU_RUN_TEST(ctest_mmsimd_i64_mul_004);
    MU_RUN_TEST(ctest_mmsimd_u64_mul_001);
    MU_RUN_TEST(ctest_mmsimd_u64_mul_002);
    MU_RUN_TEST(ctest_mmsimd_u64_mul_003);
    MU_RUN_TEST(ctest_mmsimd_u64_mul_004);

    MU_RUN_TEST(ctest_mmsimd_i8_div_001);
    MU_RUN_TEST(ctest_mmsimd_i8_div_002);
    MU_RUN_TEST(ctest_mmsimd_i8_div_003);
    MU_RUN_TEST(ctest_mmsimd_i8_div_004);
    MU_RUN_TEST(ctest_mmsimd_u8_div_001);
    MU_RUN_TEST(ctest_mmsimd_u8_div_002);
    MU_RUN_TEST(ctest_mmsimd_u8_div_003);
    MU_RUN_TEST(ctest_mmsimd_u8_div_004);

    MU_RUN_TEST(ctest_mmsimd_i16_div_001);
    MU_RUN_TEST(ctest_mmsimd_i16_div_002);
    MU_RUN_TEST(ctest_mmsimd_i16_div_003);
    MU_RUN_TEST(ctest_mmsimd_i16_div_004);
    MU_RUN_TEST(ctest_mmsimd_u16_div_001);
    MU_RUN_TEST(ctest_mmsimd_u16_div_002);
    MU_RUN_TEST(ctest_mmsimd_u16_div_003);
    MU_RUN_TEST(ctest_mmsimd_u16_div_004);

    MU_RUN_TEST(ctest_mmsimd_i32_div_001);
    MU_RUN_TEST(ctest_mmsimd_i32_div_002);
    MU_RUN_TEST(ctest_mmsimd_i32_div_003);
    MU_RUN_TEST(ctest_mmsimd_i32_div_004);
    MU_RUN_TEST(ctest_mmsimd_u32_div_001);
    MU_RUN_TEST(ctest_mmsimd_u32_div_002);
    MU_RUN_TEST(ctest_mmsimd_u32_div_003);
    MU_RUN_TEST(ctest_mmsimd_u32_div_004);

    MU_RUN_TEST(ctest_mmsimd_i64_div_001);
    MU_RUN_TEST(ctest_mmsimd_i64_div_002);
    MU_RUN_TEST(ctest_mmsimd_i64_div_003);
    MU_RUN_TEST(ctest_mmsimd_i64_div_004);
    MU_RUN_TEST(ctest_mmsimd_u64_div_001);
    MU_RUN_TEST(ctest_mmsimd_u64_div_002);
    MU_RUN_TEST(ctest_mmsimd_u64_div_003);
    MU_RUN_TEST(ctest_mmsimd_u64_div_004);

    MU_RUN_TEST(test_simd_scalar_and_vector_arithmetic);
    MU_RUN_TEST(ctest_mmsimd_i8_to_i16_001);
    MU_RUN_TEST(test_simd_integer_conversions);
    MU_RUN_TEST(test_simd_floating_conversions);
    MU_RUN_TEST(test_simd_sign_extension_tails);

    MU_RUN_TEST(ctest_mmsimd_i16_fill_001);
    MU_RUN_TEST(ctest_mmsimd_i16_fill_002);
    MU_RUN_TEST(ctest_mmsimd_i16_fill_003);
    MU_RUN_TEST(ctest_mmsimd_u16_fill_001);
    MU_RUN_TEST(ctest_mmsimd_u16_fill_002);
    MU_RUN_TEST(ctest_mmsimd_u16_fill_003);
    MU_RUN_TEST(ctest_mmsimd_i32_fill_001);
    MU_RUN_TEST(ctest_mmsimd_i32_fill_002);
    MU_RUN_TEST(ctest_mmsimd_i32_fill_003);
    MU_RUN_TEST(ctest_mmsimd_i32_fill_004);
    MU_RUN_TEST(ctest_mmsimd_u32_fill_001);
    MU_RUN_TEST(ctest_mmsimd_u32_fill_002);
    MU_RUN_TEST(ctest_mmsimd_u32_fill_003);
    MU_RUN_TEST(ctest_mmsimd_i64_fill_001);
    MU_RUN_TEST(ctest_mmsimd_i64_fill_002);
    MU_RUN_TEST(ctest_mmsimd_i64_fill_003);
    MU_RUN_TEST(ctest_mmsimd_i64_fill_004);
    MU_RUN_TEST(ctest_mmsimd_u64_fill_001);
    MU_RUN_TEST(ctest_mmsimd_u64_fill_002);
    MU_RUN_TEST(ctest_mmsimd_u64_fill_003);
    MU_RUN_TEST(ctest_mmsimd_f32_fill_001);
    MU_RUN_TEST(ctest_mmsimd_f32_fill_002);
    MU_RUN_TEST(ctest_mmsimd_f32_fill_003);
    MU_RUN_TEST(ctest_mmsimd_f32_fill_004);
    MU_RUN_TEST(ctest_mmsimd_f64_fill_001);
    MU_RUN_TEST(ctest_mmsimd_f64_fill_002);
    MU_RUN_TEST(ctest_mmsimd_f64_fill_003);
    MU_RUN_TEST(ctest_mmsimd_f64_fill_004);

    MU_RUN_TEST(ctest_mmsimd_i8_find_001);
    MU_RUN_TEST(ctest_mmsimd_i8_find_002);
    MU_RUN_TEST(ctest_mmsimd_u8_find_001);
    MU_RUN_TEST(ctest_mmsimd_u8_find_002);
    MU_RUN_TEST(ctest_mmsimd_u8_find_dual_val_001);
    MU_RUN_TEST(ctest_mmsimd_u8_find_dual_val_002);
    MU_RUN_TEST(ctest_mmsimd_u8_find_dual_val_003);
    MU_RUN_TEST(ctest_mmsimd_u8_find_dual_val_004);
    MU_RUN_TEST(ctest_mmsimd_u8_find_dual_val_005);
    MU_RUN_TEST(test_simd_dual_position_and_reverse_search);
    MU_RUN_TEST(test_simd_reverse_search);
    MU_RUN_TEST(ctest_mmsimd_i16_find_001);
    MU_RUN_TEST(ctest_mmsimd_i16_find_002);
    MU_RUN_TEST(ctest_mmsimd_u16_find_001);
    MU_RUN_TEST(ctest_mmsimd_u16_find_002);
    MU_RUN_TEST(ctest_mmsimd_i32_find_001);
    MU_RUN_TEST(ctest_mmsimd_i32_find_002);
    MU_RUN_TEST(ctest_mmsimd_u32_find_001);
    MU_RUN_TEST(ctest_mmsimd_u32_find_002);
    MU_RUN_TEST(ctest_mmsimd_i64_find_001);
    MU_RUN_TEST(ctest_mmsimd_i64_find_002);
    MU_RUN_TEST(ctest_mmsimd_u64_find_001);
    MU_RUN_TEST(ctest_mmsimd_u64_find_002);

    MU_RUN_TEST(test_i8_clamp_basic_001);
    MU_RUN_TEST(test_u8_clamp_basic_001);
    MU_RUN_TEST(test_i16_clamp_basic_001);
    MU_RUN_TEST(test_u16_clamp_basic_001);
    MU_RUN_TEST(test_i32_clamp_basic_001);
    MU_RUN_TEST(test_u32_clamp_basic_001);
    MU_RUN_TEST(test_i64_clamp_basic_001);
    MU_RUN_TEST(test_u64_clamp_basic_001);
    MU_RUN_TEST(test_f32_clamp_basic_001);
    MU_RUN_TEST(test_f64_clamp_basic_001);
    MU_RUN_TEST(test_clamp_zero_length_001);
    MU_RUN_TEST(test_clamp_min_eq_max_001);
    MU_RUN_TEST(test_clamp_all_within_range_001);

    MU_RUN_TEST(test_i8_clamp_large_001);
    MU_RUN_TEST(test_u8_clamp_large_001);
    MU_RUN_TEST(test_i16_clamp_large_001);
    MU_RUN_TEST(test_f32_clamp_large_001);
    MU_RUN_TEST(test_u16_clamp_large_001);
    MU_RUN_TEST(test_i32_clamp_large_001);
    MU_RUN_TEST(test_u32_clamp_large_001);
    MU_RUN_TEST(test_i64_clamp_large_001);
    MU_RUN_TEST(test_u64_clamp_large_001);
    MU_RUN_TEST(test_f64_clamp_large_001);
    
}

int main() {
    MU_RUN_SUITE(ctest_suite);
    MU_REPORT();
    return MU_EXIT_CODE;
}
