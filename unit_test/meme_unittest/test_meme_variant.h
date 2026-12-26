#ifndef TEST_MEME_VARIANT_H_INCLUDED
#define TEST_MEME_VARIANT_H_INCLUDED

#include <minunit.h>
#include "test_shared.h"
#include <meme/variant.h>

MU_TEST(test_variant_init)
{
    mmvarstk_t v;
    mgec_t rc = mmvarstk_init(&v, MMVAR__OBJ_SIZE);
    mu_assert(rc == 0, "variant init should succeed");
    mu_assert(MemeVariantStack_isNull(&v, MMVAR__OBJ_SIZE) != 0, "variant should be null after init");
    mmvarstk_uninit(&v, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_init_by_int64)
{
    mmvarstk_t v;
    mgec_t rc = mmvarstk_init_by_int64(&v, MMVAR__OBJ_SIZE, 42);
    mu_assert(rc == 0, "variant init by int64 should succeed");
    mu_assert(MemeVariantStack_isInt64(&v, MMVAR__OBJ_SIZE) != 0, "should be int64 type");

    int64_t val;
    MemeVariantStack_getInt64(&v, MMVAR__OBJ_SIZE, &val);
    mu_assert(val == 42, "value should be 42");
    mmvarstk_uninit(&v, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_init_by_uint64)
{
    mmvarstk_t v;
    mgec_t rc = mmvarstk_init_by_uint64(&v, MMVAR__OBJ_SIZE, 123);
    mu_assert(rc == 0, "variant init by uint64 should succeed");
    mu_assert(MemeVariantStack_isUInt64(&v, MMVAR__OBJ_SIZE) != 0, "should be uint64 type");

    uint64_t val;
    MemeVariantStack_getUInt64(&v, MMVAR__OBJ_SIZE, &val);
    mu_assert(val == 123, "value should be 123");
    mmvarstk_uninit(&v, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_init_by_double)
{
    mmvarstk_t v;
    mgec_t rc = mmvarstk_init_by_double(&v, MMVAR__OBJ_SIZE, 3.14);
    mu_assert(rc == 0, "variant init by double should succeed");
    mu_assert(MemeVariantStack_isDouble(&v, MMVAR__OBJ_SIZE) != 0, "should be double type");

    double val;
    MemeVariantStack_getDouble(&v, MMVAR__OBJ_SIZE, &val);
    mu_assert(val > 3.13 && val < 3.15, "value should be ~3.14");
    mmvarstk_uninit(&v, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_init_by_byte)
{
    mmvarstk_t v;
    mgec_t rc = mmvarstk_init_by_byte(&v, MMVAR__OBJ_SIZE, 0xAB);
    mu_assert(rc == 0, "variant init by byte should succeed");
    mu_assert(MemeVariantStack_isByte(&v, MMVAR__OBJ_SIZE) != 0, "should be byte type");

    mmbyte_t val;
    MemeVariantStack_getByte(&v, MMVAR__OBJ_SIZE, &val);
    mu_assert(val == 0xAB, "value should be 0xAB");
    mmvarstk_uninit(&v, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_init_by_char)
{
    mmvarstk_t v;
    mgec_t rc = mmvarstk_init_by_char(&v, MMVAR__OBJ_SIZE, 'Z');
    mu_assert(rc == 0, "variant init by char should succeed");
    mu_assert(MemeVariantStack_isChar(&v, MMVAR__OBJ_SIZE) != 0, "should be char type");

    char val;
    MemeVariantStack_getChar(&v, MMVAR__OBJ_SIZE, &val);
    mu_assert(val == 'Z', "value should be 'Z'");
    mmvarstk_uninit(&v, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_wchar_type_and_mismatched_getter)
{
    mmvarstk_t v;
    wchar_t wide = 0;
    char narrow = 'x';
    mu_check(MemeVariantStack_initByWChar(&v, MMVAR__OBJ_SIZE, 0x4E2D) == 0);
    mu_check(MemeVariantStack_isWChar(&v, MMVAR__OBJ_SIZE));
    mu_check(!MemeVariantStack_isChar(&v, MMVAR__OBJ_SIZE));
    mu_check(!MemeVariantStack_isUser(&v, MMVAR__OBJ_SIZE));
    mu_check(MemeVariantStack_getChar(&v, MMVAR__OBJ_SIZE, &narrow) == MGEC__INVAL);
    mu_check(narrow == 'x');
    mu_check(MemeVariantStack_getWChar(&v, MMVAR__OBJ_SIZE, &wide) == 0);
    mu_check(wide == 0x4E2D);
    mmvarstk_uninit(&v, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_buffer_dump_and_type_change)
{
    const mmbyte_t data[] = { 0xFF, 0, 0xAB };
    mmbufstk_t src, extracted;
    mmvbstk_t mutable_data;
    mmvarstk_t v, dump;
    mu_check(mmbufstk_init_by_bytes(&src, MMBUF__OBJ_SIZE, data, sizeof(data)) == 0);
    mu_check(MemeVariantStack_initByBuffer(&v, MMVAR__OBJ_SIZE, AS_MMBUF_C(&src)) == 0);
    mu_check(MemeVariantStack_isBuffer(&v, MMVAR__OBJ_SIZE));
    mu_check(!MemeVariantStack_isVariableBuffer(&v, MMVAR__OBJ_SIZE));
    mu_check(MemeVariantStack_initByDump(&dump, MMVAR__OBJ_SIZE, AS_MMVAR_C(&v)) == 0);
    mu_check(MemeVariantStack_getBuffer(&dump, MMVAR__OBJ_SIZE, &extracted, 0) == 0);
    mu_check(mmbuf_data(AS_MMBUF_C(&src)) != mmbuf_data(AS_MMBUF_C(&extracted)));
    mmbufstk_uninit(&src, MMBUF__OBJ_SIZE);
    mmvarstk_uninit(&dump, MMVAR__OBJ_SIZE);

    mu_check(MemeVariableBufferStack_initByBytes(&mutable_data, MMSTR__OBJ_SIZE,
        data, sizeof(data)) == 0);
    mu_check(MemeVariantStack_setVariableBuffer(&v, MMVAR__OBJ_SIZE, AS_MMVB_C(&mutable_data)) == 0);
    mu_check(MemeVariantStack_isVariableBuffer(&v, MMVAR__OBJ_SIZE));
    mu_check(!MemeVariantStack_isBuffer(&v, MMVAR__OBJ_SIZE));
    mu_check(MemeVariantStack_getBuffer(&v, MMVAR__OBJ_SIZE, &extracted, 1) == MGEC__INVAL);
    mu_check(mmbuf_size(AS_MMBUF_C(&extracted)) == sizeof(data));
    mu_check(memcmp(mmbuf_data(AS_MMBUF_C(&extracted)), data, sizeof(data)) == 0);
    mmbufstk_uninit(&extracted, MMBUF__OBJ_SIZE);

    /* A mutable buffer is copied into the variant, even when reused for output. */
    MemeVariableBuffer_dataWithNotConst(AS_MMVB(&mutable_data))[0] = 0x42;
    mu_check(MemeVariantStack_getVariableBuffer(&v, MMVAR__OBJ_SIZE, &mutable_data, 1) == 0);
    mmvarstk_uninit(&v, MMVAR__OBJ_SIZE);
    mu_check(MemeVariableBuffer_size(AS_MMVB_C(&mutable_data)) == sizeof(data));
    mu_check(memcmp(MemeVariableBuffer_data(AS_MMVB_C(&mutable_data)), data, sizeof(data)) == 0);
    MemeVariableBufferStack_unInit(&mutable_data, MMSTR__OBJ_SIZE);
}

MU_TEST(test_variant_init_by_string)
{
    mmvarstk_t v;
    mmstrstk_t s;
    init_cstr(&s, "hello");
    mgec_t rc = mmvarstk_init_by_str(&v, MMVAR__OBJ_SIZE, AS_MMSTR_C(&s));
    mu_assert(rc == 0, "variant init by string should succeed");
    mu_assert(MemeVariantStack_isString(&v, MMVAR__OBJ_SIZE) != 0, "should be string type");

    mmstrstk_t out;
    MemeVariantStack_getString(&v, MMVAR__OBJ_SIZE, &out, 0);
    mu_assert(MemeString_byteSize(AS_MMSTR_C(&out)) == 5, "string variant should be 5 bytes");
    mmstrstk_uninit(&out);
    mmstrstk_uninit(&s);
    mmvarstk_uninit(&v, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_init_by_rune)
{
    mmrune_t r = MemeRune_getInitObject();
    MemeRune_initByByte(&r, 'A');

    mmvarstk_t v;
    mgec_t rc = mmvarstk_init_by_rune(&v, MMVAR__OBJ_SIZE, &r);
    mu_assert(rc == 0, "variant init by rune should succeed");
    mu_assert(MemeVariantStack_isRune(&v, MMVAR__OBJ_SIZE) != 0, "should be rune type");

    mmrune_t out;
    MemeVariantStack_getRune(&v, MMVAR__OBJ_SIZE, &out);
    mu_assert(MemeRune_data(&out)[0] == 'A', "rune value should be 'A'");
    mmvarstk_uninit(&v, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_init_by_other)
{
    mmvarstk_t v1, v2;
    mmvarstk_init_by_int64(&v1, MMVAR__OBJ_SIZE, 99);
    mgec_t rc = MemeVariantStack_initByOther(&v2, MMVAR__OBJ_SIZE, AS_MMVAR_C(&v1));
    mu_assert(rc == 0, "variant init by other should succeed");

    int64_t val;
    MemeVariantStack_getInt64(&v2, MMVAR__OBJ_SIZE, &val);
    mu_assert(val == 99, "value should be 99");
    mmvarstk_uninit(&v1, MMVAR__OBJ_SIZE);
    mmvarstk_uninit(&v2, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_init_by_move)
{
    mmvarstk_t v1, v2;
    mmvarstk_init_by_int64(&v1, MMVAR__OBJ_SIZE, 77);
    mgec_t rc = MemeVariantStack_initByMove(&v2, MMVAR__OBJ_SIZE, &v1);
    mu_assert(rc == 0, "variant init by move should succeed");

    int64_t val;
    MemeVariantStack_getInt64(&v2, MMVAR__OBJ_SIZE, &val);
    mu_assert(val == 77, "value should be 77 after move");
    mmvarstk_uninit(&v1, MMVAR__OBJ_SIZE);
    mmvarstk_uninit(&v2, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_assign)
{
    mmvarstk_t v1, v2;
    mmvarstk_init(&v1, MMVAR__OBJ_SIZE);
    mmvarstk_init_by_int64(&v2, MMVAR__OBJ_SIZE, 55);

    mgec_t rc = MemeVariantStack_assign(&v1, MMVAR__OBJ_SIZE, AS_MMVAR_C(&v2));
    mu_assert(rc == 0, "variant assign should succeed");

    mu_assert(MemeVariantStack_isInt64(&v1, MMVAR__OBJ_SIZE) != 0, "should be int64 after assign");
    int64_t val;
    MemeVariantStack_getInt64(&v1, MMVAR__OBJ_SIZE, &val);
    mu_assert(val == 55, "value should be 55");
    mmvarstk_uninit(&v1, MMVAR__OBJ_SIZE);
    mmvarstk_uninit(&v2, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_swap)
{
    mmvarstk_t a, b;
    mmvarstk_init_by_int64(&a, MMVAR__OBJ_SIZE, 1);
    mmvarstk_init_by_int64(&b, MMVAR__OBJ_SIZE, 2);

    mgec_t rc = MemeVariantStack_swap(&a, &b, MMVAR__OBJ_SIZE);
    mu_assert(rc == 0, "variant swap should succeed");

    int64_t va, vb;
    MemeVariantStack_getInt64(&a, MMVAR__OBJ_SIZE, &va);
    MemeVariantStack_getInt64(&b, MMVAR__OBJ_SIZE, &vb);
    mu_assert(va == 2 && vb == 1, "values should be swapped");
    mmvarstk_uninit(&a, MMVAR__OBJ_SIZE);
    mmvarstk_uninit(&b, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_reset)
{
    mmvarstk_t v;
    mmvarstk_init_by_int64(&v, MMVAR__OBJ_SIZE, 10);
    mgec_t rc = MemeVariantStack_reset(&v, MMVAR__OBJ_SIZE);
    mu_assert(rc == 0, "variant reset should succeed");
    mu_assert(MemeVariantStack_isNull(&v, MMVAR__OBJ_SIZE) != 0, "after reset, should be null");
    mmvarstk_uninit(&v, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_set_null)
{
    mmvarstk_t v;
    mmvarstk_init_by_int64(&v, MMVAR__OBJ_SIZE, 10);
    mgec_t rc = MemeVariantStack_setNull(&v, MMVAR__OBJ_SIZE);
    mu_assert(rc == 0, "setNull should succeed");
    mu_assert(MemeVariantStack_isNull(&v, MMVAR__OBJ_SIZE) != 0, "should be null after setNull");
    mmvarstk_uninit(&v, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_setters_and_getters)
{
    mmvarstk_t v;
    mmvarstk_init(&v, MMVAR__OBJ_SIZE);

    MemeVariantStack_setByte(&v, MMVAR__OBJ_SIZE, 0x42);
    mu_assert(MemeVariantStack_isByte(&v, MMVAR__OBJ_SIZE) != 0, "should be byte");
    mmbyte_t b;
    MemeVariantStack_getByte(&v, MMVAR__OBJ_SIZE, &b);
    mu_assert(b == 0x42, "byte should be 0x42");

    MemeVariantStack_setDouble(&v, MMVAR__OBJ_SIZE, 2.71);
    mu_assert(MemeVariantStack_isDouble(&v, MMVAR__OBJ_SIZE) != 0, "should be double");
    double d;
    MemeVariantStack_getDouble(&v, MMVAR__OBJ_SIZE, &d);
    mu_assert(d > 2.70 && d < 2.72, "double should be ~2.71");

    mmvarstk_uninit(&v, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_conv_to_int64)
{
    mmvarstk_t v;
    mmvarstk_init_by_int64(&v, MMVAR__OBJ_SIZE, 42);
    mmint_t val;
    mgec_t rc = MemeVariantStack_convToInt(&v, MMVAR__OBJ_SIZE, &val);
    mu_assert(rc == 0, "convToInt should succeed");
    mu_assert(val == 42, "converted value should be 42");
    mmvarstk_uninit(&v, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_is_type)
{
    mmvarstk_t v;
    mmvarstk_init_by_int64(&v, MMVAR__OBJ_SIZE, 100);
    mu_assert(MemeVariantStack_isType(&v, MMVAR__OBJ_SIZE, MMMETA_TYPID__INT64) != 0,
        "isType should identify INT64");
    mu_assert(MemeVariantStack_isType(&v, MMVAR__OBJ_SIZE, MMMETA_TYPID__NULL) == 0,
        "isType should reject NULL type");
    mmvarstk_uninit(&v, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_init_cond_convert)
{
    mmvarstk_t v1, v2;
    mmvarstk_init_by_int64(&v1, MMVAR__OBJ_SIZE, 99);
    mgec_t rc = MemeVariantStack_initAndConditionalConvert(&v2, MMVAR__OBJ_SIZE, AS_MMVAR_C(&v1));
    mu_assert(rc == 0, "initAndConditionalConvert should succeed");
    mu_assert(MemeVariantStack_isInt64(&v2, MMVAR__OBJ_SIZE) != 0, "should be int64");
    mmvarstk_uninit(&v1, MMVAR__OBJ_SIZE);
    mmvarstk_uninit(&v2, MMVAR__OBJ_SIZE);
}

MU_TEST(test_variant_obj_size_validation)
{
    unsigned char buf[64];
    const size_t larger = MMVAR__OBJ_SIZE + sizeof(void*);
    mmvarstk_t src;

    memset(buf, 0xAA, sizeof(buf));
    mu_assert(MemeVariantStack_init((mmvarstk_t*)buf, 1) == MGEC__INVAL,
        "variant init with size=1 must be rejected");
    mu_assert(buf[0] == 0xAA, "rejected variant init must not write the object");

    memset(buf, 0xAA, sizeof(buf));
    mu_assert(MemeVariantStack_init((mmvarstk_t*)buf, MMVAR__OBJ_SIZE) == 0,
        "variant init with canonical size must succeed");
    mu_assert(MemeVariantStack_regSize((const mmvarstk_t*)buf) == MMVAR__OBJ_REG_SIZE,
        "variant must record its own footprint");
    mu_assert(MemeVariantStack_unInit((mmvarstk_t*)buf, MMVAR__OBJ_SIZE) == 0,
        "canonical variant unInit must succeed");

    memset(buf, 0xAA, sizeof(buf));
    mu_assert(MemeVariantStack_init((mmvarstk_t*)buf, larger) == 0,
        "variant init with a larger caller buffer must succeed");
    mu_assert(MemeVariantStack_regSize((const mmvarstk_t*)buf) == MMVAR__OBJ_REG_SIZE,
        "variant must not record the declared larger size");
    {
        size_t i;
        int untouched = 1;
        for (i = MMVAR__OBJ_SIZE; i < sizeof(buf); ++i) {
            if (buf[i] != 0xAA) { untouched = 0; break; }
        }
        mu_assert(untouched, "variant init must leave bytes beyond its footprint untouched");
    }
    mu_assert(MemeVariantStack_unInit((mmvarstk_t*)buf, larger) == 0,
        "variant unInit with larger declared size must succeed");

    mu_assert(MemeVariantStack_initByInt64(&src, MMVAR__OBJ_SIZE, 42) == 0,
        "variant source init must succeed");
    ((unsigned char*)&src)[0] = (unsigned char)((((unsigned char*)&src)[0] & 0x80) | 5);

    memset(buf, 0xAA, sizeof(buf));
    mu_assert(MemeVariantStack_initByOther((mmvarstk_t*)buf, MMVAR__OBJ_SIZE, AS_MMVAR_C(&src)) == MGEC__OPNOTSUPP,
        "variant initByOther must reject a foreign-footprint source");
    mu_assert(buf[0] == 0xAA, "rejected variant initByOther must not write the object");

    memset(buf, 0xAA, sizeof(buf));
    mu_assert(MemeVariantStack_initByDump((mmvarstk_t*)buf, MMVAR__OBJ_SIZE, AS_MMVAR_C(&src)) == MGEC__OPNOTSUPP,
        "variant initByDump must reject a foreign-footprint source");
    mu_assert(buf[0] == 0xAA, "rejected variant initByDump must not write the object");

    memset(buf, 0xAA, sizeof(buf));
    mu_assert(MemeVariantStack_initByByte((mmvarstk_t*)buf, 1, 7) == MGEC__INVAL,
        "variant initByByte with size=1 must be rejected");
    mu_assert(buf[0] == 0xAA, "rejected variant initByByte must not write the object");
}

MU_TEST_SUITE(test_meme_variant)
{
    MU_RUN_TEST(test_variant_init);
    MU_RUN_TEST(test_variant_init_by_int64);
    MU_RUN_TEST(test_variant_init_by_uint64);
    MU_RUN_TEST(test_variant_init_by_double);
    MU_RUN_TEST(test_variant_init_by_byte);
    MU_RUN_TEST(test_variant_init_by_char);
    MU_RUN_TEST(test_variant_wchar_type_and_mismatched_getter);
    MU_RUN_TEST(test_variant_buffer_dump_and_type_change);
    MU_RUN_TEST(test_variant_init_by_string);
    MU_RUN_TEST(test_variant_init_by_rune);
    MU_RUN_TEST(test_variant_init_by_other);
    MU_RUN_TEST(test_variant_init_by_move);
    MU_RUN_TEST(test_variant_assign);
    MU_RUN_TEST(test_variant_swap);
    MU_RUN_TEST(test_variant_reset);
    MU_RUN_TEST(test_variant_set_null);
    MU_RUN_TEST(test_variant_setters_and_getters);
    MU_RUN_TEST(test_variant_conv_to_int64);
    MU_RUN_TEST(test_variant_is_type);
    MU_RUN_TEST(test_variant_init_cond_convert);
    MU_RUN_TEST(test_variant_obj_size_validation);
}

#endif // TEST_MEME_VARIANT_H_INCLUDED
