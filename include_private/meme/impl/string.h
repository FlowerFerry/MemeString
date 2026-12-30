
#ifndef MEME_IMPL_STRING_H_INCLUDED
#define MEME_IMPL_STRING_H_INCLUDED

#include "atomic_fwd.h"
#include "string_memory.h"

#include <mego/predef/symbol/inline.h>
#include <mego/predef/symbol/static_assert.h>
#include <mego/err/ec.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>
#include <assert.h>

#ifndef INTPTR_MAX
#error "INTPTR_MAX not defined"
#endif

#if INTPTR_MAX == INT16_MAX
#error "16-bit system not supported"
#endif

#if INTPTR_MAX == INT32_MAX
#  ifndef MMSTR_IMPLTYPE_BITS
#  define MMSTR_IMPLTYPE_BITS (4)
#  endif
#else
#  ifndef MMSTR_IMPLTYPE_BITS
#  define MMSTR_IMPLTYPE_BITS (CHAR_BIT)
#  endif
#endif

#ifndef MMSTR_SIZE_T_EFFECTIVE_BITS
#define MMSTR_SIZE_T_EFFECTIVE_BITS (sizeof(size_t) * CHAR_BIT - MMSTR_IMPLTYPE_BITS)
#endif

/**
 * Maximum byte length representable by the size_ bitfield shared by the
 * medium, large, user and view storage layouts.  The field is
 * MMSTR_SIZE_T_EFFECTIVE_BITS wide, so the ceiling is SIZE_MAX with the bits
 * reserved for the storage-type tag shifted out.
 */
#ifndef MMSTR__MAX_BYTE_SIZE
#define MMSTR__MAX_BYTE_SIZE (SIZE_MAX >> MMSTR_IMPLTYPE_BITS)
#endif

#ifndef MMSTR__MAX_REG_BYTE_SIZE
#define MMSTR__MAX_REG_BYTE_SIZE ((0xF) * sizeof(mmint_t))
#endif

#ifndef MMSTR__MIN_OBJ_REG_SIZE
/* A stack object needs one header byte (reg_size_), one pointer slot and the
 * size_/type_ footer.  Anything below three registers cannot describe this
 * type at all, so that is the structural floor for every *_t in this library
 * (string, buffer, variable_buffer and both view types). */
#define MMSTR__MIN_OBJ_REG_SIZE (3)
#endif

#ifndef MMSTR__MIN_OBJ_BYTE_SIZE
#define MMSTR__MIN_OBJ_BYTE_SIZE (sizeof(mmint_t) * MMSTR__MIN_OBJ_REG_SIZE)
#endif

MEGO__STATIC_ASSERT(
    MMSTR__OBJ_REG_SIZE >= MMSTR__MIN_OBJ_REG_SIZE, MemeStringObjRegSizeTooSmall,
    "MMSTR__OBJ_REG_SIZE must not drop below the structural minimum");

/*! Check the object size declared by the caller.
 *
 *  @param _object_size Byte size of the buffer the caller owns for the stack
 *                      object.
 *  @return 0 when the value can describe a stack object, MGEC__INVAL otherwise.
 *
 *  A value above MMSTR__OBJ_SIZE is accepted on purpose: this build writes only
 *  its own footprint and leaves the extra bytes untouched, which is what a
 *  caller that owns a larger buffer expects.  The footprint that was actually
 *  used is stored in reg_size_ (byte 0), and readers must go by that field
 *  rather than by the declared size.
 */
MG_CAPI_INLINE int
MemeStringImpl_checkDeclaredObjSize(size_t _object_size)
{
    if (_object_size < MMSTR__MIN_OBJ_BYTE_SIZE || _object_size > MMSTR__MAX_REG_BYTE_SIZE)
        return MGEC__INVAL;
    if ((_object_size % sizeof(mmint_t)) != 0)
        return MGEC__INVAL;
    return 0;
}

MEME_EXTERN_C_SCOPE_START

typedef struct _MemeStringLarge_RefCounted_t 
{
	volatile MemeAtomicInteger_t count_;
	
	//! point to the real buffer; 
	//! In some cases, set aside a pre-buffer to avoid reallocation
	MemeByte_t * real_;	

	//MemeString_MallocFunction_t* malloc_fn_;
	//MemeString_FreeFunction_t* free_fn_;
} MemeStringLarge_RefCounted_t;

typedef struct _MemeStringUser_RefCounted_t
{
	volatile MemeAtomicInteger_t count_;

	void* user_data_;
	MemeString_UserObjectDestruct_t* destruct_fn_;
	MemeString_UserObjectData_t* data_fn_;

	//MemeString_MallocFunction_t* malloc_fn_;
	//MemeString_FreeFunction_t* free_fn_;
} MemeStringUser_RefCounted_t;

