
#include <immintrin.h>
#include <meme/string_fwd.h>
#include <mego/predef/compiler/visualc.h>
#include <mego/predef/symbol/inline.h>
#include <mego/predef/symbol/target_avx2.h>

#define MMSIMD_AVX2_I16_OFFSET (mmint_t)(sizeof(__m256i) / sizeof(int16_t))
#define MMSIMD_AVX2_I32_OFFSET (mmint_t)(sizeof(__m256i) / sizeof(int32_t))
#define MMSIMD_AVX2_I64_OFFSET (mmint_t)(sizeof(__m256i) / sizeof(int64_t))
#define MMSIMD_AVX2_U16_OFFSET (mmint_t)(sizeof(__m256i) / sizeof(uint16_t))
#define MMSIMD_AVX2_U32_OFFSET (mmint_t)(sizeof(__m256i) / sizeof(uint32_t))
#define MMSIMD_AVX2_U64_OFFSET (mmint_t)(sizeof(__m256i) / sizeof(uint64_t))
#define MMSIMD_AVX2_F32_OFFSET (mmint_t)(sizeof(__m256)  / sizeof(float))
#define MMSIMD_AVX2_F64_OFFSET (mmint_t)(sizeof(__m256d) / sizeof(double))

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i8_add(
    const int8_t* _a, const int8_t* _b, int8_t* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + (mmint_t)sizeof(__m256i) <= _n; _i += (mmint_t)sizeof(__m256i))
    {
        __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
        __m256i vb = _mm256_loadu_si256((__m256i*) & _b[_i]);

        __m256i vr = _mm256_add_epi8(va, vb);

        _mm256_storeu_si256((__m256i*) & _c[_i], vr);
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i8_add_scalar(
    const int8_t* _a, int8_t _b, int8_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= (mmint_t)sizeof(__m256i) + _i)
    {
        __m256i vb = _mm256_set1_epi8(_b);
        for (; _i + (mmint_t)sizeof(__m256i) <= _n; _i += (mmint_t)sizeof(__m256i))
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_add_epi8(va, vb);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i8_sub(
    const int8_t* _a, const int8_t* _b, int8_t* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + (mmint_t)sizeof(__m256i) <= _n; _i += (mmint_t)sizeof(__m256i))
    {
        __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
        __m256i vb = _mm256_loadu_si256((__m256i*) & _b[_i]);

        __m256i vr = _mm256_sub_epi8(va, vb);

        _mm256_storeu_si256((__m256i*) & _c[_i], vr);
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i8_sub_scalar(
    const int8_t* _a, int8_t _b, int8_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= (mmint_t)sizeof(__m256i) + _i)
    {
        __m256i vb = _mm256_set1_epi8(_b);
        for (; _i + (mmint_t)sizeof(__m256i) <= _n; _i += (mmint_t)sizeof(__m256i))
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_sub_epi8(va, vb);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}

#if MG_COMP__MSVC_AVAIL
MG_CAPI_INLINE mmint_t __mmsimd_avx2_i8_div(
    const int8_t* _a, const int8_t* _b, int8_t* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + (mmint_t)sizeof(__m256i) <= _n; _i += (mmint_t)sizeof(__m256i))
    {
        __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
        __m256i vb = _mm256_loadu_si256((__m256i*) & _b[_i]);

        __m256i vr = _mm256_div_epi8(va, vb);

        _mm256_storeu_si256((__m256i*) & _c[_i], vr);
    }
    return _i;
}
#endif

#if MG_COMP__MSVC_AVAIL
MG_CAPI_INLINE mmint_t __mmsimd_avx2_i8_div_scalar(
    const int8_t* _a, int8_t _b, int8_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= (mmint_t)sizeof(__m256i) + _i)
    {
        __m256i vb = _mm256_set1_epi8(_b);
        for (; _i + (mmint_t)sizeof(__m256i) <= _n; _i += (mmint_t)sizeof(__m256i))
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_div_epi8(va, vb);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}
#endif

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i16_add(
    const int16_t* _a, const int16_t* _b, int16_t* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_I16_OFFSET <= _n; _i += MMSIMD_AVX2_I16_OFFSET)
    {
        __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
        __m256i vb = _mm256_loadu_si256((__m256i*) & _b[_i]);

        __m256i vr = _mm256_add_epi16(va, vb);

        _mm256_storeu_si256((__m256i*) & _c[_i], vr);
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i16_add_scalar(
    const int16_t* _a, int16_t _b, int16_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_I16_OFFSET + _i)
    {
        __m256i vb = _mm256_set1_epi16(_b);
        for (; _i + MMSIMD_AVX2_I16_OFFSET <= _n; _i += MMSIMD_AVX2_I16_OFFSET)
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_add_epi16(va, vb);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i16_sub(
    const int16_t* _a, const int16_t* _b, int16_t* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_I16_OFFSET <= _n; _i += MMSIMD_AVX2_I16_OFFSET)
    {
        __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
        __m256i vb = _mm256_loadu_si256((__m256i*) & _b[_i]);

        __m256i vr = _mm256_sub_epi16(va, vb);

        _mm256_storeu_si256((__m256i*) & _c[_i], vr);
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i16_sub_scalar(
    const int16_t* _a, int16_t _b, int16_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_I16_OFFSET + _i)
    {
        __m256i vb = _mm256_set1_epi16(_b);
        for (; _i + MMSIMD_AVX2_I16_OFFSET <= _n; _i += MMSIMD_AVX2_I16_OFFSET)
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_sub_epi16(va, vb);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}

#if MG_COMP__MSVC_AVAIL
MG_CAPI_INLINE mmint_t __mmsimd_avx2_i16_div(
    const int16_t* _a, const int16_t* _b, int16_t* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_I16_OFFSET <= _n; _i += MMSIMD_AVX2_I16_OFFSET)
    {
        __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
        __m256i vb = _mm256_loadu_si256((__m256i*) & _b[_i]);

        __m256i vr = _mm256_div_epi16(va, vb);

        _mm256_storeu_si256((__m256i*) & _c[_i], vr);
    }
    return _i;
}
#endif

#if MG_COMP__MSVC_AVAIL
MG_CAPI_INLINE mmint_t __mmsimd_avx2_i16_div_scalar(
    const int16_t* _a, int16_t _b, int16_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_I16_OFFSET + _i)
    {
        __m256i vb = _mm256_set1_epi16(_b);
        for (; _i + MMSIMD_AVX2_I16_OFFSET <= _n; _i += MMSIMD_AVX2_I16_OFFSET)
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_div_epi16(va, vb);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}
#endif

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i32_add(
    const int32_t* _a, const int32_t* _b, int32_t* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_I32_OFFSET <= _n; _i += MMSIMD_AVX2_I32_OFFSET)
    {
        __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
        __m256i vb = _mm256_loadu_si256((__m256i*) & _b[_i]);

        __m256i vr = _mm256_add_epi32(va, vb);

        _mm256_storeu_si256((__m256i*) & _c[_i], vr);
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i32_add_scalar(
    const int32_t* _a, int32_t _b, int32_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_I32_OFFSET + _i)
    {
        __m256i vb = _mm256_set1_epi32(_b);
        for (; _i + MMSIMD_AVX2_I32_OFFSET <= _n; _i += MMSIMD_AVX2_I32_OFFSET)
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_add_epi32(va, vb);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i32_sub(
    const int32_t* _a, const int32_t* _b, int32_t* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_I32_OFFSET <= _n; _i += MMSIMD_AVX2_I32_OFFSET)
    {
        __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
        __m256i vb = _mm256_loadu_si256((__m256i*) & _b[_i]);

        __m256i vr = _mm256_sub_epi32(va, vb);

        _mm256_storeu_si256((__m256i*) & _c[_i], vr);
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i32_sub_scalar(
    const int32_t* _a, int32_t _b, int32_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_I32_OFFSET + _i)
    {
        __m256i vb = _mm256_set1_epi32(_b);
        for (; _i + MMSIMD_AVX2_I32_OFFSET <= _n; _i += MMSIMD_AVX2_I32_OFFSET)
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_sub_epi32(va, vb);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}

//MG_CAPI_INLINE mmint_t __mmsimd_avx2_i32_mul(
//    const int32_t* _a, const int32_t* _b, int32_t* _c, mmint_t _n)
//{
//    mmint_t i = 0;
//    for (; i + MMSIMD_AVX2_I32_OFFSET <= _n; i += MMSIMD_AVX2_I32_OFFSET)
//    {
//        __m256i va = _mm256_loadu_si256((__m256i*) & _a[i]);
//        __m256i vb = _mm256_loadu_si256((__m256i*) & _b[i]);
//
//        __m256i vr = _mm256_mul_epi32(va, vb);
//
//        _mm256_storeu_si256((__m256i*) & _c[i], vr);
//    }
//    return i;
//}
//
//MG_CAPI_INLINE mmint_t __mmsimd_avx2_i32_mul_scalar(
//    const int32_t* _a, int32_t _b, int32_t* _c, mmint_t _n)
//{
//    mmint_t i = 0;
//    if (_n >= MMSIMD_AVX2_I32_OFFSET)
//    {
//        __m256i vb = _mm256_set1_epi32(_b);
//        for (; i + MMSIMD_AVX2_I32_OFFSET <= _n; i += MMSIMD_AVX2_I32_OFFSET)
//        {
//            __m256i va = _mm256_loadu_si256((__m256i*) & _a[i]);
//            __m256i vr = _mm256_mul_epi32(va, vb);
//
//            _mm256_storeu_si256((__m256i*) & _c[i], vr);
//        }
//    }
//    return i;
//}

#if MG_COMP__MSVC_AVAIL
MG_CAPI_INLINE mmint_t __mmsimd_avx2_i32_div(
    const int32_t* _a, const int32_t* _b, int32_t* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_I32_OFFSET <= _n; _i += MMSIMD_AVX2_I32_OFFSET)
    {
        __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
        __m256i vb = _mm256_loadu_si256((__m256i*) & _b[_i]);

        __m256i vr = _mm256_div_epi32(va, vb);

        _mm256_storeu_si256((__m256i*) & _c[_i], vr);
    }
    return _i;
}
#endif

#if MG_COMP__MSVC_AVAIL
MG_CAPI_INLINE mmint_t __mmsimd_avx2_i32_div_scalar(
    const int32_t* _a, int32_t _b, int32_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_I32_OFFSET + _i)
    {
        __m256i vb = _mm256_set1_epi32(_b);
        for (; _i + MMSIMD_AVX2_I32_OFFSET <= _n; _i += MMSIMD_AVX2_I32_OFFSET)
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_div_epi32(va, vb);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}
#endif

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i64_add(
    const int64_t* _a, const int64_t* _b, int64_t* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_I64_OFFSET <= _n; _i += MMSIMD_AVX2_I64_OFFSET)
    {
        __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
        __m256i vb = _mm256_loadu_si256((__m256i*) & _b[_i]);

        __m256i vr = _mm256_add_epi64(va, vb);

        _mm256_storeu_si256((__m256i*) & _c[_i], vr);
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i64_add_scalar(
    const int64_t* _a, int64_t _b, int64_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_I64_OFFSET + _i)
    {
        __m256i vb = _mm256_set1_epi64x(_b);
        for (; _i + MMSIMD_AVX2_I64_OFFSET <= _n; _i += MMSIMD_AVX2_I64_OFFSET)
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_add_epi64(va, vb);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i64_sub(
    const int64_t* _a, const int64_t* _b, int64_t* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_I64_OFFSET <= _n; _i += MMSIMD_AVX2_I64_OFFSET)
    {
        __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
        __m256i vb = _mm256_loadu_si256((__m256i*) & _b[_i]);

        __m256i vr = _mm256_sub_epi64(va, vb);

        _mm256_storeu_si256((__m256i*) & _c[_i], vr);
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i64_sub_scalar(
    const int64_t* _a, int64_t _b, int64_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_I64_OFFSET + _i)
    {
        __m256i vb = _mm256_set1_epi64x(_b);
        for (; _i + MMSIMD_AVX2_I64_OFFSET <= _n; _i += MMSIMD_AVX2_I64_OFFSET)
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_sub_epi64(va, vb);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}

#if MG_COMP__MSVC_AVAIL
MG_CAPI_INLINE mmint_t __mmsimd_avx2_i64_div(
    const int64_t* _a, const int64_t* _b, int64_t* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_I64_OFFSET <= _n; _i += MMSIMD_AVX2_I64_OFFSET)
    {
        __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
        __m256i vb = _mm256_loadu_si256((__m256i*) & _b[_i]);

        __m256i vr = _mm256_div_epi64(va, vb);

        _mm256_storeu_si256((__m256i*) & _c[_i], vr);
    }
    return _i;
}
#endif

#if MG_COMP__MSVC_AVAIL
MG_CAPI_INLINE mmint_t __mmsimd_avx2_i64_div_scalar(
    const int64_t* _a, int64_t _b, int64_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_I64_OFFSET + _i)
    {
        __m256i vb = _mm256_set1_epi64x(_b);
        for (; _i + MMSIMD_AVX2_I64_OFFSET <= _n; _i += MMSIMD_AVX2_I64_OFFSET)
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_div_epi64(va, vb);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}
#endif

#if MG_COMP__MSVC_AVAIL 
MG_CAPI_INLINE mmint_t __mmsimd_avx2_u8_div(
    const uint8_t* _a, const uint8_t* _b, uint8_t* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + (mmint_t)sizeof(__m256i) <= _n; _i += (mmint_t)sizeof(__m256i))
    {
        __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
        __m256i vb = _mm256_loadu_si256((__m256i*) & _b[_i]);

        __m256i vr = _mm256_div_epu8(va, vb);

        _mm256_storeu_si256((__m256i*) & _c[_i], vr);
    }
    return _i;
}
#endif

#if MG_COMP__MSVC_AVAIL
MG_CAPI_INLINE mmint_t __mmsimd_avx2_u8_div_scalar(
    const uint8_t* _a, uint8_t _b, uint8_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= (mmint_t)sizeof(__m256i) + _i)
    {
        __m256i vb = _mm256_set1_epi8(_b);
        for (; _i + (mmint_t)sizeof(__m256i) <= _n; _i += (mmint_t)sizeof(__m256i))
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_div_epu8(va, vb);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}
#endif

#if MG_COMP__MSVC_AVAIL
MG_CAPI_INLINE mmint_t __mmsimd_avx2_u16_div(
    const uint16_t* _a, const uint16_t* _b, uint16_t* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_U16_OFFSET <= _n; _i += MMSIMD_AVX2_U16_OFFSET)
    {
        __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
        __m256i vb = _mm256_loadu_si256((__m256i*) & _b[_i]);

        __m256i vr = _mm256_div_epu16(va, vb);

        _mm256_storeu_si256((__m256i*) & _c[_i], vr);
    }
    return _i;
}
#endif

#if MG_COMP__MSVC_AVAIL
MG_CAPI_INLINE mmint_t __mmsimd_avx2_u16_div_scalar(
    const uint16_t* _a, uint16_t _b, uint16_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_U16_OFFSET + _i)
    {
        __m256i vb = _mm256_set1_epi16(_b);
        for (; _i + MMSIMD_AVX2_U16_OFFSET <= _n; _i += MMSIMD_AVX2_U16_OFFSET)
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_div_epu16(va, vb);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}
#endif

//MG_CAPI_INLINE mmint_t __mmsimd_avx2_u32_mul(
//    const uint32_t* _a, const uint32_t* _b, uint32_t* _c, mmint_t _n)
//{
//    mmint_t i = 0;
//    for (; i + MMSIMD_AVX2_U32_OFFSET <= _n; i += MMSIMD_AVX2_U32_OFFSET)
//    {
//        __m256i va = _mm256_loadu_si256((__m256i*) & _a[i]);
//        __m256i vb = _mm256_loadu_si256((__m256i*) & _b[i]);
//
//        __m256i vr = _mm256_mul_epu32(va, vb);
//
//        _mm256_storeu_si256((__m256i*) & _c[i], vr);
//    }
//    return i;
//}
//
//MG_CAPI_INLINE mmint_t __mmsimd_avx2_u32_mul_scalar(
//    const uint32_t* _a, uint32_t _b, uint32_t* _c, mmint_t _n)
//{
//    mmint_t i = 0;
//    if (_n >= MMSIMD_AVX2_U32_OFFSET)
//    {
//        __m256i vb = _mm256_set1_epi32(_b);
//        for (; i + MMSIMD_AVX2_U32_OFFSET <= _n; i += MMSIMD_AVX2_U32_OFFSET)
//        {
//            __m256i va = _mm256_loadu_si256((__m256i*) & _a[i]);
//            __m256i vr = _mm256_mul_epu32(va, vb);
//
//            _mm256_storeu_si256((__m256i*) & _c[i], vr);
//        }
//    }
//    return i;
//}

#if MG_COMP__MSVC_AVAIL
MG_CAPI_INLINE mmint_t __mmsimd_avx2_u32_div(
    const uint32_t* _a, const uint32_t* _b, uint32_t* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_U32_OFFSET <= _n; _i += MMSIMD_AVX2_U32_OFFSET)
    {
        __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
        __m256i vb = _mm256_loadu_si256((__m256i*) & _b[_i]);

        __m256i vr = _mm256_div_epu32(va, vb);

        _mm256_storeu_si256((__m256i*) & _c[_i], vr);
    }
    return _i;
}
#endif

#if MG_COMP__MSVC_AVAIL
MG_CAPI_INLINE mmint_t __mmsimd_avx2_u32_div_scalar(
    const uint32_t* _a, uint32_t _b, uint32_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_U32_OFFSET + _i)
    {
        __m256i vb = _mm256_set1_epi32(_b);
        for (; _i + MMSIMD_AVX2_U32_OFFSET <= _n; _i += MMSIMD_AVX2_U32_OFFSET)
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_div_epu32(va, vb);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}
#endif

#if MG_COMP__MSVC_AVAIL
MG_CAPI_INLINE mmint_t __mmsimd_avx2_u64_div(
    const uint64_t* _a, const uint64_t* _b, uint64_t* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_U64_OFFSET <= _n; _i += MMSIMD_AVX2_U64_OFFSET)
    {
        __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
        __m256i vb = _mm256_loadu_si256((__m256i*) & _b[_i]);

        __m256i vr = _mm256_div_epu64(va, vb);

        _mm256_storeu_si256((__m256i*) & _c[_i], vr);
    }
    return _i;
}
#endif

#if MG_COMP__MSVC_AVAIL
MG_CAPI_INLINE mmint_t __mmsimd_avx2_u64_div_scalar(
    const uint64_t* _a, uint64_t _b, uint64_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_U64_OFFSET + _i)
    {
        __m256i vb = _mm256_set1_epi64x(_b);
        for (; _i + MMSIMD_AVX2_U64_OFFSET <= _n; _i += MMSIMD_AVX2_U64_OFFSET)
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_div_epu64(va, vb);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}
#endif

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_f32_add(
    const float* _a, const float* _b, float* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_F32_OFFSET <= _n; _i += MMSIMD_AVX2_F32_OFFSET)
    {
        __m256 va = _mm256_loadu_ps(& _a[_i]);
        __m256 vb = _mm256_loadu_ps(& _b[_i]);

        __m256 vr = _mm256_add_ps(va, vb);

        _mm256_storeu_ps(& _c[_i], vr);
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_f32_add_scalar(
    const float* _a, float _b, float* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_F32_OFFSET + _i)
    {
        __m256 vb = _mm256_set1_ps(_b);
        for (; _i + MMSIMD_AVX2_F32_OFFSET <= _n; _i += MMSIMD_AVX2_F32_OFFSET)
        {
            __m256 va = _mm256_loadu_ps(& _a[_i]);
            __m256 vr = _mm256_add_ps(va, vb);

            _mm256_storeu_ps(& _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_f32_sub(
    const float* _a, const float* _b, float* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_F32_OFFSET <= _n; _i += MMSIMD_AVX2_F32_OFFSET)
    {
        __m256 va = _mm256_loadu_ps(& _a[_i]);
        __m256 vb = _mm256_loadu_ps(& _b[_i]);

        __m256 vr = _mm256_sub_ps(va, vb);

        _mm256_storeu_ps(& _c[_i], vr);
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_f32_sub_scalar(
    const float* _a, float _b, float* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_F32_OFFSET + _i)
    {
        __m256 vb = _mm256_set1_ps(_b);
        for (; _i + MMSIMD_AVX2_F32_OFFSET <= _n; _i += MMSIMD_AVX2_F32_OFFSET)
        {
            __m256 va = _mm256_loadu_ps(& _a[_i]);
            __m256 vr = _mm256_sub_ps(va, vb);

            _mm256_storeu_ps(& _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_f32_mul(
    const float* _a, const float* _b, float* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_F32_OFFSET <= _n; _i += MMSIMD_AVX2_F32_OFFSET)
    {
        __m256 va = _mm256_loadu_ps(& _a[_i]);
        __m256 vb = _mm256_loadu_ps(& _b[_i]);

        __m256 vr = _mm256_mul_ps(va, vb);

        _mm256_storeu_ps(& _c[_i], vr);
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_f32_mul_scalar(
    const float* _a, float _b, float* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_F32_OFFSET + _i)
    {
        __m256 vb = _mm256_set1_ps(_b);
        for (; _i + MMSIMD_AVX2_F32_OFFSET <= _n; _i += MMSIMD_AVX2_F32_OFFSET)
        {
            __m256 va = _mm256_loadu_ps(& _a[_i]);
            __m256 vr = _mm256_mul_ps(va, vb);

            _mm256_storeu_ps(& _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_f32_div(
    const float* _a, const float* _b, float* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_F32_OFFSET <= _n; _i += MMSIMD_AVX2_F32_OFFSET)
    {
        __m256 va = _mm256_loadu_ps(& _a[_i]);
        __m256 vb = _mm256_loadu_ps(& _b[_i]);

        __m256 vr = _mm256_div_ps(va, vb);

        _mm256_storeu_ps(& _c[_i], vr);
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_f32_div_scalar(
    const float* _a, float _b, float* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_F32_OFFSET + _i)
    {
        __m256 vb = _mm256_set1_ps(_b);
        for (; _i + MMSIMD_AVX2_F32_OFFSET <= _n; _i += MMSIMD_AVX2_F32_OFFSET)
        {
            __m256 va = _mm256_loadu_ps(& _a[_i]);
            __m256 vr = _mm256_div_ps(va, vb);

            _mm256_storeu_ps(& _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_f64_add(
    const double* _a, const double* _b, double* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_F64_OFFSET <= _n; _i += MMSIMD_AVX2_F64_OFFSET)
    {
        __m256d va = _mm256_loadu_pd(& _a[_i]);
        __m256d vb = _mm256_loadu_pd(& _b[_i]);

        __m256d vr = _mm256_add_pd(va, vb);

        _mm256_storeu_pd(& _c[_i], vr);
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_f64_add_scalar(
    const double* _a, double _b, double* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_F64_OFFSET + _i)
    {
        __m256d vb = _mm256_set1_pd(_b);
        for (; _i + MMSIMD_AVX2_F64_OFFSET <= _n; _i += MMSIMD_AVX2_F64_OFFSET)
        {
            __m256d va = _mm256_loadu_pd(& _a[_i]);
            __m256d vr = _mm256_add_pd(va, vb);

            _mm256_storeu_pd(& _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_f64_sub(
    const double* _a, const double* _b, double* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_F64_OFFSET <= _n; _i += MMSIMD_AVX2_F64_OFFSET)
    {
        __m256d va = _mm256_loadu_pd(& _a[_i]);
        __m256d vb = _mm256_loadu_pd(& _b[_i]);

        __m256d vr = _mm256_sub_pd(va, vb);

        _mm256_storeu_pd(& _c[_i], vr);
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_f64_sub_scalar(
    const double* _a, double _b, double* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_F64_OFFSET + _i)
    {
        __m256d vb = _mm256_set1_pd(_b);
        for (; _i + MMSIMD_AVX2_F64_OFFSET <= _n; _i += MMSIMD_AVX2_F64_OFFSET)
        {
            __m256d va = _mm256_loadu_pd(& _a[_i]);
            __m256d vr = _mm256_sub_pd(va, vb);

            _mm256_storeu_pd(& _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_f64_mul(
    const double* _a, const double* _b, double* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_F64_OFFSET <= _n; _i += MMSIMD_AVX2_F64_OFFSET)
    {
        __m256d va = _mm256_loadu_pd(& _a[_i]);
        __m256d vb = _mm256_loadu_pd(& _b[_i]);

        __m256d vr = _mm256_mul_pd(va, vb);

        _mm256_storeu_pd(& _c[_i], vr);
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_f64_mul_scalar(
    const double* _a, double _b, double* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_F64_OFFSET + _i)
    {
        __m256d vb = _mm256_set1_pd(_b);
        for (; _i + MMSIMD_AVX2_F64_OFFSET <= _n; _i += MMSIMD_AVX2_F64_OFFSET)
        {
            __m256d va = _mm256_loadu_pd(& _a[_i]);
            __m256d vr = _mm256_mul_pd(va, vb);

            _mm256_storeu_pd(& _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_f64_div(
    const double* _a, const double* _b, double* _c, mmint_t _i, mmint_t _n)
{
    for (; _i + MMSIMD_AVX2_F64_OFFSET <= _n; _i += MMSIMD_AVX2_F64_OFFSET)
    {
        __m256d va = _mm256_loadu_pd(& _a[_i]);
        __m256d vb = _mm256_loadu_pd(& _b[_i]);

        __m256d vr = _mm256_div_pd(va, vb);

        _mm256_storeu_pd(& _c[_i], vr);
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_f64_div_scalar(
    const double* _a, double _b, double* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_F64_OFFSET + _i)
    {
        __m256d vb = _mm256_set1_pd(_b);
        for (; _i + MMSIMD_AVX2_F64_OFFSET <= _n; _i += MMSIMD_AVX2_F64_OFFSET)
        {
            __m256d va = _mm256_loadu_pd(& _a[_i]);
            __m256d vr = _mm256_div_pd(va, vb);

            _mm256_storeu_pd(& _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i8_clamp(
    const int8_t* _a, int8_t _min, int8_t _max, int8_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= (mmint_t)sizeof(__m256i) + _i)
    {
        __m256i vmin = _mm256_set1_epi8(_min);
        __m256i vmax = _mm256_set1_epi8(_max);
        for (; _i + (mmint_t)sizeof(__m256i) <= _n; _i += (mmint_t)sizeof(__m256i))
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_min_epi8(_mm256_max_epi8(va, vmin), vmax);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_u8_clamp(
    const uint8_t* _a, uint8_t _min, uint8_t _max, uint8_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= (mmint_t)sizeof(__m256i) + _i)
    {
        __m256i vmin = _mm256_set1_epi8(_min);
        __m256i vmax = _mm256_set1_epi8(_max);
        for (; _i + (mmint_t)sizeof(__m256i) <= _n; _i += (mmint_t)sizeof(__m256i))
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_min_epu8(_mm256_max_epu8(va, vmin), vmax);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i16_clamp(
    const int16_t* _a, int16_t _min, int16_t _max, int16_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_I16_OFFSET + _i)
    {
        __m256i vmin = _mm256_set1_epi16(_min);
        __m256i vmax = _mm256_set1_epi16(_max);
        for (; _i + MMSIMD_AVX2_I16_OFFSET <= _n; _i += MMSIMD_AVX2_I16_OFFSET)
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_min_epi16(_mm256_max_epi16(va, vmin), vmax);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_u16_clamp(
    const uint16_t* _a, uint16_t _min, uint16_t _max, uint16_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_U16_OFFSET + _i)
    {
        __m256i vmin = _mm256_set1_epi16(_min);
        __m256i vmax = _mm256_set1_epi16(_max);
        for (; _i + MMSIMD_AVX2_U16_OFFSET <= _n; _i += MMSIMD_AVX2_U16_OFFSET)
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_min_epu16(_mm256_max_epu16(va, vmin), vmax);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i32_clamp(
    const int32_t* _a, int32_t _min, int32_t _max, int32_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_I32_OFFSET + _i)
    {
        __m256i vmin = _mm256_set1_epi32(_min);
        __m256i vmax = _mm256_set1_epi32(_max);
        for (; _i + MMSIMD_AVX2_I32_OFFSET <= _n; _i += MMSIMD_AVX2_I32_OFFSET)
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_min_epi32(_mm256_max_epi32(va, vmin), vmax);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_u32_clamp(
    const uint32_t* _a, uint32_t _min, uint32_t _max, uint32_t* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_U32_OFFSET + _i)
    {
        __m256i vmin = _mm256_set1_epi32(_min);
        __m256i vmax = _mm256_set1_epi32(_max);
        for (; _i + MMSIMD_AVX2_U32_OFFSET <= _n; _i += MMSIMD_AVX2_U32_OFFSET)
        {
            __m256i va = _mm256_loadu_si256((__m256i*) & _a[_i]);
            __m256i vr = _mm256_min_epu32(_mm256_max_epu32(va, vmin), vmax);

            _mm256_storeu_si256((__m256i*) & _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_f32_clamp(
    const float* _a, float _min, float _max, float* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_F32_OFFSET + _i)
    {
        __m256 vmin = _mm256_set1_ps(_min);
        __m256 vmax = _mm256_set1_ps(_max);
        for (; _i + MMSIMD_AVX2_F32_OFFSET <= _n; _i += MMSIMD_AVX2_F32_OFFSET)
        {
            __m256 va = _mm256_loadu_ps(& _a[_i]);
            __m256 vr = _mm256_min_ps(_mm256_max_ps(va, vmin), vmax);

            _mm256_storeu_ps(& _c[_i], vr);
        }
    }
    return _i;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_f64_clamp(
    const double* _a, double _min, double _max, double* _c, mmint_t _i, mmint_t _n)
{
    if (_n >= MMSIMD_AVX2_F64_OFFSET + _i)
    {
        __m256d vmin = _mm256_set1_pd(_min);
        __m256d vmax = _mm256_set1_pd(_max);
        for (; _i + MMSIMD_AVX2_F64_OFFSET <= _n; _i += MMSIMD_AVX2_F64_OFFSET)
        {
            __m256d va = _mm256_loadu_pd(& _a[_i]);
            __m256d vr = _mm256_min_pd(_mm256_max_pd(va, vmin), vmax);

            _mm256_storeu_pd(& _c[_i], vr);
        }
    }
    return _i;
}

void mmsimd_avx2_i8_add(const int8_t* _a, const int8_t* _b, int8_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i8_add(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] + _b[i];
}

void mmsimd_avx2_i8_add_scalar(const int8_t* _a, int8_t _b, int8_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i8_add_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] + _b;
}

void mmsimd_avx2_i8_sub(const int8_t* _a, const int8_t* _b, int8_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i8_sub(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] - _b[i];
}

void mmsimd_avx2_i8_sub_scalar(const int8_t* _a, int8_t _b, int8_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i8_sub_scalar(_a, _b, _c, 0, _n);
    
    for (; i < _n; ++i)
        _c[i] = _a[i] - _b;
}

#if MG_COMP__MSVC_AVAIL
void mmsimd_avx2_i8_div(const int8_t* _a, const int8_t* _b, int8_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i8_div(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b[i];
}
#endif

#if MG_COMP__MSVC_AVAIL
void mmsimd_avx2_i8_div_scalar(const int8_t* _a, int8_t _b, int8_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i8_div_scalar(_a, _b, _c, 0, _n);
    
    for (; i < _n; ++i)
        _c[i] = _a[i] / _b;
}
#endif

void mmsimd_avx2_u8_add(const uint8_t* _a, const uint8_t* _b, uint8_t* _c, mmint_t _n)
{
    mmsimd_avx2_i8_add((const int8_t*)_a, (const int8_t*)_b, (int8_t*)_c, _n);
}

void mmsimd_avx2_u8_add_scalar(const uint8_t* _a, uint8_t _b, uint8_t* _c, mmint_t _n)
{
    mmsimd_avx2_i8_add_scalar((const int8_t*)_a, (int8_t)_b, (int8_t*)_c, _n);
}

void mmsimd_avx2_u8_sub(const uint8_t* _a, const uint8_t* _b, uint8_t* _c, mmint_t _n)
{
    mmsimd_avx2_i8_sub((const int8_t*)_a, (const int8_t*)_b, (int8_t*)_c, _n);
}

void mmsimd_avx2_u8_sub_scalar(const uint8_t* _a, uint8_t _b, uint8_t* _c, mmint_t _n)
{
    mmsimd_avx2_i8_sub_scalar((const int8_t*)_a, (int8_t)_b, (int8_t*)_c, _n);
}

#if MG_COMP__MSVC_AVAIL
void mmsimd_avx2_u8_div(const uint8_t* _a, const uint8_t* _b, uint8_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_u8_div(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b[i];
}
#endif

#if MG_COMP__MSVC_AVAIL
void mmsimd_avx2_u8_div_scalar(const uint8_t* _a, uint8_t _b, uint8_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_u8_div_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b;
}
#endif

void mmsimd_avx2_i16_add(const int16_t* _a, const int16_t* _b, int16_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i16_add(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] + _b[i];

}

void mmsimd_avx2_i16_add_scalar(const int16_t* _a, int16_t _b, int16_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i16_add_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] + _b;
}

void mmsimd_avx2_i16_sub(const int16_t* _a, const int16_t* _b, int16_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i16_sub(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] - _b[i];
}

void mmsimd_avx2_i16_sub_scalar(const int16_t* _a, int16_t _b, int16_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i16_sub_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] - _b;
}

#if MG_COMP__MSVC_AVAIL
void mmsimd_avx2_i16_div(const int16_t* _a, const int16_t* _b, int16_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i16_div(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b[i];
}
#endif

#if MG_COMP__MSVC_AVAIL
void mmsimd_avx2_i16_div_scalar(const int16_t* _a, int16_t _b, int16_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i16_div_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b;
}
#endif

void mmsimd_avx2_u16_add(const uint16_t* _a, const uint16_t* _b, uint16_t* _c, mmint_t _n)
{
    mmsimd_avx2_i16_add((const int16_t*)_a, (const int16_t*)_b, (int16_t*)_c, _n);
}

void mmsimd_avx2_u16_add_scalar(const uint16_t* _a, uint16_t _b, uint16_t* _c, mmint_t _n)
{
    mmsimd_avx2_i16_add_scalar((const int16_t*)_a, (int16_t)_b, (int16_t*)_c, _n);
}

void mmsimd_avx2_u16_sub(const uint16_t* _a, const uint16_t* _b, uint16_t* _c, mmint_t _n)
{
    mmsimd_avx2_i16_sub((const int16_t*)_a, (const int16_t*)_b, (int16_t*)_c, _n);
}

void mmsimd_avx2_u16_sub_scalar(const uint16_t* _a, uint16_t _b, uint16_t* _c, mmint_t _n)
{
    mmsimd_avx2_i16_sub_scalar((const int16_t*)_a, (int16_t)_b, (int16_t*)_c, _n);
}

#if MG_COMP__MSVC_AVAIL
void mmsimd_avx2_u16_div(const uint16_t* _a, const uint16_t* _b, uint16_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_u16_div(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b[i];
}
#endif

#if MG_COMP__MSVC_AVAIL
void mmsimd_avx2_u16_div_scalar(const uint16_t* _a, uint16_t _b, uint16_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_u16_div_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b;
}
#endif

void mmsimd_avx2_i32_add(const int32_t* _a, const int32_t* _b, int32_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i32_add(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] + _b[i];
}

void mmsimd_avx2_i32_add_scalar(const int32_t* _a, int32_t _b, int32_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i32_add_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] + _b;
}

void mmsimd_avx2_i32_sub(const int32_t* _a, const int32_t* _b, int32_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i32_sub(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] - _b[i];
}

void mmsimd_avx2_i32_sub_scalar(const int32_t* _a, int32_t _b, int32_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i32_sub_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] - _b;
}

//void mmsimd_avx2_i32_mul(const int32_t* _a, const int32_t* _b, int32_t* _c, mmint_t _n)
//{
//    mmint_t i = __mmsimd_avx2_i32_mul(_a, _b, _c, _n);
//
//    for (; i < _n; ++i)
//        _c[i] = _a[i] * _b[i];
//}
//
//void mmsimd_avx2_i32_mul_scalar(const int32_t* _a, int32_t _b, int32_t* _c, mmint_t _n)
//{
//    mmint_t i = __mmsimd_avx2_i32_mul_scalar(_a, _b, _c, _n);
//
//    for (; i < _n; ++i)
//        _c[i] = _a[i] * _b;
//}

#if MG_COMP__MSVC_AVAIL
void mmsimd_avx2_i32_div(const int32_t* _a, const int32_t* _b, int32_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i32_div(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b[i];
}
#endif

#if MG_COMP__MSVC_AVAIL
void mmsimd_avx2_i32_div_scalar(const int32_t* _a, int32_t _b, int32_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i32_div_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b;
}
#endif

void mmsimd_avx2_u32_add(const uint32_t* _a, const uint32_t* _b, uint32_t* _c, mmint_t _n)
{
    mmsimd_avx2_i32_add((const int32_t*)_a, (const int32_t*)_b, (int32_t*)_c, _n);
}

void mmsimd_avx2_u32_add_scalar(const uint32_t* _a, uint32_t _b, uint32_t* _c, mmint_t _n)
{
    mmsimd_avx2_i32_add_scalar((const int32_t*)_a, (int32_t)_b, (int32_t*)_c, _n);
}

void mmsimd_avx2_u32_sub(const uint32_t* _a, const uint32_t* _b, uint32_t* _c, mmint_t _n)
{
    mmsimd_avx2_i32_sub((const int32_t*)_a, (const int32_t*)_b, (int32_t*)_c, _n);
}

void mmsimd_avx2_u32_sub_scalar(const uint32_t* _a, uint32_t _b, uint32_t* _c, mmint_t _n)
{
    mmsimd_avx2_i32_sub_scalar((const int32_t*)_a, (int32_t)_b, (int32_t*)_c, _n);
}

//void mmsimd_avx2_u32_mul(const uint32_t* _a, const uint32_t* _b, uint32_t* _c, mmint_t _n)
//{
//    mmint_t i = __mmsimd_avx2_u32_mul(_a, _b, _c, _n);
//
//    for (; i < _n; ++i)
//        _c[i] = _a[i] * _b[i];
//}
//
//void mmsimd_avx2_u32_mul_scalar(const uint32_t* _a, uint32_t _b, uint32_t* _c, mmint_t _n)
//{
//    mmint_t i = __mmsimd_avx2_u32_mul_scalar(_a, _b, _c, _n);
//
//    for (; i < _n; ++i)
//        _c[i] = _a[i] * _b;
//}

#if MG_COMP__MSVC_AVAIL
void mmsimd_avx2_u32_div(const uint32_t* _a, const uint32_t* _b, uint32_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_u32_div(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b[i];
}
#endif

#if MG_COMP__MSVC_AVAIL
void mmsimd_avx2_u32_div_scalar(const uint32_t* _a, uint32_t _b, uint32_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_u32_div_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b;
}
#endif

void mmsimd_avx2_i64_add(const int64_t* _a, const int64_t* _b, int64_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i64_add(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] + _b[i];
}

void mmsimd_avx2_i64_add_scalar(const int64_t* _a, int64_t _b, int64_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i64_add_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] + _b;
}

void mmsimd_avx2_i64_sub(const int64_t* _a, const int64_t* _b, int64_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i64_sub(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] - _b[i];
}

void mmsimd_avx2_i64_sub_scalar(const int64_t* _a, int64_t _b, int64_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i64_sub_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] - _b;
}

#if MG_COMP__MSVC_AVAIL
void mmsimd_avx2_i64_div(const int64_t* _a, const int64_t* _b, int64_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i64_div(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b[i];
}
#endif

#if MG_COMP__MSVC_AVAIL
void mmsimd_avx2_i64_div_scalar(const int64_t* _a, int64_t _b, int64_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i64_div_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b;
}
#endif

void mmsimd_avx2_u64_add(const uint64_t* _a, const uint64_t* _b, uint64_t* _c, mmint_t _n)
{
    mmsimd_avx2_i64_add((const int64_t*)_a, (const int64_t*)_b, (int64_t*)_c, _n);
}

void mmsimd_avx2_u64_add_scalar(const uint64_t* _a, uint64_t _b, uint64_t* _c, mmint_t _n)
{
    mmsimd_avx2_i64_add_scalar((const int64_t*)_a, (int64_t)_b, (int64_t*)_c, _n);
}

void mmsimd_avx2_u64_sub(const uint64_t* _a, const uint64_t* _b, uint64_t* _c, mmint_t _n)
{
    mmsimd_avx2_i64_sub((const int64_t*)_a, (const int64_t*)_b, (int64_t*)_c, _n);
}

void mmsimd_avx2_u64_sub_scalar(const uint64_t* _a, uint64_t _b, uint64_t* _c, mmint_t _n)
{
    mmsimd_avx2_i64_sub_scalar((const int64_t*)_a, (int64_t)_b, (int64_t*)_c, _n);
}

#if MG_COMP__MSVC_AVAIL
void mmsimd_avx2_u64_div(const uint64_t* _a, const uint64_t* _b, uint64_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_u64_div(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b[i];
}
#endif

#if MG_COMP__MSVC_AVAIL
void mmsimd_avx2_u64_div_scalar(const uint64_t* _a, uint64_t _b, uint64_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_u64_div_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b;
}
#endif

void mmsimd_avx2_f32_add(const float* _a, const float* _b, float* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_f32_add(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] + _b[i];
}

void mmsimd_avx2_f32_add_scalar(const float* _a, float _b, float* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_f32_add_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] + _b;
}

void mmsimd_avx2_f32_sub(const float* _a, const float* _b, float* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_f32_sub(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] - _b[i];
}

void mmsimd_avx2_f32_sub_scalar(const float* _a, float _b, float* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_f32_sub_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] - _b;
}

void mmsimd_avx2_f32_mul(const float* _a, const float* _b, float* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_f32_mul(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] * _b[i];
}

void mmsimd_avx2_f32_mul_scalar(const float* _a, float _b, float* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_f32_mul_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] * _b;
}

void mmsimd_avx2_f32_div(const float* _a, const float* _b, float* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_f32_div(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b[i];
}

void mmsimd_avx2_f32_div_scalar(const float* _a, float _b, float* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_f32_div_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b;
}

void mmsimd_avx2_f64_add(const double* _a, const double* _b, double* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_f64_add(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] + _b[i];
}

void mmsimd_avx2_f64_add_scalar(const double* _a, double _b, double* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_f64_add_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] + _b;
}

void mmsimd_avx2_f64_sub(const double* _a, const double* _b, double* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_f64_sub(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] - _b[i];
}

void mmsimd_avx2_f64_sub_scalar(const double* _a, double _b, double* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_f64_sub_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] - _b;
}

void mmsimd_avx2_f64_mul(const double* _a, const double* _b, double* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_f64_mul(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] * _b[i];
}

void mmsimd_avx2_f64_mul_scalar(const double* _a, double _b, double* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_f64_mul_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] * _b;
}

void mmsimd_avx2_f64_div(const double* _a, const double* _b, double* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_f64_div(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b[i];
}

void mmsimd_avx2_f64_div_scalar(const double* _a, double _b, double* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_f64_div_scalar(_a, _b, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = _a[i] / _b;
}

MG_SYM__TARGET_AVX2
mmint_t __mmsimd_avx2_i8_to_i16(const int8_t* _in, int16_t* _out, mmint_t _n)
{
    mmint_t idx = 0;
    for (; idx + (mmint_t)sizeof(__m256i) <= _n; idx += (mmint_t)sizeof(__m256i))
    {
        __m256i vi = _mm256_loadu_si256((__m256i*) & _in[idx]);
        __m128i vi_l = _mm256_extracti128_si256(vi, 0);
        __m128i vi_h = _mm256_extracti128_si256(vi, 1);
        __m256i vo;

        vo = _mm256_cvtepi8_epi16(vi_l);
        _mm256_storeu_si256((__m256i*) & _out[idx], vo);
        vo = _mm256_cvtepi8_epi16(vi_h);
        _mm256_storeu_si256((__m256i*) & _out[idx + 16], vo);
    }

    return idx;
}

void mmsimd_avx2_i8_to_i16(const int8_t* _in, int16_t* _out, mmint_t _n)
{
    mmint_t idx = __mmsimd_avx2_i8_to_i16(_in, _out, _n);

    for (; idx < _n; ++idx)
        _out[idx] = _in[idx];
}

void mmsimd_avx2_i8_to_u16(const int8_t* _in, uint16_t* _out, mmint_t _n)
{
    mmsimd_avx2_i8_to_i16(_in, (int16_t*)_out, _n);
}

//! _mm_loadu_si128 and _mm_srli_si128 is SSE2 instruction
//void mmsimd_sse2_avx2_i8_to_i32(const int8_t* _in, int32_t* _out, mmint_t _n)
//{
//    mmint_t idx = 0;
//    for (; idx + (mmint_t)sizeof(__m128i) <= _n; idx += (mmint_t)sizeof(__m128i))
//    {
//        __m128i vi_l = _mm_loadu_si128((__m128i*)&_in[idx]);
//        __m128i vi_h = _mm_srli_si128(vi_l, 8);
//        __m256i vo;
//
//        vo = _mm256_cvtepi8_epi32(vi_l);
//        _mm256_storeu_si256((__m256i*)&_out[idx], vo);
//
//        vo = _mm256_cvtepi8_epi32(vi_h);
//        _mm256_storeu_si256((__m256i*)&_out[idx + 8], vo);
//    }
//
//    for (; idx < _n; ++idx)
//        _out[idx] = _in[idx];
//}

//void mmsimd_sse2_avx2_i8_to_u32(const int8_t* _in, uint32_t* _out, mmint_t _n)
//{
//    mmsimd_sse2_avx2_i8_to_i32(_in, (int32_t*)_out, _n);
//}

//! _mm_loadu_si128 and _mm_srli_si128 is SSE2 instruction
//void mmsimd_sse2_avx2_i8_to_i64(const int8_t* _in, int64_t* _out, mmint_t _n)
//{
//    mmint_t idx = 0;
//    for (; idx + (mmint_t)sizeof(__m128i) <= _n; idx += (mmint_t)sizeof(__m128i))
//    {
//        __m128i vi_1 = _mm_loadu_si128((__m128i*)&_in[idx]);
//        __m128i vi_2 = _mm_srli_si128(vi_1, 4);
//        __m128i vi_3 = _mm_srli_si128(vi_1, 8);
//        __m128i vi_4 = _mm_srli_si128(vi_1, 12);
//        __m256i vo;
//
//        vo = _mm256_cvtepi8_epi64(vi_1);
//        _mm256_storeu_si256((__m256i*)&_out[idx], vo);
//
//        vo = _mm256_cvtepi8_epi64(vi_2);
//        _mm256_storeu_si256((__m256i*)&_out[idx + 4], vo);
//
//        vo = _mm256_cvtepi8_epi64(vi_3);
//        _mm256_storeu_si256((__m256i*)&_out[idx + 8], vo);
//
//        vo = _mm256_cvtepi8_epi64(vi_4);
//        _mm256_storeu_si256((__m256i*)&_out[idx + 12], vo);
//    }
//
//    for (; idx < _n; ++idx)
//        _out[idx] = _in[idx];
//}
//
//void mmsimd_sse2_avx2_i8_to_u64(const int8_t* _in, uint64_t* _out, mmint_t _n)
//{
//    mmsimd_sse2_avx2_i8_to_i64(_in, (int64_t*)_out, _n);
//}

//! _mm_loadu_si128 and _mm_srli_si128 is SSE2 instruction
//void mmsimd_sse2_avx2_i8_to_f32(const int8_t* _in, float* _out, mmint_t _n)
//{
//    mmint_t idx = 0;
//    for (; idx + (mmint_t)sizeof(__m256) <= _n; idx += (mmint_t)sizeof(__m256))
//    {
//        __m128i vi_l = _mm_loadu_si128((__m128i*) & _in[idx]);
//        __m128i vi_h = _mm_srli_si128(vi_l, 8);
//        __m256 vo;
//
//        vo = _mm256_cvtepi32_ps(_mm256_cvtepi8_epi32(vi_l));
//        _mm256_storeu_ps(&_out[idx], vo);
//
//        vo = _mm256_cvtepi32_ps(_mm256_cvtepi8_epi32(vi_h));
//        _mm256_storeu_ps(&_out[idx + 8], vo);
//    }
//
//    for (; idx < _n; ++idx)
//        _out[idx] = (float)_in[idx];
//}

MG_SYM__TARGET_AVX2
void mmsimd_avx2_i16_fill(int16_t* _out, mmint_t _len, int16_t _val)
{
    mmint_t idx = 0;
    if (_len >= MMSIMD_AVX2_I16_OFFSET)
    {
        __m256i vval = _mm256_set1_epi16(_val);
        for (; idx + MMSIMD_AVX2_I16_OFFSET <= _len; idx += MMSIMD_AVX2_I16_OFFSET)
            _mm256_storeu_si256((__m256i*)&_out[idx], vval);
    }

    for (; idx < _len; ++idx)
        _out[idx] = _val;
}

void mmsimd_avx2_u16_fill(uint16_t* _out, mmint_t _len, uint16_t _val)
{
    mmsimd_avx2_i16_fill((int16_t*)_out, _len, (int16_t)_val);
}

MG_SYM__TARGET_AVX2
void mmsimd_avx2_i32_fill(int32_t* _out, mmint_t _len, int32_t _val)
{
    mmint_t idx = 0;
    if (_len >= MMSIMD_AVX2_I32_OFFSET)
    {
        __m256i vval = _mm256_set1_epi32(_val);
        for (; idx + MMSIMD_AVX2_I32_OFFSET <= _len; idx += MMSIMD_AVX2_I32_OFFSET)
            _mm256_storeu_si256((__m256i*)&_out[idx], vval);
    }

    for (; idx < _len; ++idx)
        _out[idx] = _val;
}

void mmsimd_avx2_u32_fill(uint32_t* _out, mmint_t _len, uint32_t _val)
{
    mmsimd_avx2_i32_fill((int32_t*)_out, _len, (int32_t)_val);
}

MG_SYM__TARGET_AVX2
void mmsimd_avx2_i64_fill(int64_t* _out, mmint_t _len, int64_t _val)
{
    mmint_t idx = 0;
    if (_len >= MMSIMD_AVX2_I64_OFFSET)
    {
        __m256i vval = _mm256_set1_epi64x(_val);
        for (; idx + MMSIMD_AVX2_I64_OFFSET <= _len; idx += MMSIMD_AVX2_I64_OFFSET)
            _mm256_storeu_si256((__m256i*)&_out[idx], vval);
    }

    for (; idx < _len; ++idx)
        _out[idx] = _val;
}

void mmsimd_avx2_u64_fill(uint64_t* _out, mmint_t _len, uint64_t _val)
{
    mmsimd_avx2_i64_fill((int64_t*)_out, _len, (int64_t)_val);
}

MG_SYM__TARGET_AVX2
void mmsimd_avx2_f32_fill(float* _out, mmint_t _len, float _val)
{
    mmint_t idx = 0;
    if (_len >= MMSIMD_AVX2_F32_OFFSET)
    {
        __m256 vval = _mm256_set1_ps(_val);
        for (; idx + MMSIMD_AVX2_F32_OFFSET <= _len; idx += MMSIMD_AVX2_F32_OFFSET)
            _mm256_storeu_ps(&_out[idx], vval);
    }

    for (; idx < _len; ++idx)
        _out[idx] = _val;
}

MG_SYM__TARGET_AVX2
void mmsimd_avx2_f64_fill(double* _out, mmint_t _len, double _val)
{
    mmint_t idx = 0;
    if (_len >= MMSIMD_AVX2_F64_OFFSET)
    {
        __m256d vval = _mm256_set1_pd(_val);
        for (; idx + MMSIMD_AVX2_F64_OFFSET <= _len; idx += MMSIMD_AVX2_F64_OFFSET)
            _mm256_storeu_pd(&_out[idx], vval);
    }

    for (; idx < _len; ++idx)
        _out[idx] = _val;
}

/* Index of the lowest set bit. _mask must be non-zero. */
MG_CAPI_INLINE mmint_t __mmsimd_avx2_ctz32(uint32_t _mask)
{
#if MG_COMP__MSVC_AVAIL
    unsigned long idx = 0;
    _BitScanForward(&idx, (unsigned long)_mask);
    return (mmint_t)idx;
#else
    return (mmint_t)__builtin_ctz(_mask);
#endif
}

/* Index of the highest set bit. _mask must be non-zero.  No BMI1/LZCNT
 * requirement: BSR (via _BitScanReverse) and 31 - __builtin_clz are both
 * baseline x86 available everywhere AVX2 is. */
MG_CAPI_INLINE mmint_t __mmsimd_avx2_msb32(uint32_t _mask)
{
#if MG_COMP__MSVC_AVAIL
    unsigned long idx = 0;
    _BitScanReverse(&idx, (unsigned long)_mask);
    return (mmint_t)idx;
#else
    return (mmint_t)(31 - __builtin_clz((unsigned int)_mask));
#endif
}

MG_SYM__TARGET_AVX2
mmint_t mmsimd_avx2_i8_find(const int8_t* _buf, mmint_t _len, int8_t _val)
{
    mmint_t idx = 0;

    /* last_block is the highest index at which a full 32-byte block still
     * fits inside _len.  Keep it as an inclusive bound in the loop condition,
     * NOT as a post-scan early exit: an idx >= last_block test placed after
     * the scan lets one extra block through (e.g. _len=65, last_block=33
     * scans 0 and 32, then 64 -> reads 31 bytes past the end). */
    if (_len >= (mmint_t)sizeof(__m256i))
    {
        const mmint_t last_block = _len - (mmint_t)sizeof(__m256i);
        const __m256i vval = _mm256_set1_epi8(_val);

        for (; idx <= last_block; idx += (mmint_t)sizeof(__m256i))
        {
            const __m256i vi = _mm256_loadu_si256((const __m256i*)&_buf[idx]);
            const __m256i vm = _mm256_cmpeq_epi8(vi, vval);
            const uint32_t mask = (uint32_t)_mm256_movemask_epi8(vm);

            /* Take the lowest set bit instead of rescanning the block byte by
             * byte: the old loop compared up to 32 times just to locate one
             * hit, which is where most of this function's cost went. */
            if (mask)
                return idx + __mmsimd_avx2_ctz32(mask);
        }
    }

    for (; idx < _len; ++idx) {
        if (_buf[idx] == _val)
            return idx;
    }

    return -1;
}

mmint_t mmsimd_avx2_u8_find(const uint8_t* _buf, mmint_t _len, uint8_t _val)
{
    return mmsimd_avx2_i8_find((const int8_t*)_buf, _len, (int8_t)_val);
}

/* Count complete vectors only. A match is 0xff, so subtracting it adds
 * one to the byte lane. Reduce at most 255 vectors at once to prevent wrap.
 * Both empty and dense blocks take the same path without requiring POPCNT. */
MG_SYM__TARGET_AVX2
static mmint_t mmsimd_avx2_u8_count_blocks(const uint8_t* _buf, mmint_t _blocks, uint8_t _val)
{
    const __m256i key = _mm256_set1_epi8((char)_val);
    const __m256i zero = _mm256_setzero_si256();
    __m256i total = zero;
    while (_blocks > 0) {
        mmint_t n = _blocks < 255 ? _blocks : 255;
        __m256i a = zero, b = zero;
        _blocks -= n;
        for (; n >= 2; n -= 2, _buf += 64) {
            const __m256i x = _mm256_loadu_si256((const __m256i*)_buf);
            const __m256i y = _mm256_loadu_si256((const __m256i*)(_buf + 32));
            a = _mm256_sub_epi8(a, _mm256_cmpeq_epi8(x, key));
            b = _mm256_sub_epi8(b, _mm256_cmpeq_epi8(y, key));
        }
        if (n) {
            const __m256i x = _mm256_loadu_si256((const __m256i*)_buf);
            a = _mm256_sub_epi8(a, _mm256_cmpeq_epi8(x, key));
            _buf += 32;
        }
        total = _mm256_add_epi64(total, _mm256_sad_epu8(_mm256_add_epi8(a, b), zero));
    }

    __m128i sum = _mm_add_epi64(_mm256_castsi256_si128(total), _mm256_extracti128_si256(total, 1));
    sum = _mm_add_epi64(sum, _mm_srli_si128(sum, 8));
#if INTPTR_MAX == INT64_MAX
    return (mmint_t)_mm_cvtsi128_si64(sum);
#else
    return (mmint_t)_mm_cvtsi128_si32(sum);
#endif
}

/* Two-key variant: finds the lowest index where _buf[i] is _v1 or _v2.
 * Both comparisons are fused into one movemask so only a single
 * vector-to-GPR transfer happens per block. */
MG_SYM__TARGET_AVX2
mmint_t mmsimd_avx2_u8_find_dual_val(
    const uint8_t* _buf, mmint_t _len, uint8_t _v1, uint8_t _v2)
{
    mmint_t idx = 0;
    const mmint_t blk = (mmint_t)sizeof(__m256i);

    if (_len >= blk)
    {
        const __m256i vv1 = _mm256_set1_epi8((char)_v1);
        const __m256i vv2 = _mm256_set1_epi8((char)_v2);

        for (; idx + blk <= _len; idx += blk)
        {
            const __m256i vi  = _mm256_loadu_si256((const __m256i*)&_buf[idx]);
            const __m256i m1  = _mm256_cmpeq_epi8(vi, vv1);
            const __m256i m2  = _mm256_cmpeq_epi8(vi, vv2);
            const uint32_t mk = (uint32_t)_mm256_movemask_epi8(_mm256_or_si256(m1, m2));

            if (mk)
                return idx + __mmsimd_avx2_ctz32(mk);
        }
    }

    for (; idx < _len; ++idx)
    {
        if (_buf[idx] == _v1 || _buf[idx] == _v2)
            return idx;
    }

    return -1;
}

MG_SYM__TARGET_AVX2
MG_CAPI_INLINE __m256i mmsimd_avx2_dual_matches(
    const uint8_t* a, const uint8_t* b, __m256i key1, __m256i key2)
{
    const __m256i x = _mm256_loadu_si256((const __m256i*)a);
    const __m256i y = _mm256_loadu_si256((const __m256i*)b);
    return _mm256_and_si256(_mm256_cmpeq_epi8(x, key1), _mm256_cmpeq_epi8(y, key2));
}

/* Dual-position filter: finds the lowest index _i such that
 * _buf[_i + _off1] == _v1  AND  _buf[_i + _off2] == _v2.
 *
 * Both 32-lane comparisons are fused with AND before the movemask, so a block
 * yields candidates already filtered by two needle positions at once.  This
 * is what makes short-needle scanning cheap on low-entropy data: a needle
 * like "ab" over "aaaa..." matches the first byte almost everywhere, but the
 * pair (0, 1) rejects all but the real candidates inside the vector unit.
 *
 * The second load starts _span bytes after the first, so the loop must stop
 * where BOTH loads stay inside _len. */
MG_SYM__TARGET_AVX2
mmint_t mmsimd_avx2_u8_find_dual_pos(
    const uint8_t* _buf, mmint_t _len,
    uint8_t _v1, mmint_t _off1, uint8_t _v2, mmint_t _off2)
{
    const mmint_t blk  = (mmint_t)sizeof(__m256i);
    const mmint_t span = (_off1 > _off2) ? _off1 : _off2;
    mmint_t idx = 0;

    /* Highest start index for which both windows are fully inside _len. */
    const mmint_t last = _len - 1 - span;

    if (last >= 0 && last + 1 >= blk)
    {
        const mmint_t vec_last = last + 1 - blk;   /* last full-vector start */
        const __m256i vv1 = _mm256_set1_epi8((char)_v1);
        const __m256i vv2 = _mm256_set1_epi8((char)_v2);

        /* Most blocks have no candidate. Test two at once, then recover
         * the earliest hit from the lower block before the upper one. */
        for (; idx <= vec_last - blk; idx += 2 * blk)
        {
            const uint8_t* a = _buf + idx + _off1;
            const uint8_t* b = _buf + idx + _off2;
            const __m256i lo = mmsimd_avx2_dual_matches(a, b, vv1, vv2);
            const __m256i hi = mmsimd_avx2_dual_matches(a + blk, b + blk, vv1, vv2);
            const uint32_t any = (uint32_t)_mm256_movemask_epi8(_mm256_or_si256(lo, hi));
            if (any) {
                const uint32_t first = (uint32_t)_mm256_movemask_epi8(lo);
                return first ? idx + __mmsimd_avx2_ctz32(first)
                             : idx + blk + __mmsimd_avx2_ctz32(any);
            }
        }
        if (idx <= vec_last) {
            const __m256i eq = mmsimd_avx2_dual_matches(
                _buf + idx + _off1, _buf + idx + _off2, vv1, vv2);
            const uint32_t mask = (uint32_t)_mm256_movemask_epi8(eq);
            if (mask)
                return idx + __mmsimd_avx2_ctz32(mask);
            idx += blk;
        }
    }

    for (; idx <= last; ++idx)
    {
        if (_buf[idx + _off1] == _v1 && _buf[idx + _off2] == _v2)
            return idx;
    }

    return -1;
}

/* Reverse signed-byte search: scans 32-byte blocks from the end and returns
 * the highest matching index.  This is the canonical implementation;
 * mmsimd_avx2_u8_rfind delegates here. */
MG_SYM__TARGET_AVX2
mmint_t mmsimd_avx2_i8_rfind(const int8_t* _buf, mmint_t _len, int8_t _val)
{
    mmint_t end = _len;
    const mmint_t blk = (mmint_t)sizeof(__m256i);

    if (end >= blk)
    {
        const __m256i vval = _mm256_set1_epi8(_val);

        do
        {
            end -= blk;

            const __m256i vi = _mm256_loadu_si256((const __m256i*)(_buf + end));
            const uint32_t mk = (uint32_t)_mm256_movemask_epi8(
                _mm256_cmpeq_epi8(vi, vval));

            if (mk != 0)
                return end + __mmsimd_avx2_msb32(mk);
        } while (end >= blk);
    }

    /* Remaining prefix, strictly before the scanned blocks. */
    while (end > 0)
    {
        --end;
        if (_buf[end] == _val)
            return end;
    }

    return -1;
}

/* Reverse unsigned-byte search: delegates to the signed implementation;
 * the underlying AVX2 _mm256_cmpeq_epi8 is identical for signed/unsigned. */
MG_SYM__TARGET_AVX2
mmint_t mmsimd_avx2_u8_rfind(const uint8_t* _buf, mmint_t _len, uint8_t _val)
{
    return mmsimd_avx2_i8_rfind((const int8_t*)_buf, _len, (int8_t)_val);
}

/* Two-key reverse variant: scans blocks from the end, returning the highest
 * index whose byte equals either key.  Processes 32-byte blocks so the cost
 * stays linear in _len; a per-candidate reverse rescan would be quadratic. */
MG_SYM__TARGET_AVX2
mmint_t mmsimd_avx2_u8_rfind_dual_val(
    const uint8_t* _buf, mmint_t _len, uint8_t _v1, uint8_t _v2)
{
    mmint_t end = _len;
    const mmint_t blk = (mmint_t)sizeof(__m256i);

    if (end >= blk)
    {
        const __m256i vv1 = _mm256_set1_epi8((char)_v1);
        const __m256i vv2 = _mm256_set1_epi8((char)_v2);

        do
        {
            end -= blk;

            const __m256i vi = _mm256_loadu_si256((const __m256i*)(_buf + end));
            const __m256i m1 = _mm256_cmpeq_epi8(vi, vv1);
            const __m256i m2 = _mm256_cmpeq_epi8(vi, vv2);
            const uint32_t mk = (uint32_t)_mm256_movemask_epi8(
                _mm256_or_si256(m1, m2));

            if (mk != 0)
                return end + __mmsimd_avx2_msb32(mk);
        } while (end >= blk);
    }

    /* Remaining prefix, strictly before the scanned blocks. */
    while (end > 0)
    {
        --end;
        if (_buf[end] == _v1 || _buf[end] == _v2)
            return end;
    }

    return -1;
}

MG_SYM__TARGET_AVX2
mmint_t mmsimd_avx2_i16_find(const int16_t* _buf, mmint_t _len, int16_t _val)
{
    mmint_t idx = 0;
    if (_len >= MMSIMD_AVX2_I16_OFFSET)
    {
        __m256i vval = _mm256_set1_epi16(_val);
        for (; idx + MMSIMD_AVX2_I16_OFFSET <= _len; idx += MMSIMD_AVX2_I16_OFFSET)
        {
            __m256i vi = _mm256_loadu_si256((__m256i*) & _buf[idx]);
            __m256i vm = _mm256_cmpeq_epi16(vi, vval);
            int mask = _mm256_movemask_epi8(vm);
            if (mask) {
                for (int i = 0; i < MMSIMD_AVX2_I16_OFFSET; ++i)
                {
                    if (_buf[idx + i] == _val)
                        return idx + i;
                }
            }
        }
    }

    for (; idx < _len; ++idx) {
        if (_buf[idx] == _val)
            return idx;
    }

    return -1;
}

mmint_t mmsimd_avx2_u16_find(const uint16_t* _buf, mmint_t _len, uint16_t _val)
{
    return mmsimd_avx2_i16_find((const int16_t*)_buf, _len, (int16_t)_val);
}

/* Reverse 16-bit search: scans 16-element blocks from the end and returns the
 * highest matching element index.  _mm256_movemask_epi8 turns a 16-bit lane
 * match into a PAIR of adjacent bits, so the highest set bit of the mask is
 * always the high byte of its lane and mask>>1 is the element index.  This
 * avoids the byte-by-byte rescan that mmsimd_avx2_i16_find still pays. */
MG_SYM__TARGET_AVX2
mmint_t mmsimd_avx2_i16_rfind(const int16_t* _buf, mmint_t _len, int16_t _val)
{
    mmint_t end = _len;
    const mmint_t blk = MMSIMD_AVX2_I16_OFFSET;

    if (end >= blk)
    {
        const __m256i vval = _mm256_set1_epi16(_val);

        do
        {
            end -= blk;

            const __m256i vi = _mm256_loadu_si256((const __m256i*)(_buf + end));
            const uint32_t mk = (uint32_t)_mm256_movemask_epi8(
                _mm256_cmpeq_epi16(vi, vval));

            if (mk != 0)
                return end + (__mmsimd_avx2_msb32(mk) >> 1);
        } while (end >= blk);
    }

    /* Remaining prefix, strictly before the scanned blocks. */
    while (end > 0)
    {
        --end;
        if (_buf[end] == _val)
            return end;
    }

    return -1;
}

/* Reverse unsigned 16-bit search: delegates to the signed implementation;
 * _mm256_cmpeq_epi16 compares bit patterns identically for both. */
MG_SYM__TARGET_AVX2
mmint_t mmsimd_avx2_u16_rfind(const uint16_t* _buf, mmint_t _len, uint16_t _val)
{
    return mmsimd_avx2_i16_rfind((const int16_t*)_buf, _len, (int16_t)_val);
}

MG_SYM__TARGET_AVX2
mmint_t mmsimd_avx2_i32_find(const int32_t* _buf, mmint_t _len, int32_t _val)
{
    mmint_t idx = 0;
    if (_len >= MMSIMD_AVX2_I32_OFFSET)
    {
        __m256i vval = _mm256_set1_epi32(_val);
        for (; idx + MMSIMD_AVX2_I32_OFFSET <= _len; idx += MMSIMD_AVX2_I32_OFFSET)
        {
            __m256i vi = _mm256_loadu_si256((__m256i*) & _buf[idx]);
            __m256i vm = _mm256_cmpeq_epi32(vi, vval);
            int mask = _mm256_movemask_epi8(vm);
            if (mask) {
                for (int i = 0; i < MMSIMD_AVX2_I32_OFFSET; ++i)
                {
                    if (_buf[idx + i] == _val)
                        return idx + i;
                }
            }
        }
    }

    for (; idx < _len; ++idx) {
        if (_buf[idx] == _val)
            return idx;
    }

    return -1;
}

mmint_t mmsimd_avx2_u32_find(const uint32_t* _buf, mmint_t _len, uint32_t _val)
{
    return mmsimd_avx2_i32_find((const int32_t*)_buf, _len, (int32_t)_val);
}

/* Reverse 32-bit search: scans 8-element blocks from the end.  Each matching
 * lane produces 4 consecutive bits in the movemask; msb32(mk)/4 is the index. */
MG_SYM__TARGET_AVX2
mmint_t mmsimd_avx2_i32_rfind(const int32_t* _buf, mmint_t _len, int32_t _val)
{
    mmint_t end = _len;
    const mmint_t blk = MMSIMD_AVX2_I32_OFFSET;

    if (end >= blk)
    {
        const __m256i vval = _mm256_set1_epi32(_val);

        do
        {
            end -= blk;

            const __m256i vi = _mm256_loadu_si256((const __m256i*)(_buf + end));
            const uint32_t mk = (uint32_t)_mm256_movemask_epi8(
                _mm256_cmpeq_epi32(vi, vval));

            if (mk != 0)
                return end + (__mmsimd_avx2_msb32(mk) >> 2);
        } while (end >= blk);
    }

    while (end > 0)
    {
        --end;
        if (_buf[end] == _val)
            return end;
    }

    return -1;
}

MG_SYM__TARGET_AVX2
mmint_t mmsimd_avx2_u32_rfind(const uint32_t* _buf, mmint_t _len, uint32_t _val)
{
    return mmsimd_avx2_i32_rfind((const int32_t*)_buf, _len, (int32_t)_val);
}

MG_SYM__TARGET_AVX2
mmint_t mmsimd_avx2_i64_find(const int64_t* _buf, mmint_t _len, int64_t _val)
{
    mmint_t idx = 0;
    if (_len >= MMSIMD_AVX2_I64_OFFSET)
    {
        __m256i vval = _mm256_set1_epi64x(_val);
        for (; idx + MMSIMD_AVX2_I64_OFFSET <= _len; idx += MMSIMD_AVX2_I64_OFFSET)
        {
            __m256i vi = _mm256_loadu_si256((__m256i*) & _buf[idx]);
            __m256i vm = _mm256_cmpeq_epi64(vi, vval);
            int mask = _mm256_movemask_epi8(vm);
            if (mask) {
                for (int i = 0; i < MMSIMD_AVX2_I64_OFFSET; ++i)
                {
                    if (_buf[idx + i] == _val)
                        return idx + i;
                }
            }
        }
    }

    for (; idx < _len; ++idx) {
        if (_buf[idx] == _val)
            return idx;
    }

    return -1;
}

mmint_t mmsimd_avx2_u64_find(const uint64_t* _buf, mmint_t _len, uint64_t _val)
{
    return mmsimd_avx2_i64_find((const int64_t*)_buf, _len, (int64_t)_val);
}

/* Reverse 64-bit search: scans 4-element blocks from the end.  _mm256_cmpeq_epi64
 * is AVX2-only (absent in AVX1), which is fine inside this TU.  Each matching
 * lane produces 8 consecutive bits in the movemask; msb32(mk)>>3 is the index. */
MG_SYM__TARGET_AVX2
mmint_t mmsimd_avx2_i64_rfind(const int64_t* _buf, mmint_t _len, int64_t _val)
{
    mmint_t end = _len;
    const mmint_t blk = MMSIMD_AVX2_I64_OFFSET;

    if (end >= blk)
    {
        const __m256i vval = _mm256_set1_epi64x(_val);

        do
        {
            end -= blk;

            const __m256i vi = _mm256_loadu_si256((const __m256i*)(_buf + end));
            const uint32_t mk = (uint32_t)_mm256_movemask_epi8(
                _mm256_cmpeq_epi64(vi, vval));

            if (mk != 0)
                return end + (__mmsimd_avx2_msb32(mk) >> 3);
        } while (end >= blk);
    }

    while (end > 0)
    {
        --end;
        if (_buf[end] == _val)
            return end;
    }

    return -1;
}

MG_SYM__TARGET_AVX2
mmint_t mmsimd_avx2_u64_rfind(const uint64_t* _buf, mmint_t _len, uint64_t _val)
{
    return mmsimd_avx2_i64_rfind((const int64_t*)_buf, _len, (int64_t)_val);
}

//mmint_t mmsimd_avx2_f32_find(const float* _buf, mmint_t _len, float _val)
//{
//    mmint_t idx = 0;
//    mmint_t offset = MMSIMD_AVX2_F32_OFFSET;
//    if (_len >= offset)
//    {
//        __m256 vval = _mm256_set1_ps(_val);
//        for (; idx + offset <= _len; idx += offset)
//        {
//            __m256 vi = _mm256_loadu_ps(&_buf[idx]);
//            __m256 vm = _mm256_cmp_ps(vi, vval, _CMP_EQ_OQ);
//            int mask = _mm256_movemask_ps(vm);
//            if (mask) {
//                for (int i = 0; i < offset; ++i)
//                {
//                    if (_buf[idx + i] == _val)
//                        return idx + i;
//                }
//            }
//        }
//    }
//
//    for (; idx < _len; ++idx)
//    {
//        if (_buf[idx] == _val)
//            return idx;
//    }
//
//    return -1;
//}
//
//mmint_t mmsimd_avx2_f64_find(const double* _buf, mmint_t _len, double _val)
//{
//    mmint_t idx = 0;
//    mmint_t offset = MMSIMD_AVX2_F64_OFFSET;
//    if (_len >= offset)
//    {
//        __m256d vval = _mm256_set1_pd(_val);
//        for (; idx + offset <= _len; idx += offset)
//        {
//            __m256d vi = _mm256_loadu_pd(&_buf[idx]);
//            __m256d vm = _mm256_cmp_pd(vi, vval, _CMP_EQ_OQ);
//            int mask = _mm256_movemask_pd(vm);
//            if (mask) {
//                for (int i = 0; i < offset; ++i)
//                {
//                    if (_buf[idx + i] == _val)
//                        return idx + i;
//                }
//            }
//        }
//    }
//
//    for (; idx < _len; ++idx)
//    {
//        if (_buf[idx] == _val)
//            return idx;
//    }
//
//    return -1;
//}

void mmsimd_avx2_i8_clamp(
    const int8_t* _a, int8_t _min, int8_t _max, int8_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i8_clamp(_a, _min, _max, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = (_a[i] < _min) ? _min : (_a[i] > _max) ? _max : _a[i];
}

void mmsimd_avx2_u8_clamp(
    const uint8_t* _a, uint8_t _min, uint8_t _max, uint8_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_u8_clamp(_a, _min, _max, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = (_a[i] < _min) ? _min : (_a[i] > _max) ? _max : _a[i];
}

void mmsimd_avx2_i16_clamp(
    const int16_t* _a, int16_t _min, int16_t _max, int16_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i16_clamp(_a, _min, _max, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = (_a[i] < _min) ? _min : (_a[i] > _max) ? _max : _a[i];
}

void mmsimd_avx2_u16_clamp(
    const uint16_t* _a, uint16_t _min, uint16_t _max, uint16_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_u16_clamp(_a, _min, _max, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = (_a[i] < _min) ? _min : (_a[i] > _max) ? _max : _a[i];
}

void mmsimd_avx2_i32_clamp(
    const int32_t* _a, int32_t _min, int32_t _max, int32_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_i32_clamp(_a, _min, _max, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = (_a[i] < _min) ? _min : (_a[i] > _max) ? _max : _a[i];
}

void mmsimd_avx2_u32_clamp(
    const uint32_t* _a, uint32_t _min, uint32_t _max, uint32_t* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_u32_clamp(_a, _min, _max, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = (_a[i] < _min) ? _min : (_a[i] > _max) ? _max : _a[i];
}

void mmsimd_avx2_f32_clamp(
    const float* _a, float _min, float _max, float* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_f32_clamp(_a, _min, _max, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = (_a[i] < _min) ? _min : (_a[i] > _max) ? _max : _a[i];
}

void mmsimd_avx2_f64_clamp(
    const double* _a, double _min, double _max, double* _c, mmint_t _n)
{
    mmint_t i = __mmsimd_avx2_f64_clamp(_a, _min, _max, _c, 0, _n);

    for (; i < _n; ++i)
        _c[i] = (_a[i] < _min) ? _min : (_a[i] > _max) ? _max : _a[i];
}

#undef MMSIMD_AVX2_I16_OFFSET
#undef MMSIMD_AVX2_I32_OFFSET
#undef MMSIMD_AVX2_I64_OFFSET
#undef MMSIMD_AVX2_U16_OFFSET
#undef MMSIMD_AVX2_U32_OFFSET
#undef MMSIMD_AVX2_U64_OFFSET
#undef MMSIMD_AVX2_F32_OFFSET
#undef MMSIMD_AVX2_F64_OFFSET
