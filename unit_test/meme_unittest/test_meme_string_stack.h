#ifndef TEST_MEME_STRING_STACK_H_INCLUDED
#define TEST_MEME_STRING_STACK_H_INCLUDED

#include <minunit.h>
#include "test_shared.h"

#include <meme/unsafe/string_view.h>
#include <meme/unsafe/buffer_view.h>

/* ---------------------------------------------------------------------------
 * Object-size contract for the stack objects
 *
 * Every stack type (string, buffer, variable_buffer, string_view, buffer_view)
 * shares one layout: reg_size_ in byte 0, a pointer slot at offset 8 and the
 * size_/type_ footer at the end.  The _object_size argument tells the callee
 * how many bytes the caller owns for the object:
 *
 *   - it must be at least MMSTR__MIN_OBJ_BYTE_SIZE, the smallest layout that
 *     can hold the header, the pointer and the footer;
 *   - it must be a whole number of registers (sizeof(mmint_t));
 *   - a larger value is accepted: only this build's own footprint is written
 *     and the extra bytes are left untouched.
 *
 * The footprint that was actually written is recorded in reg_size_, so an
 * object whose reg_size_ is not this build's own came from a build with a
 * different layout and is rejected instead of being read at the wrong offsets.
 *
 * All cases are expressed relative to the build's own layout so they hold on
 * 32-bit (12-byte object, 4-byte register) as well as on 64-bit.
 * ------------------------------------------------------------------------- */

#define OBJ_SIZE_TOO_SMALL  (MMSTR__OBJ_SIZE - sizeof(mmint_t))
#define OBJ_SIZE_UNALIGNED  (MMSTR__OBJ_SIZE + 1)
#define OBJ_SIZE_LARGER     (MMSTR__OBJ_SIZE + sizeof(mmint_t))
#define OBJ_SIZE_TOO_BIG    (200)
#define GUARDED_SIZE        (OBJ_SIZE_LARGER + sizeof(mmint_t))

typedef struct {
    unsigned char pre[16];
    unsigned char obj[GUARDED_SIZE];
    unsigned char post[16];
} guarded_t;

static void guarded_fill(guarded_t* g, unsigned char v)
{
    memset(g, v, sizeof(*g));
}

/* True when obj[from .. to) still holds the fill value. */
static int guarded_tail_intact(const guarded_t* g, unsigned char v, int from, int to)
{
    int i;
    for (i = from; i < to; ++i) {
        if (g->obj[i] != v)
            return 0;
    }
    return 1;
}

MU_TEST(test_obj_size_init_rejects_impossible_sizes)
{
    guarded_t g;

    guarded_fill(&g, 0xAA);
    mu_assert(MemeStringStack_init((mmsstk_t*)g.obj, 0) == MGEC__INVAL,
        "a zero object size must be rejected");
    mu_assert(guarded_tail_intact(&g, 0xAA, 0, GUARDED_SIZE),
        "a rejected object size must not write the object");

    guarded_fill(&g, 0xAA);
    mu_assert(MemeStringStack_init((mmsstk_t*)g.obj, OBJ_SIZE_TOO_SMALL) == MGEC__INVAL,
        "an object size below the 3-register floor must be rejected");
    mu_assert(guarded_tail_intact(&g, 0xAA, 0, GUARDED_SIZE),
        "a rejected object size must not write the object");

    guarded_fill(&g, 0xAA);
    mu_assert(MemeStringStack_init((mmsstk_t*)g.obj, OBJ_SIZE_UNALIGNED) == MGEC__INVAL,
        "an object size that is not a whole number of registers must be rejected");

    guarded_fill(&g, 0xAA);
    mu_assert(MemeStringStack_init((mmsstk_t*)g.obj, OBJ_SIZE_TOO_BIG) == MGEC__INVAL,
        "an object size beyond the reg_size_ range must be rejected");
    mu_assert(guarded_tail_intact(&g, 0xAA, 0, GUARDED_SIZE),
        "a rejected object size must not write the object");
}