typedef MemeInteger_t MemeString_ImplType_t;
enum _MemeString_ImplType_t {
	MemeString_ImplType_none		= 1,
	MemeString_ImplType_small		= 0,
	MemeString_ImplType_medium		= MemeString_StorageType_medium,
	MemeString_ImplType_large		= MemeString_StorageType_large,
	MemeString_ImplType_view		= MemeString_UnsafeStorageType_view,
	MemeString_ImplType_user		= MemeString_StorageType_user
};
typedef MemeString_ImplType_t mmstr_impltype_e;
enum {
    mmstr_impltype_none   = MemeString_ImplType_none,
    mmstr_impltype_small  = MemeString_ImplType_small,
    mmstr_impltype_medium = MemeString_ImplType_medium,
	mmstr_impltype_large  = MemeString_ImplType_large,
    mmstr_impltype_view   = MemeString_ImplType_view,
    mmstr_impltype_user   = MemeString_ImplType_user
};

typedef struct _MemeStringUser_t
{
	struct {
#if   INTPTR_MAX == INT32_MAX
		size_t reg_size_ : 4;
#elif INTPTR_MAX == INT64_MAX
        size_t reg_size_ : 4;
        size_t __reserved1__ : 4;
#endif
		size_t offset_ : MMSTR_SIZE_T_EFFECTIVE_BITS;
	};
	MemeStringUser_RefCounted_t* ref_;
	struct {
		size_t size_ : MMSTR_SIZE_T_EFFECTIVE_BITS;
		size_t type_ : MMSTR_IMPLTYPE_BITS;
	};
} MemeStringUser_t;

typedef struct _MemeStringMedium_t
{
	struct {
#if   INTPTR_MAX == INT32_MAX
		size_t reg_size_ : 4;
#elif INTPTR_MAX == INT64_MAX
        size_t reg_size_ : 4;
        size_t front_capacity_ : 4;
#endif
		size_t capacity_ : MMSTR_SIZE_T_EFFECTIVE_BITS;
	};
	MemeByte_t* real_;
	struct {
		size_t size_ : MMSTR_SIZE_T_EFFECTIVE_BITS;
		size_t type_ : MMSTR_IMPLTYPE_BITS;
	};
} MemeStringMedium_t;

//#ifndef MMS__GET_MEDIUM_FRONT_CAPACITY_MAX_VALUE
//#define MMS__GET_MEDIUM_FRONT_CAPACITY_MAX_VALUE ((1 << sizeof(size_t)) - sizeof(size_t))
//#endif 

#ifndef MMSTR__GET_MEDIUM_FRONT_CAP_MAX_SIZE
#if INTPTR_MAX == INT64_MAX
#define MMSTR__GET_MEDIUM_FRONT_CAP_MAX_SIZE (15)
#else
#define MMSTR__GET_MEDIUM_FRONT_CAP_MAX_SIZE ( 0)
#endif
#endif 

typedef struct _MemeStringLarge_t
{
	struct {
#if   INTPTR_MAX == INT32_MAX
		size_t reg_size_ : 4;
#elif INTPTR_MAX == INT64_MAX
		size_t reg_size_ : 4;
		size_t __reserved1__ : 4;
#endif
		size_t offset_ : MMSTR_SIZE_T_EFFECTIVE_BITS;
	};
	MemeStringLarge_RefCounted_t * ref_;
	struct {
		size_t size_ : MMSTR_SIZE_T_EFFECTIVE_BITS;
		size_t type_ : MMSTR_IMPLTYPE_BITS;
	};
} MemeStringLarge_t;

typedef struct _MemeStringSmall_t
{
	mmbyte_t reg_size_ : 4;
	union {
		uint8_t buffer_[MMSTR__OBJ_SIZE - 1];

		struct {
#if   INTPTR_MAX == INT32_MAX
			mmbyte_t __reserved1__[MMSTR__OBJ_SIZE - 2];
			mmbyte_t capacity_ : 4;
			mmbyte_t type_ : 4;
#elif INTPTR_MAX == INT64_MAX
			mmbyte_t __reserved1__[MMSTR__OBJ_SIZE - 3];
			mmbyte_t capacity_;
            mmbyte_t type_;
#endif
		};
	};
} MemeStringSmall_t;

typedef struct _MemeStringNone_t
{
	mmbyte_t reg_size_ : 4;
	struct {
		mmbyte_t __reserved1__[MMSTR__OBJ_SIZE - 2];
#if INTPTR_MAX == INT32_MAX
		mmbyte_t __reserved2__ : 4;
		mmbyte_t type_ : 4;
#elif INTPTR_MAX == INT64_MAX
		mmbyte_t type_;
#endif
	};
} MemeStringNone_t;

