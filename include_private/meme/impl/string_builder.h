
#ifndef MEME_IMPL_STRING_BUILDER_H_INCLUDED
#define MEME_IMPL_STRING_BUILDER_H_INCLUDED

#include <mego/predef/symbol/static_assert.h>
#include <meme/string_fwd.h>
#include <meme/string_memory.h>
#include <meme/string_builder_fwd.h>

#include <stdlib.h>
#include <assert.h>
#include <limits.h>

#include <cvector.h>
#undef  cvector_clib_malloc
#define cvector_clib_malloc  mmsmem_malloc
#undef  cvector_clib_calloc
#define cvector_clib_calloc  mmsmem_calloc
#undef  cvector_clib_realloc
#define cvector_clib_realloc mmsmem_realloc
#undef  cvector_clib_free
#define cvector_clib_free    mmsmem_free

//typedef MemeByte_t mmsbuilder_merge_type_t;
//enum {
//    mmsbuilder_merge_type__merge,
//};

typedef struct _MemeStringBuilder_Part_t
{
    //mmsbuilder_merge_type_t merge_type;
    mmstrstk_t str;
} MemeStringBuilder_Part_t, mmsbldr_part_t;

typedef struct _MemeStringBuilder_Format_t
{
    mmstrstk_t fmt;
} MemeStringBuilder_Format_t, mmsbldr_fmt_t;

struct _MemeStringBuilder_t 
{
    mmbyte_t reg_size_;
    /* Reuse the unused flag/padding in the first word. A count mismatch
     * (including counts wider than this field) forces a read-only scan. */
#if INTPTR_MAX == INT32_MAX
    uint16_t sized_parts_;
#else
    uint32_t sized_parts_;
#endif
    cvector_vector_type(mmsbldr_part_t) parts_;
    mmsbldr_fmt_t* fmt_;
    /* Former out_ slot. Older initializers and copies leave it zero. */
    size_t byte_size_plus_one_;
};

MEGO__STATIC_ASSERT(
    sizeof(struct _MemeStringBuilder_t) == MMSBLDR__OBJ_SIZE,
    MemeStringBuilderSizeMismatch,
    "MemeStringBuilder_t size is not equal to MMSBUILDER__OBJECT_SIZE");

int 
MemeStringBuilderPart_init(mmsbldr_part_t* _part);

int 
MemeStringBuilderPart_initByOther(mmsbldr_part_t* _part, const mmsbldr_part_t* _other);

void 
MemeStringBuilderPart_unInit(void* _part);

int
MemeStringBuilderFormat_initByOther(mmsbldr_fmt_t** _fmt, const mmsbldr_fmt_t* _other);

int
MemeStringBuilderFormat_unInit(mmsbldr_fmt_t** _fmt);

int
MemeStringBuilder_generateWithParts(mmsbldr_cptr_t _builder, mmstr_ptr_t _out);

#endif // MEME_IMPL_STRING_BUILDER_H_INCLUDED