MU_TEST(test_obj_size_init_accepts_canonical_and_larger)
{
    guarded_t g;

    guarded_fill(&g, 0xAA);
    mu_assert(MemeStringStack_init((mmsstk_t*)g.obj, MMSTR__OBJ_SIZE) == 0,
        "the canonical size must be accepted");
    mu_assert(MemeStringStack_regSize((const mmstrstk_t*)g.obj) == MMSTR__OBJ_REG_SIZE,
        "reg_size_ must record this build's footprint");

    /* A caller may own more room than this build uses; the extra bytes are
     * left untouched so a wider layout in another build can rely on them. */
    guarded_fill(&g, 0xAA);
    mu_assert(MemeStringStack_init((mmsstk_t*)g.obj, OBJ_SIZE_LARGER) == 0,
        "a size larger than this build's footprint must be accepted");
    mu_assert(MemeStringStack_regSize((const mmstrstk_t*)g.obj) == MMSTR__OBJ_REG_SIZE,
        "reg_size_ must stay at this build's footprint, not at the size passed in");
    mu_assert(guarded_tail_intact(&g, 0xAA, MMSTR__OBJ_SIZE, GUARDED_SIZE),
        "the bytes beyond the footprint must not be touched");
}

MU_TEST(test_obj_size_larger_buffer_roundtrip)
{
    guarded_t g;

    guarded_fill(&g, 0xAA);
    mu_assert(MemeStringStack_init((mmsstk_t*)g.obj, 32) == 0,
        "a 32-byte caller buffer must be accepted by init");
    mu_assert(MemeStringStack_regSize((const mmstrstk_t*)g.obj) == MMSTR__OBJ_REG_SIZE,
        "init must record this build's own footprint, not the declared 32");
    mu_assert(guarded_tail_intact(&g, 0xAA, MMSTR__OBJ_SIZE, GUARDED_SIZE),
        "init must leave the extra 8 bytes untouched");
    mu_assert(MemeStringStack_unInit((mmsstk_t*)g.obj, 32) == 0,
        "unInit with the same declared 32 must work on a 24-byte footprint");

    guarded_fill(&g, 0xAA);
    mu_assert(MemeStringStack_initByU8bytes((mmsstk_t*)g.obj, 32,
                  (const MemeByte_t*)"hello", 5) == 0,
        "initByU8bytes must accept the larger caller buffer");
    mu_assert(MemeString_byteSize(AS_MMSTR_C(g.obj)) == 5,
        "the payload must be written into the local footprint");
    mu_assert(guarded_tail_intact(&g, 0xAA, MMSTR__OBJ_SIZE, GUARDED_SIZE),
        "initByU8bytes must leave the extra 8 bytes untouched");
    mu_assert(MemeStringStack_unInit((mmsstk_t*)g.obj, 32) == 0,
        "unInit must accept the larger declared size");
}