typedef struct _MemeStringViewUnsafe_t
{
	mmbyte_t reg_size_ : 4;
	struct {
		uint8_t __reserved1__[sizeof(void*) - 1];
	};
	const uint8_t* data_;
	struct {
		size_t size_ : MMSTR_SIZE_T_EFFECTIVE_BITS;
		size_t type_ : MMSTR_IMPLTYPE_BITS;
	};
} MemeStringViewUnsafe_t;

struct _MemeString_t
{
	union {
		MemeStringNone_t       none_;
		MemeStringSmall_t      small_;
		MemeStringMedium_t     medium_;
		MemeStringLarge_t      large_;
		MemeStringUser_t       user_;
		MemeStringViewUnsafe_t viewUnsafe_;
	};
};

//#ifndef MMS__GET_SMALL_BUFFER_SIZE
//#define MMS__GET_SMALL_BUFFER_SIZE (sizeof(MemeStringSmall_t) - 2)
//#endif

//#ifndef MMSTR__GET_SMALL_BUF_SIZE
//#define MMSTR__GET_SMALL_BUF_SIZE  (sizeof(MemeStringSmall_t) - 2)
//#endif

#ifndef MMSTR__GET_SMALL_BUF_MAX_SIZE
#if   INTPTR_MAX == INT32_MAX
#define MMSTR__GET_SMALL_BUF_MAX_SIZE (sizeof(MemeStringSmall_t) - 2)
#elif INTPTR_MAX == INT64_MAX
#define MMSTR__GET_SMALL_BUF_MAX_SIZE (sizeof(MemeStringSmall_t) - 3)
#endif
#endif

//#ifndef MMS__GET_TYPE
////! @deprecated This macro is deprecated
//#define MMS__GET_TYPE(S) ((S)->none_.type_)
//#endif 

#ifndef MMSTR__GET_IMPLTYPE
#define MMSTR__GET_IMPLTYPE(S) ((S)->none_.type_)
#endif 

MEGO__STATIC_ASSERT(
	sizeof(struct _MemeString_t) == MMSTR__OBJ_SIZE, MemeStringSizeMismatch, "MemeString_t size mismatch");
MEGO__STATIC_ASSERT(
	sizeof(MemeRune_t) == 8, MemeRuneSizeMismatch, "MemeRune_t size is mismatch");
MEGO__STATIC_ASSERT(
	sizeof(MemeRuneIndex_t) == (sizeof(void*) * 2), MemeRuneIndexSizeMismatch, "MemeRuneIndex_t size mismatch");

const uint8_t* 
MemeStringImpl_default();

MG_CAPI_INLINE mmstr_impltype_e mmstrimpl_strgtype_to_impltype(mmstr_strg_e _strg)
{
	switch (_strg) {
	case mmstr_strg_none:
        return mmstr_impltype_none;
    case mmstr_strg_small:
        return mmstr_impltype_small;
	default:
		return (mmstr_impltype_e)_strg;
	}
}

MG_CAPI_INLINE mmstr_strg_e mmstrimpl_impltype_to_strgtype(mmstr_impltype_e _strg)
{
    switch (_strg) {
    case mmstr_impltype_none:
        return mmstr_strg_none;
    case mmstr_impltype_small:
        return mmstr_strg_small;
    default:
        return (mmstr_strg_e)_strg;
    }
}

MemeString_ImplType_t
MemeStringImpl_initSuggestType(
	MemeInteger_t _len,
	MemeString_ImplType_t _user_suggest);

int 
MemeStringImpl_isModifiableType(MemeString_ImplType_t _type);

MG_CAPI_INLINE int MemeStringImpl_objRegSize(mmstr_cptr_t _str)
{
	return _str->none_.reg_size_;
}

MG_CAPI_INLINE int MemeStringImpl_objByteSize(mmstr_cptr_t _str)
{
    return _str->none_.reg_size_ * sizeof(mmint_t);
}

/*! Footprint check for objects this build did not create.
 *
 *  A footprint other than MMSTR__OBJ_SIZE means the object was produced by a
 *  build with a wider layout: the tier offsets of that layout are not known
 *  here, so callers must reject it instead of parsing it as their own.
 */
MG_CAPI_INLINE int MemeStringImpl_checkObjFootprint(mmstr_cptr_t _str)
{
    return MemeStringImpl_objByteSize(_str) == MMSTR__OBJ_SIZE ? 0 : MGEC__OPNOTSUPP;
}

