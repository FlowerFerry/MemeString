#ifndef TEST_MEME_VARIABLE_BUFFER_H_INCLUDED
#define TEST_MEME_VARIABLE_BUFFER_H_INCLUDED

#include <minunit.h>
#include "test_shared.h"

MU_TEST(test_varbuf_init_empty)
{
    mmvbstk_t vb;
    int rc = MemeVariableBufferStack_init(&vb, MMSTR__OBJ_SIZE);
    mu_assert(rc == 0, "MemeVariableBufferStack_init should succeed");
    mu_assert(MemeVariableBuffer_isEmpty(AS_MMVB_C(&vb)) != 0, "empty varbuf should be empty");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb)) == 0, "empty varbuf size should be 0");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_init_by_bytes)
{
    mmvbstk_t vb;
    const mmbyte_t data[] = { 'h', 'e', 'l', 'l', 'o' };
    int rc = MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, data, 5);
    mu_assert(rc == 0, "initByBytes should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb)) == 5, "size should be 5");
    const mmbyte_t* d = MemeVariableBuffer_data(AS_MMVB_C(&vb));
    mu_assert(memcmp(d, "hello", 5) == 0, "data should be 'hello'");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_init_by_other)
{
    mmvbstk_t vb1, vb2;
    MemeVariableBufferStack_initByBytes(&vb1, MMSTR__OBJ_SIZE, (const mmbyte_t*)"data", 4);
    int rc = MemeVariableBufferStack_initByOther(&vb2, MMSTR__OBJ_SIZE, &vb1);
    mu_assert(rc == 0, "initByOther should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb2)) == 4, "size should be 4");
    MemeVariableBufferStack_unInit(&vb1, MMSTR__OBJ_SIZE);
    MemeVariableBufferStack_unInit(&vb2, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_init_with_repeat)
{
    mmvbstk_t vb;
    int rc = MemeVariableBufferStack_initWithRepeatBytes(&vb, MMSTR__OBJ_SIZE, 5, 'A');
    mu_assert(rc == 0, "initWithRepeatBytes should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb)) == 5, "size should be 5");
    const mmbyte_t* d = MemeVariableBuffer_data(AS_MMVB_C(&vb));
    for (mmint_t i = 0; i < 5; i++)
        mu_assert(d[i] == 'A', "all bytes should be 'A'");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_assign)
{
    mmvbstk_t vb1, vb2;
    MemeVariableBufferStack_init(&vb1, MMSTR__OBJ_SIZE);
    MemeVariableBufferStack_initByBytes(&vb2, MMSTR__OBJ_SIZE, (const mmbyte_t*)"assign", 6);

    int rc = MemeVariableBufferStack_assign(&vb1, MMSTR__OBJ_SIZE, &vb2);
    mu_assert(rc == 0, "assign should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb1)) == 6, "size after assign should be 6");
    MemeVariableBufferStack_unInit(&vb1, MMSTR__OBJ_SIZE);
    MemeVariableBufferStack_unInit(&vb2, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_append_with_byte)
{
    mmvbstk_t vb;
    MemeVariableBufferStack_init(&vb, MMSTR__OBJ_SIZE);
    mmint_t rc = MemeVariableBuffer_appendWithByte(AS_MMVB(&vb), 'X');
    mu_assert(rc == 0, "appendWithByte should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb)) == 1, "size should be 1");
    mu_assert(MemeVariableBuffer_data(AS_MMVB_C(&vb))[0] == 'X', "byte should be 'X'");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_append_with_bytes)
{
    mmvbstk_t vb;
    MemeVariableBufferStack_init(&vb, MMSTR__OBJ_SIZE);
    mmint_t rc = MemeVariableBuffer_appendWithBytes(AS_MMVB(&vb), (const mmbyte_t*)"hello", 5);
    mu_assert(rc == 0, "appendWithBytes should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb)) == 5, "size should be 5");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_append_with_other)
{
    mmvbstk_t vb1, vb2;
    MemeVariableBufferStack_initByBytes(&vb1, MMSTR__OBJ_SIZE, (const mmbyte_t*)"hello", 5);
    MemeVariableBufferStack_init(&vb2, MMSTR__OBJ_SIZE);
    mmint_t rc = MemeVariableBuffer_appendWithOther(AS_MMVB(&vb2), AS_MMVB_C(&vb1));
    mu_assert(rc == 0, "appendWithOther should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb2)) == 5, "size after append should be 5");
    MemeVariableBufferStack_unInit(&vb1, MMSTR__OBJ_SIZE);
    MemeVariableBufferStack_unInit(&vb2, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_append_with_repeat_bytes)
{
    mmvbstk_t vb;
    MemeVariableBufferStack_init(&vb, MMSTR__OBJ_SIZE);
    mmint_t rc = MemeVariableBuffer_appendWithRepeatBytes(AS_MMVB(&vb), 3, 'Z');
    mu_assert(rc == 0, "appendWithRepeatBytes should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb)) == 3, "size should be 3");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_insert_with_bytes)
{
    mmvbstk_t vb;
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"ac", 2);
    mmint_t rc = MemeVariableBuffer_insertWithBytes(AS_MMVB(&vb), 1, (const mmbyte_t*)"XY", 2);
    mu_assert(rc == 0, "insertWithBytes should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb)) == 4, "size should be 4");
    const mmbyte_t* d = MemeVariableBuffer_data(AS_MMVB_C(&vb));
    mu_assert(memcmp(d, "aXYc", 4) == 0, "data should be 'aXYc'");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_clear)
{
    mmvbstk_t vb;
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"data", 4);
    mmint_t rc = MemeVariableBuffer_clear(AS_MMVB(&vb));
    mu_assert(rc == 0, "clear should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb)) == 0, "size after clear should be 0");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_resize)
{
    mmvbstk_t vb;
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"hello", 5);
    mmint_t rc = MemeVariableBuffer_resize(AS_MMVB(&vb), 3);
    mu_assert(rc == 0, "resize should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb)) == 3, "size after resize should be 3");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_resize_with_byte)
{
    mmvbstk_t vb;
    MemeVariableBufferStack_init(&vb, MMSTR__OBJ_SIZE);
    mmint_t rc = MemeVariableBuffer_resizeWithByte(AS_MMVB(&vb), 5, 'X');
    mu_assert(rc == 0, "resizeWithByte should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb)) == 5, "size should be 5");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_remove)
{
    mmvbstk_t vb;
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"abcdef", 6);
    mmint_t rc = MemeVariableBuffer_remove(AS_MMVB(&vb), 1, 3);
    mu_assert(rc == 0, "remove should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb)) == 3, "size after remove should be 3");
    const mmbyte_t* d = MemeVariableBuffer_data(AS_MMVB_C(&vb));
    mu_assert(memcmp(d, "aef", 3) == 0, "data should be 'aef'");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_reserve)
{
    mmvbstk_t vb;
    MemeVariableBufferStack_init(&vb, MMSTR__OBJ_SIZE);
    mmint_t rc = MemeVariableBuffer_reserve(AS_MMVB(&vb), 100);
    mu_assert(rc == 0, "reserve should succeed");
    mu_check(MemeVariableBuffer_availableByteCapacity(AS_MMVB_C(&vb)) >= 100);
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_self_chop)
{
    mmvbstk_t vb;
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"hello world", 11);
    mmint_t rc = MemeVariableBuffer_selfChop(AS_MMVB(&vb), 6);
    mu_assert(rc == 0, "selfChop should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb)) == 17, "size after chop should be 17");
    const mmbyte_t* d = MemeVariableBuffer_data(AS_MMVB_C(&vb));
    mu_assert(memcmp(d, "hello world", 11) == 0, "data should start with 'hello world'");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_index_of_byte)
{
    mmvbstk_t vb;
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"hello", 5);
    mmint_t pos = MemeVariableBuffer_indexOfWithByte(AS_MMVB_C(&vb), 0, 'l');
    mu_assert(pos == 2, "'l' should be at index 2");
    pos = MemeVariableBuffer_indexOfWithByte(AS_MMVB_C(&vb), 0, 'x');
    mu_assert(pos < 0, "'x' should not be found");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_is_equal_other)
{
    mmvbstk_t a, b;
    int result;
    MemeVariableBufferStack_initByBytes(&a, MMSTR__OBJ_SIZE, (const mmbyte_t*)"data", 4);
    MemeVariableBufferStack_initByBytes(&b, MMSTR__OBJ_SIZE, (const mmbyte_t*)"data", 4);
    int rc = MemeVariableBuffer_isEqualWithOther(AS_MMVB_C(&a), AS_MMVB_C(&b), &result);
    mu_assert(rc == 0, "isEqualWithOther should succeed");
    mu_assert(result != 0, "equal should return true");
    MemeVariableBufferStack_unInit(&a, MMSTR__OBJ_SIZE);
    MemeVariableBufferStack_unInit(&b, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_release_to_string)
{
    mmvbstk_t vb;
    mmstrstk_t s;
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"hello", 5);
    mmint_t rc = MemeVariableBuffer_releaseToString(AS_MMVB(&vb), &s, MMSTR__OBJ_SIZE);
    mu_assert(rc == 0, "releaseToString should succeed");
    mu_assert(MemeString_byteSize(AS_MMSTR_C(&s)) == 5, "string after release should be 5 bytes");
    mmstrstk_uninit(&s);
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_release_to_string_trims_trailing_zeros)
{
    mmvbstk_t vb;
    mmstrstk_t s;
    const mmbyte_t data[] = { 'A', 'B', 0, 0, 0 };
    mmint_t rc = MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, data, 5);

    mu_assert(rc == 0, "variable buffer init should succeed");
    rc = MemeVariableBuffer_releaseToString(AS_MMVB(&vb), &s, MMSTR__OBJ_SIZE);
    mu_assert(rc == 0, "releaseToString should succeed");
    mu_assert(MemeString_byteSize(AS_MMSTR_C(&s)) == 2, "trailing zeros should be stripped");
    mu_assert(memcmp(MemeString_byteData(AS_MMSTR_C(&s)), "AB", 2) == 0, "result should be AB");
    mmstrstk_uninit(&s);
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_split)
{
    mmvbstk_t vb;
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"a|b|c", 5);
    mmvbstk_t out[5];
    mmint_t out_count = 5;
    mmint_t search_index = 0;

    mmint_t rc = MemeVariableBuffer_split(AS_MMVB_C(&vb), (const mmbyte_t*)"|", 1,
        MemeFlag_KeepEmptyParts, out, &out_count, &search_index);
    mu_assert(rc == 0, "MemeVariableBuffer_split should succeed");
    mu_assert(out_count == 3, "should get 3 parts");

    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
    for (mmint_t i = 0; i < out_count; i++)
        MemeVariableBufferStack_unInit(&out[i], MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_stack_split_skip_empty)
{
    const mmbyte_t data[] = { '|', 'a', 0, 'b', '|', '|', 0xFF, '|' };
    const mmbyte_t delimiter = '|';
    mmvbstk_t source, parts[3];
    mmint_t count = 3, pos = 0;
    mu_check(MemeVariableBufferStack_initByBytes(&source, MMSTR__OBJ_SIZE, data, sizeof(data)) == 0);
    mu_check(MemeVariableBufferStack_split(&source, &delimiter, 1, MemeFlag_SkipEmptyParts,
        parts, MMSTR__OBJ_SIZE, &count, &pos) == 0);
    mu_check(count == 2 && pos == -1);
    mu_check(MemeVariableBuffer_size(AS_MMVB_C(&parts[0])) == 3);
    mu_check(memcmp(MemeVariableBuffer_data(AS_MMVB_C(&parts[0])), data + 1, 3) == 0);
    mu_check(MemeVariableBuffer_size(AS_MMVB_C(&parts[1])) == 1);
    mu_check(MemeVariableBuffer_data(AS_MMVB_C(&parts[1]))[0] == 0xFF);
    MemeVariableBuffer_dataWithNotConst(AS_MMVB(&parts[0]))[0] = 'x';
    mu_check(memcmp(MemeVariableBuffer_data(AS_MMVB_C(&source)), data, sizeof(data)) == 0);
    MemeVariableBufferStack_unInit(&parts[0], MMSTR__OBJ_SIZE);
    MemeVariableBufferStack_unInit(&parts[1], MMSTR__OBJ_SIZE);
    MemeVariableBufferStack_unInit(&source, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_storage_type)
{
    mmvbstk_t vb;
    MemeVariableBufferStack_init(&vb, MMSTR__OBJ_SIZE);
    MemeVariableBuffer_Storage_t st = MemeVariableBuffer_storageType(AS_MMVB_C(&vb));
    mu_assert(st != 0, "storage type should be valid (non-zero)");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_at)
{
    mmvbstk_t vb;
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"hello", 5);
    const mmbyte_t* p = MemeVariableBuffer_constAt(AS_MMVB_C(&vb), 1);
    mu_assert(p != NULL && *p == 'e', "at index 1 should be 'e'");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_data_not_const)
{
    mmvbstk_t vb;
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"test", 4);
    mmbyte_t* p = MemeVariableBuffer_dataWithNotConst(AS_MMVB(&vb));
    mu_assert(p != NULL, "non-const data should not be NULL");
    p[0] = 'T';
    mu_assert(MemeVariableBuffer_data(AS_MMVB_C(&vb))[0] == 'T', "modified byte should be 'T'");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_slice_normal)
{
    mmvbstk_t vb, out;
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"hello world", 11);
    mmint_t rc = MemeVariableBuffer_slice(AS_MMVB_C(&vb), 0, 5, &out, MMSTR__OBJ_SIZE);
    mu_assert(rc == 0, "slice[0,5) should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&out)) == 5, "slice[0,5) size should be 5");
    mu_assert(memcmp(MemeVariableBuffer_data(AS_MMVB_C(&out)), "hello", 5) == 0, "slice[0,5) == hello");
    MemeVariableBufferStack_unInit(&out, MMSTR__OBJ_SIZE);
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_slice_count_clamped)
{
    mmvbstk_t vb, out;
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"hello world", 11);
    mmint_t rc = MemeVariableBuffer_slice(AS_MMVB_C(&vb), 6, 100, &out, MMSTR__OBJ_SIZE);
    mu_assert(rc == 0, "slice[6,100) should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&out)) == 5, "slice[6,100) clamped to 5");
    mu_assert(memcmp(MemeVariableBuffer_data(AS_MMVB_C(&out)), "world", 5) == 0, "slice[6,100) == world");
    MemeVariableBufferStack_unInit(&out, MMSTR__OBJ_SIZE);
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_slice_pos_at_size)
{
    mmvbstk_t vb, out;
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"hello", 5);
    mmint_t rc = MemeVariableBuffer_slice(AS_MMVB_C(&vb), 5, 3, &out, MMSTR__OBJ_SIZE);
    mu_assert(rc == 0, "slice[pos==size] should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&out)) == 0, "slice[pos==size] should be empty");
    MemeVariableBufferStack_unInit(&out, MMSTR__OBJ_SIZE);
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_slice_pos_out_of_range)
{
    mmvbstk_t vb, out;
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"hello", 5);
    mmint_t rc = MemeVariableBuffer_slice(AS_MMVB_C(&vb), 10, 3, &out, MMSTR__OBJ_SIZE);
    mu_assert(rc == 0, "slice[pos>size] should return 0 (empty)");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&out)) == 0, "slice[pos>size] should be empty");
    MemeVariableBufferStack_unInit(&out, MMSTR__OBJ_SIZE);

    rc = MemeVariableBuffer_slice(AS_MMVB_C(&vb), -1, 3, &out, MMSTR__OBJ_SIZE);
    mu_assert(rc == 0, "slice[pos<0] should return 0 (empty)");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&out)) == 0, "slice[pos<0] should be empty");
    MemeVariableBufferStack_unInit(&out, MMSTR__OBJ_SIZE);
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_slice_count_zero)
{
    mmvbstk_t vb, out;
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"hello", 5);
    mmint_t rc = MemeVariableBuffer_slice(AS_MMVB_C(&vb), 2, 0, &out, MMSTR__OBJ_SIZE);
    mu_assert(rc == 0, "slice count=0 should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&out)) == 0, "slice count=0 should be empty");
    MemeVariableBufferStack_unInit(&out, MMSTR__OBJ_SIZE);
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_slice_reuse_initialized)
{
    mmvbstk_t vb, out;
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"hello world", 11);
    MemeVariableBufferStack_initByBytes(&out, MMSTR__OBJ_SIZE, (const mmbyte_t*)"old", 3);
    mmint_t rc = MemeVariableBuffer_slice(AS_MMVB_C(&vb), 6, 5, &out, 0);
    mu_assert(rc == 0, "slice with _object_size<=0 should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&out)) == 5, "reuse path size should be 5");
    mu_assert(memcmp(MemeVariableBuffer_data(AS_MMVB_C(&out)), "world", 5) == 0, "reuse path == world");
    MemeVariableBufferStack_unInit(&out, MMSTR__OBJ_SIZE);
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_slice_source_unchanged)
{
    mmvbstk_t vb, out;
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"hello", 5);
    MemeVariableBuffer_slice(AS_MMVB_C(&vb), 0, 3, &out, MMSTR__OBJ_SIZE);
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb)) == 5, "source size unchanged");
    mu_assert(memcmp(MemeVariableBuffer_data(AS_MMVB_C(&vb)), "hello", 5) == 0, "source content unchanged");
    MemeVariableBufferStack_unInit(&out, MMSTR__OBJ_SIZE);
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}


MU_TEST(test_varbuf_reverse_empty)
{
    mmvbstk_t vb;
    MemeVariableBufferStack_init(&vb, MMSTR__OBJ_SIZE);
    int rc = MemeVariableBuffer_reverse(AS_MMVB(&vb));
    mu_assert(rc == 0, "reverse of empty should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb)) == 0, "still empty");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_reverse_single_byte)
{
    mmvbstk_t vb;
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, (const mmbyte_t*)"", 1);
    int rc = MemeVariableBuffer_reverse(AS_MMVB(&vb));
    mu_assert(rc == 0, "reverse of single byte should succeed");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb)) == 1, "size should stay 1");
    mu_assert(MemeVariableBuffer_data(AS_MMVB_C(&vb))[0] == 0x01, "single byte unchanged");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_reverse_even)
{
    mmvbstk_t vb;
    const mmbyte_t src[] = { 0x01, 0x02, 0x03, 0x04 };
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, src, 4);
    int rc = MemeVariableBuffer_reverse(AS_MMVB(&vb));
    mu_assert(rc == 0, "reverse of 4 bytes should succeed");
    const mmbyte_t* d = MemeVariableBuffer_data(AS_MMVB_C(&vb));
    const mmbyte_t exp[] = { 0x04, 0x03, 0x02, 0x01 };
    mu_assert(memcmp(d, exp, 4) == 0, "even-length bytes reversed");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_reverse_odd)
{
    mmvbstk_t vb;
    const mmbyte_t src[] = { 0x01, 0x02, 0x03, 0x04, 0x05 };
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, src, 5);
    int rc = MemeVariableBuffer_reverse(AS_MMVB(&vb));
    mu_assert(rc == 0, "reverse of 5 bytes should succeed");
    const mmbyte_t* d = MemeVariableBuffer_data(AS_MMVB_C(&vb));
    const mmbyte_t exp[] = { 0x05, 0x04, 0x03, 0x02, 0x01 };
    mu_assert(memcmp(d, exp, 5) == 0, "odd-length bytes reversed, middle byte kept");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_reverse_binary_with_nul_ff)
{
    mmvbstk_t vb;
    const mmbyte_t src[] = { 0x00, 0xFF, 0x00, 0x7F, 0x80 };
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, src, 5);
    int rc = MemeVariableBuffer_reverse(AS_MMVB(&vb));
    mu_assert(rc == 0, "reverse of binary data should succeed");
    const mmbyte_t* d = MemeVariableBuffer_data(AS_MMVB_C(&vb));
    const mmbyte_t exp[] = { 0x80, 0x7F, 0x00, 0xFF, 0x00 };
    mu_assert(memcmp(d, exp, 5) == 0, "binary bytes with NUL/FF reversed correctly");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_reverse_medium_storage)
{
    mmvbstk_t vb;
    mmbyte_t src[32];
    for (int i = 0; i < 32; ++i)
        src[i] = (mmbyte_t)(31 - i);
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, src, 32);
    mu_assert(MemeVariableBuffer_storageType(AS_MMVB_C(&vb)) == mmvb_strg_medium,
        "32-byte buffer should be in medium storage");
    int rc = MemeVariableBuffer_reverse(AS_MMVB(&vb));
    mu_assert(rc == 0, "reverse of medium buffer should succeed");
    const mmbyte_t* d = MemeVariableBuffer_data(AS_MMVB_C(&vb));
    for (int i = 0; i < 32; ++i)
        mu_assert(d[i] == (mmbyte_t)i, "medium buffer reversed byte by byte");
    mu_assert(MemeVariableBuffer_size(AS_MMVB_C(&vb)) == 32, "size unchanged");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST(test_varbuf_reverse_twice_restores)
{
    mmvbstk_t vb;
    const mmbyte_t src[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0x01, 0x02 };
    MemeVariableBufferStack_initByBytes(&vb, MMSTR__OBJ_SIZE, src, 6);
    mu_assert(MemeVariableBuffer_reverse(AS_MMVB(&vb)) == 0, "first reverse should succeed");
    mu_assert(MemeVariableBuffer_reverse(AS_MMVB(&vb)) == 0, "second reverse should succeed");
    mu_assert(memcmp(MemeVariableBuffer_data(AS_MMVB_C(&vb)), src, 6) == 0,
        "double reverse restores original content");
    MemeVariableBufferStack_unInit(&vb, MMSTR__OBJ_SIZE);
}