MU_TEST(test_obj_size_foreign_source_rejected)
{
    mmstrstk_t src;
    guarded_t g;

    init_cstr(&src, "hello");
    ((unsigned char*)&src)[0] = (unsigned char)(MMSTR__OBJ_REG_SIZE + 1);

    guarded_fill(&g, 0xAA);
    mu_assert(MemeStringStack_initByOther((mmsstk_t*)g.obj, MMSTR__OBJ_SIZE, AS_MMSTR_C(&src)) == MGEC__OPNOTSUPP,
        "initByOther must reject a foreign-footprint source");
    mu_assert(guarded_tail_intact(&g, 0xAA, 0, GUARDED_SIZE),
        "rejected initByOther must not write the output");

    guarded_fill(&g, 0xAA);
    mu_assert(MemeStringStack_init((mmsstk_t*)g.obj, MMSTR__OBJ_SIZE) == 0,
        "target init for assign must succeed");
    mu_assert(MemeStringStack_assign((mmsstk_t*)g.obj, MMSTR__OBJ_SIZE, AS_MMSTR_C(&src)) == MGEC__OPNOTSUPP,
        "assign must reject a foreign-footprint source");
    mu_assert(MemeStringStack_unInit((mmsstk_t*)g.obj, MMSTR__OBJ_SIZE) == 0,
        "a rejected assign must leave the target destroyable");

    guarded_fill(&g, 0xAA);
    mu_assert(MemeStringViewUnsafeStack_initByOther((MemeStringStack_t*)g.obj,
                  MMSTR__OBJ_SIZE, &src) == MGEC__OPNOTSUPP,
        "view initByOther must reject a foreign-footprint source");
    mu_assert(guarded_tail_intact(&g, 0xAA, 0, GUARDED_SIZE),
        "rejected view initByOther must not write the output");

    {
        mmbufstk_t bsrc;
        mu_assert(MemeBufferStack_initByBytes(&bsrc, MMSTR__OBJ_SIZE,
                      (const MemeByte_t*)"hi", 2) == 0,
            "buffer source init must succeed");
        ((unsigned char*)&bsrc)[0] = (unsigned char)(MMSTR__OBJ_REG_SIZE + 1);
        guarded_fill(&g, 0xAA);
        mu_assert(MemeBufferStack_initByOther((mmbufstk_t*)g.obj, MMSTR__OBJ_SIZE, &bsrc) == MGEC__OPNOTSUPP,
            "buffer initByOther must reject a foreign-footprint source");
        mu_assert(guarded_tail_intact(&g, 0xAA, 0, GUARDED_SIZE),
            "rejected buffer initByOther must not write the output");
    }

    {
        mmvbstk_t vsrc;
        mu_assert(MemeVariableBufferStack_initByBytes(&vsrc, MMSTR__OBJ_SIZE,
                      (const MemeByte_t*)"hi", 2) == 0,
            "variable buffer source init must succeed");
        ((unsigned char*)&vsrc)[0] = (unsigned char)(MMSTR__OBJ_REG_SIZE + 1);
        guarded_fill(&g, 0xAA);
        mu_assert(MemeVariableBufferStack_initByOther((mmvbstk_t*)g.obj, MMSTR__OBJ_SIZE, &vsrc) == MGEC__OPNOTSUPP,
            "variable buffer initByOther must reject a foreign-footprint source");
        mu_assert(guarded_tail_intact(&g, 0xAA, 0, GUARDED_SIZE),
            "rejected variable buffer initByOther must not write the output");
    }
}

MU_TEST(test_obj_size_conditional_and_hex_reject_bad_size)
{
    mmstrstk_t src;
    guarded_t g;
    const uint8_t hexs[1] = { 0 };

    init_cstr(&src, "hello");

    guarded_fill(&g, 0xAA);
    mu_assert(MemeStringStack_initAndConditionalConvert((mmstrstk_t*)g.obj, 1, AS_MMSTR_C(&src)) == MGEC__INVAL,
        "conditional convert with size=1 must be rejected");
    mu_assert(guarded_tail_intact(&g, 0xAA, 0, GUARDED_SIZE),
        "rejected conditional convert must not write the output");

    guarded_fill(&g, 0xAA);
    mu_assert(MemeStringStack_initWithHexadecimals((mmsstk_t*)g.obj, 1, NULL, 0, hexs, 0) == MGEC__INVAL,
        "empty hexadecimal construction with size=1 must be rejected");
    mu_assert(guarded_tail_intact(&g, 0xAA, 0, GUARDED_SIZE),
        "rejected hexadecimal construction must not write the output");

    mmstrstk_uninit(&src);
}