//int
//MemeStringImpl_dumpToModifiable(const MemeStringStack_t* _s, MemeStringStack_t* _out);

//! @param _s must be initialized
int
MemeStringImpl_capacityExpansionWithModifiable(MemeStringStack_t* _s, MemeInteger_t _minSizeRequest);

/* Non-overlapping pattern and output, total is a positive multiple of len. */
MG_CAPI_INLINE void MemeStringImpl_fillRepeat(mmbyte_t* dst, const mmbyte_t* pattern, size_t len, size_t total)
{
	if (len == 1) {
		memset(dst, *pattern, total);
		return;
	}
	memcpy(dst, pattern, len);
	size_t written = len;
	while (written < total) {
		/* Copy at most the initialized prefix so the ranges never overlap. */
		size_t remaining = total - written;
		size_t chunk = written < remaining ? written : remaining;
		memcpy(dst + written, dst, chunk);
		written += chunk;
	}
}

//! @param _s must be initialized
void
MemeStringImpl_setDataOffset(MemeStringStack_t* _s, MemeInteger_t _offset);

//! @param _s must be initialized
void
MemeStringImpl_shrinkTailZero(MemeStringStack_t* _s);

//! @param _s must be initialized
MemeByte_t* 
MemeStringImpl_forcedData(MemeStringStack_t* _s);




/*
 * Inline accessors for internal use only.
 *
 * The public MemeString_byteSize / MemeString_byteData are dllexport'ed and
 * __stdcall, so every call from inside the DLL still crosses an export
 * boundary and cannot be inlined.  Measured on this host: byteSize 2.4 ns,
 * byteData 1.7 ns per call.  With 241 call sites inside src/, that is pure
 * overhead on every string operation.
 *
 * These MG_CAPI_INLINE twins compile away at the call site.  The exported
 * functions keep their exact signature and forward to these, so the ABI and
 * the public behaviour are unchanged.
 *
 * Byte-range consumers can request both fields in a single dispatch.
 * Pointer-only callers pass a constant NULL to omit the length read.
 */
MG_CAPI_INLINE MemeInteger_t MemeStringImpl_byteSize(MemeString_Const_t _s)
{
	switch (MMSTR__GET_IMPLTYPE(_s)) {
	case MemeString_ImplType_small:
		return (MemeInteger_t)(MMSTR__GET_SMALL_BUF_MAX_SIZE - _s->small_.capacity_);
	case MemeString_ImplType_medium:
		return _s->medium_.size_;
	case MemeString_ImplType_large:
		return _s->large_.size_;
	case MemeString_ImplType_view:
		return _s->viewUnsafe_.size_;
	case MemeString_ImplType_user:
		return _s->user_.size_;
	default:
		return 0;
	}
}

MG_CAPI_INLINE const MemeByte_t* MemeStringImpl_byteDataAndSize(
	MemeString_Const_t _s, MemeInteger_t* _size)
{
	const int type = MMSTR__GET_IMPLTYPE(_s);
	if (type == MemeString_ImplType_small) {
		if (_size) *_size = MMSTR__GET_SMALL_BUF_MAX_SIZE - _s->small_.capacity_;
		return _s->small_.buffer_;
	}
	if (type == MemeString_ImplType_large) {
		if (_size) *_size = _s->large_.size_;
		return _s->large_.ref_->real_ + _s->large_.offset_;
	}
	if (type == MemeString_ImplType_user) {
		const char* p = _s->user_.ref_->data_fn_(_s->user_.ref_->user_data_);
		if (_size) *_size = _s->user_.size_;
		return p ? (const MemeByte_t*)(p + _s->user_.offset_)
		         : MemeStringImpl_default();
	}
	if (type == MemeString_ImplType_medium) {
		if (_size) *_size = _s->medium_.size_;
		/* MemeStringMedium_constData: real_ + frontCapacity */
#if INTPTR_MAX == INT32_MAX
		return _s->medium_.real_;
#else
		return _s->medium_.real_ + _s->medium_.front_capacity_;
#endif
	}
	if (type == MemeString_ImplType_view) {
		if (_size) *_size = _s->viewUnsafe_.size_;
		return _s->viewUnsafe_.data_;
	}
	if (_size) *_size = 0;
	return MemeStringImpl_default();
}

MG_CAPI_INLINE const MemeByte_t* MemeStringImpl_byteData(MemeString_Const_t _s)
{
	return MemeStringImpl_byteDataAndSize(_s, NULL);
}

MEME_EXTERN_C_SCOPE_ENDED
#endif // !MEME_IMPL_STRING_H_INCLUDED