MU_TEST_SUITE(test_meme_variable_buffer)
{
    MU_RUN_TEST(test_varbuf_init_empty);
    MU_RUN_TEST(test_varbuf_init_by_bytes);
    MU_RUN_TEST(test_varbuf_init_by_other);
    MU_RUN_TEST(test_varbuf_init_with_repeat);
    MU_RUN_TEST(test_varbuf_assign);
    MU_RUN_TEST(test_varbuf_append_with_byte);
    MU_RUN_TEST(test_varbuf_append_with_bytes);
    MU_RUN_TEST(test_varbuf_append_with_other);
    MU_RUN_TEST(test_varbuf_append_with_repeat_bytes);
    MU_RUN_TEST(test_varbuf_insert_with_bytes);
    MU_RUN_TEST(test_varbuf_clear);
    MU_RUN_TEST(test_varbuf_resize);
    MU_RUN_TEST(test_varbuf_resize_with_byte);
    MU_RUN_TEST(test_varbuf_remove);
    MU_RUN_TEST(test_varbuf_reserve);
    MU_RUN_TEST(test_varbuf_self_chop);
    MU_RUN_TEST(test_varbuf_index_of_byte);
    MU_RUN_TEST(test_varbuf_is_equal_other);
    MU_RUN_TEST(test_varbuf_release_to_string);
    MU_RUN_TEST(test_varbuf_release_to_string_trims_trailing_zeros);
    MU_RUN_TEST(test_varbuf_split);
    MU_RUN_TEST(test_varbuf_stack_split_skip_empty);
    MU_RUN_TEST(test_varbuf_storage_type);
    MU_RUN_TEST(test_varbuf_at);
    MU_RUN_TEST(test_varbuf_data_not_const);
    MU_RUN_TEST(test_varbuf_slice_normal);
    MU_RUN_TEST(test_varbuf_slice_count_clamped);
    MU_RUN_TEST(test_varbuf_slice_pos_at_size);
    MU_RUN_TEST(test_varbuf_slice_pos_out_of_range);
    MU_RUN_TEST(test_varbuf_slice_count_zero);
    MU_RUN_TEST(test_varbuf_slice_reuse_initialized);
    MU_RUN_TEST(test_varbuf_slice_source_unchanged);
    MU_RUN_TEST(test_varbuf_reverse_empty);
    MU_RUN_TEST(test_varbuf_reverse_single_byte);
    MU_RUN_TEST(test_varbuf_reverse_even);
    MU_RUN_TEST(test_varbuf_reverse_odd);
    MU_RUN_TEST(test_varbuf_reverse_binary_with_nul_ff);
    MU_RUN_TEST(test_varbuf_reverse_medium_storage);
    MU_RUN_TEST(test_varbuf_reverse_twice_restores);
}

#endif // TEST_MEME_VARIABLE_BUFFER_H_INCLUDED