MU_TEST(test_obj_size_assign_rejects_impossible_sizes)
{
    guarded_t g;
    mmstrstk_t src;

    init_cstr(&src, "hello");

    /* the target of assign must be an initialised object */
    mu_assert(MemeStringStack_init((mmsstk_t*)g.obj, MMSTR__OBJ_SIZE) == 0,
        "the target must be initialisable");

    mu_assert(MemeStringStack_assign((mmsstk_t*)g.obj, OBJ_SIZE_TOO_SMALL, AS_MMSTR_C(&src)) == MGEC__INVAL,
        "a size below the structural floor must be rejected by assign");
    mu_assert(MemeString_byteSize(AS_MMSTR_C(&g.obj)) == 0,
        "a rejected assign must leave the target untouched");

    mu_assert(MemeStringStack_assign((mmsstk_t*)g.obj, MMSTR__OBJ_SIZE, AS_MMSTR_C(&src)) == 0,
        "assign with the canonical size must succeed");
    mu_assert(MemeString_byteSize(AS_MMSTR_C(&g.obj)) == 5,
        "assign must copy the payload");

    mmstrstk_uninit(&src);
}

MU_TEST(test_foreign_footprint_is_rejected)
{
    guarded_t g;
    mmstrstk_t src;

    init_cstr(&src, "hello");

    /* Pretend the object came from a build whose layout uses one more register:
     * reg_size_ says so while this build can only address its own footprint. */
    guarded_fill(&g, 0xAA);
    g.obj[0] = (unsigned char)(MMSTR__OBJ_REG_SIZE + 1);

    mu_assert(MemeStringStack_unInit((mmsstk_t*)g.obj, OBJ_SIZE_LARGER) == MGEC__OPNOTSUPP,
        "unInit must reject a foreign footprint");
    mu_assert(MemeStringStack_reset((mmsstk_t*)g.obj, OBJ_SIZE_LARGER) == MGEC__OPNOTSUPP,
        "reset must reject a foreign footprint");
    mu_assert(MemeStringStack_assign((mmsstk_t*)g.obj, OBJ_SIZE_LARGER, AS_MMSTR_C(&src)) == MGEC__OPNOTSUPP,
        "assign must reject a foreign footprint");
    mu_assert(guarded_tail_intact(&g, 0xAA, 1, GUARDED_SIZE),
        "a rejected foreign object must leave the rest of the object alone");

    mmstrstk_uninit(&src);
}

MU_TEST(test_get_init_object_clamps)
{
    mmstrstk_t s = mmstrstk_get_init_v0(OBJ_SIZE_TOO_SMALL);

    mu_assert(MemeString_storageType(AS_MMSTR_C(&s)) == MemeString_StorageType_small,
        "a rejected size must still hand back a usable object");
    mu_assert(MemeString_byteSize(AS_MMSTR_C(&s)) == 0,
        "the clamped object must start empty");
    mmstrstk_uninit(&s);
}

MU_TEST(test_obj_size_buffer_family)
{
    guarded_t g;

    guarded_fill(&g, 0xAA);
    mu_assert(MemeBufferStack_init((mmbufstk_t*)g.obj, OBJ_SIZE_TOO_SMALL) == MGEC__INVAL,
        "MemeBufferStack_init must reject a size below the floor");
    mu_assert(MemeBufferStack_initByBytes((mmbufstk_t*)g.obj, OBJ_SIZE_TOO_SMALL,
                  (const MemeByte_t*)"ab", 2) == MGEC__INVAL,
        "MemeBufferStack_initByBytes must reject a size below the floor");
    mu_assert(guarded_tail_intact(&g, 0xAA, 0, GUARDED_SIZE),
        "a rejected buffer call must not write the object");

    mu_assert(MemeBufferStack_initByBytes((mmbufstk_t*)g.obj, MMSTR__OBJ_SIZE,
                  (const MemeByte_t*)"ab", 2) == 0,
        "MemeBufferStack_initByBytes must accept the canonical size");
    mmbufstk_uninit((mmbufstk_t*)g.obj, MMSTR__OBJ_SIZE);
}

