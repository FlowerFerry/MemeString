
#ifndef MEME_IMPL_VARIANT_H_INCLUDED
#define MEME_IMPL_VARIANT_H_INCLUDED

#include <mego/predef/symbol/static_assert.h>
#include <mego/predef/symbol/inline.h>
#include <mego/err/ec.h>
#include <meme/common.h>
#include <meme/variant_fwd.h>
#include <meme/string_fwd.h>
#include <meme/buffer_fwd.h>
#include <meme/variable_buffer_fwd.h>

#include <stdint.h>
#include <limits.h>
#include <assert.h>

MEME_EXTERN_C_SCOPE_START

#if INTPTR_MAX == INT32_MAX
#pragma pack(push, 4)
#endif
typedef union _MemeVariantData_t 
{
    mmbyte_t    b;
    char        c;
    wchar_t     wc;
    int64_t     i64;
    uint64_t    u64;
    double      d;
    mmstrstk_t  str;
    mmbufstk_t  buf;
    mmvbstk_t   vb;
    mmrune_t    r;
    void*       p;
} MemeVariantData_t;
#if INTPTR_MAX == INT32_MAX
#pragma pack(pop)
#endif

typedef struct _MemeVariant_t
{
    mmbyte_t reg_size : 7;
    mmbyte_t non_null : 1;
    uint16_t type;
    //struct {
    //    size_t __res__ : (sizeof(mmint_t) * CHAR_BIT - 25);
    //};
    MemeVariantData_t d;
} MemeVariant_t;

MEGO__STATIC_ASSERT(
    sizeof(MemeVariant_t) == MMVAR__OBJ_SIZE, 
    MemeVariantSizeMismatch,
    "MemeVariant_t size mismatch");
MEGO__STATIC_ASSERT(
    sizeof(MemeVariantData_t) == MMSTR__OBJ_SIZE, 
    MemeVariantDataSizeMismatch,
    "MemeVariantData_t size mismatch");

#ifndef MMVAR__MAX_OBJ_REG_SIZE
#define MMVAR__MAX_OBJ_REG_SIZE (0x7F)
#endif
#ifndef MMVAR__MAX_OBJ_BYTE_SIZE
#define MMVAR__MAX_OBJ_BYTE_SIZE (MMVAR__MAX_OBJ_REG_SIZE * sizeof(void*))
#endif

/*! Validate the object size declared by the caller (output storage capacity).
 *
 *  Values larger than this build's own footprint are accepted: only the local
 *  MMVAR__OBJ_SIZE layout is written and the extra bytes are left untouched.
 *  The footprint actually written is recorded in reg_size_ and must be read
 *  through MemeVariantImpl_checkObjFootprint().
 */
MG_CAPI_INLINE int
MemeVariantImpl_checkDeclaredObjSize(size_t _object_size)
{
    if (_object_size < MMVAR__OBJ_SIZE || _object_size > MMVAR__MAX_OBJ_BYTE_SIZE)
        return MGEC__INVAL;
    if ((_object_size % sizeof(void*)) != 0)
        return MGEC__INVAL;
    return 0;
}

/*! Reject objects produced by a build whose variant layout differs. */
MG_CAPI_INLINE int
MemeVariantImpl_checkObjFootprint(mmvar_cptr_t _obj)
{
    return _obj->reg_size == MMVAR__OBJ_REG_SIZE
        ? 0 : MGEC__OPNOTSUPP;
}

mmint_t MemeVariantImpl_basicNumberToInt (const MemeVariant_t* _var);
size_t  MemeVariantImpl_basicNumberToUInt(const MemeVariant_t* _var);

int64_t  MemeVariantImpl_basicNumberToInt64 (const MemeVariant_t* _var);
uint64_t MemeVariantImpl_basicNumberToUInt64(const MemeVariant_t* _var);

double  MemeVariantImpl_basicNumberToDouble(const MemeVariant_t* _var);

MEME_EXTERN_C_SCOPE_ENDED
#endif // !MEME_IMPL_VARIANT_H_INCLUDED
