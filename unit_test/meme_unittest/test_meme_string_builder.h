#ifndef TEST_MEME_STRING_BUILDER_H_INCLUDED
#define TEST_MEME_STRING_BUILDER_H_INCLUDED

#include <minunit.h>
#include "test_shared.h"
#include <meme/string_builder.h>

MU_TEST(test_builder_init)
{
    mmsbldrstk_t builder;
    int rc = MemeStringBuilderStack_init(&builder, MMSBLDR__OBJ_SIZE);
    mu_assert(rc == 0, "builder init should succeed");
    mu_check(MemeStringBuilderStack_regSize(&builder) == MMSBLDR__OBJ_REG_SIZE);
    mu_check(MemeStringBuilderStack_objSize(&builder) == MMSBLDR__OBJ_SIZE);
    MemeStringBuilderStack_unInit(&builder, MMSBLDR__OBJ_SIZE);
}

MU_TEST(test_builder_init_by_other)
{
    mmsbldrstk_t b1, b2;
    MemeStringBuilderStack_init(&b1, MMSBLDR__OBJ_SIZE);

    int rc = MemeStringBuilderStack_initByOther(&b2, MMSBLDR__OBJ_SIZE, AS_MMBLDR_C(&b1));
    mu_assert(rc == 0, "builder init by other should succeed");
    MemeStringBuilderStack_unInit(&b1, MMSBLDR__OBJ_SIZE);
    MemeStringBuilderStack_unInit(&b2, MMSBLDR__OBJ_SIZE);
}

MU_TEST(test_builder_is_empty)
{
    mmsbldrstk_t builder;
    int rc = MemeStringBuilderStack_init(&builder, MMSBLDR__OBJ_SIZE);
    mu_assert(rc == 0, "builder init should succeed");
    mu_assert(MemeStringBuilder_isEmpty(AS_MMBLDR_C(&builder)) == 1,
        "initialized builder should be empty");

    rc = MemeStringBuilder_appendArgByByte(AS_MMBLDR(&builder), (mmbyte_t)'A');
    mu_assert(rc == 0, "append should succeed");
    mu_assert(MemeStringBuilder_isEmpty(AS_MMBLDR_C(&builder)) == 0,
        "builder with content should not be empty");

    rc = MemeStringBuilder_clear(AS_MMBLDR(&builder));
    mu_assert(rc == 0, "clear should succeed");
    mu_assert(MemeStringBuilder_isEmpty(AS_MMBLDR_C(&builder)) == 1,
        "cleared builder should be empty");

    MemeStringBuilderStack_unInit(&builder, MMSBLDR__OBJ_SIZE);
}

MU_TEST(test_builder_swap)
{
    mmsbldrstk_t a, b;
    MemeStringBuilderStack_init(&a, MMSBLDR__OBJ_SIZE);
    MemeStringBuilderStack_init(&b, MMSBLDR__OBJ_SIZE);

    int rc = MemeStringBuilderStack_swap(&a, &b, MMSBLDR__OBJ_SIZE);
    mu_assert(rc == 0, "builder swap should succeed");
    MemeStringBuilderStack_unInit(&a, MMSBLDR__OBJ_SIZE);
    MemeStringBuilderStack_unInit(&b, MMSBLDR__OBJ_SIZE);
}

MU_TEST(test_builder_append_other_and_release)
{
    const mmbyte_t expected[] = { '[', 0xE4, 0xB8, 0xAD, 0 };
    mmsbldrstk_t builder, suffix;
    mmstrstk_t out;
    mmrune_t rune;
    int equal = 0;
    mu_check(MemeStringBuilderStack_init(&builder, MMSBLDR__OBJ_SIZE) == 0);
    mu_check(MemeStringBuilderStack_init(&suffix, MMSBLDR__OBJ_SIZE) == 0);
    mu_check(MemeStringBuilder_reserveParts(AS_MMBLDR(&builder), 8) == 0);
    mu_check(MemeStringBuilder_partCapacity(AS_MMBLDR_C(&builder)) >= 8);
    mu_check(MemeStringBuilder_appendArgByByte(AS_MMBLDR(&builder), '[') == 0);
    mu_check(MemeRune_initByUtf8Bytes(&rune, expected + 1, 3) == 0);
    mu_check(MemeStringBuilder_appendArgByRune(AS_MMBLDR(&suffix), &rune) == 0);
    mu_check(MemeStringBuilder_appendArgByByte(AS_MMBLDR(&suffix), 0) == 0);
    mu_check(MemeStringBuilder_appendArgByOther(AS_MMBLDR(&builder), AS_MMBLDR_C(&suffix)) == 0);
    mu_check(MemeStringBuilderStack_unInit(&suffix, MMSBLDR__OBJ_SIZE) == 0);

    mu_check(MemeStringBuilder_size(AS_MMBLDR_C(&builder)) == sizeof(expected));
    mu_check(MemeStringBuilder_isEqualWithBytes(AS_MMBLDR_C(&builder),
        expected, sizeof(expected), &equal) == 0 && equal);
    mu_check(mmstrstk_init(&out) == 0);
    mu_check(MemeStringBuilderStack_release(&builder, MMSBLDR__OBJ_SIZE, &out, MMSTR__OBJ_SIZE) == 0);
    mu_check(MemeStringBuilder_isEmpty(AS_MMBLDR_C(&builder)));
    mu_check(MemeStringBuilder_appendArgByByte(AS_MMBLDR(&builder), '!') == 0);
    mu_check(MemeStringBuilder_size(AS_MMBLDR_C(&builder)) == 1);
    mu_check(MemeString_byteSize(AS_MMSTR_C(&out)) == sizeof(expected));
    mu_check(memcmp(MemeString_byteData(AS_MMSTR_C(&out)), expected, sizeof(expected)) == 0);
    mmstrstk_uninit(&out);
    MemeStringBuilderStack_unInit(&builder, MMSBLDR__OBJ_SIZE);
}

MU_TEST_SUITE(test_meme_string_builder)
{
    MU_RUN_TEST(test_builder_init);
    MU_RUN_TEST(test_builder_init_by_other);
    MU_RUN_TEST(test_builder_is_empty);
    MU_RUN_TEST(test_builder_swap);
    MU_RUN_TEST(test_builder_append_other_and_release);
}

#endif // TEST_MEME_STRING_BUILDER_H_INCLUDED