MU_TEST(test_obj_size_variable_buffer_family)
{
    guarded_t g;
    MemeVariableBufferStack_t src;

    mu_assert(MemeVariableBufferStack_init(&src, MMSTR__OBJ_SIZE) == 0,
        "variable buffer init must accept the canonical size");

    guarded_fill(&g, 0xAA);
    mu_assert(MemeVariableBufferStack_init((mmvbstk_t*)g.obj, OBJ_SIZE_TOO_SMALL) == MGEC__INVAL,
        "MemeVariableBufferStack_init must reject a size below the floor");
    mu_assert(MemeVariableBufferStack_initByBytes((mmvbstk_t*)g.obj, OBJ_SIZE_TOO_SMALL,
                  (const MemeByte_t*)"ab", 2) == MGEC__INVAL,
        "MemeVariableBufferStack_initByBytes must reject a size below the floor");
    mu_assert(MemeVariableBufferStack_initByOther((mmvbstk_t*)g.obj, OBJ_SIZE_TOO_SMALL, &src) == MGEC__INVAL,
        "MemeVariableBufferStack_initByOther must reject a size below the floor");
    mu_assert(guarded_tail_intact(&g, 0xAA, 0, GUARDED_SIZE),
        "rejected variable buffer calls must not write the object");

    MemeVariableBufferStack_unInit(&src, MMSTR__OBJ_SIZE);
}

MU_TEST(test_obj_size_view_families)
{
    guarded_t g;

    guarded_fill(&g, 0xAA);
    mu_assert(MemeStringViewUnsafeStack_init((MemeStringStack_t*)g.obj, OBJ_SIZE_TOO_SMALL,
                  (const uint8_t*)"xy", 2) == MGEC__INVAL,
        "MemeStringViewUnsafeStack_init must reject a size below the floor");
    mu_assert(guarded_tail_intact(&g, 0xAA, 0, GUARDED_SIZE),
        "a rejected string view must not write the object");
    mu_assert(MemeStringViewUnsafeStack_init((MemeStringStack_t*)g.obj, MMSTR__OBJ_SIZE,
                  (const uint8_t*)"xy", 2) == 0,
        "MemeStringViewUnsafeStack_init must accept the canonical size");

    guarded_fill(&g, 0xAA);
    mu_assert(MemeBufferViewUnsafeStack_init((mmbufstk_t*)g.obj, OBJ_SIZE_TOO_SMALL,
                  (const MemeByte_t*)"xy", 2) == MGEC__INVAL,
        "MemeBufferViewUnsafeStack_init must reject a size below the floor");
    mu_assert(guarded_tail_intact(&g, 0xAA, 0, GUARDED_SIZE),
        "a rejected buffer view must not write the object");
    mu_assert(MemeBufferViewUnsafeStack_init((mmbufstk_t*)g.obj, MMSTR__OBJ_SIZE,
                  (const MemeByte_t*)"xy", 2) == 0,
        "MemeBufferViewUnsafeStack_init must accept the canonical size");
}

MU_TEST_SUITE(test_meme_string_stack)
{
    MU_RUN_TEST(test_obj_size_init_rejects_impossible_sizes);
    MU_RUN_TEST(test_obj_size_init_accepts_canonical_and_larger);
    MU_RUN_TEST(test_obj_size_larger_buffer_roundtrip);
    MU_RUN_TEST(test_obj_size_foreign_source_rejected);
    MU_RUN_TEST(test_obj_size_conditional_and_hex_reject_bad_size);
    MU_RUN_TEST(test_obj_size_assign_rejects_impossible_sizes);
    MU_RUN_TEST(test_foreign_footprint_is_rejected);
    MU_RUN_TEST(test_get_init_object_clamps);
    MU_RUN_TEST(test_obj_size_buffer_family);
    MU_RUN_TEST(test_obj_size_variable_buffer_family);
    MU_RUN_TEST(test_obj_size_view_families);
}

#endif // TEST_MEME_STRING_STACK_H_INCLUDED
