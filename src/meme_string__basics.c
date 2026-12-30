
#include <meme/string.h>
#include <meme/utf/u8rune.h>
#include <meme/rune.h>
#include <meme/impl/string.h>
#include <meme/impl/string_p__user.h>
#include <meme/impl/string_p__small.h>
#include <meme/impl/string_p__medium.h>
#include <meme/impl/string_p__large.h>
#include <meme/unsafe/string_view.h>

#include <meme/impl/algorithm.h>
#include <meme/impl/casefold.h>
#include <meme/impl/simd/simd.h>
#include <meme/utf/converter.h>
#include <mego/predef/symbol/likely.h>
#include <mego/predef/endian.h>
#include <mego/err/ec.h>
#include <mego/util/std/string.h>

#include <errno.h>
#include <assert.h>
#include <stdlib.h>

#include <cvector.h>
#undef  cvector_clib_malloc
#define cvector_clib_malloc  mmsmem_malloc
#undef  cvector_clib_calloc
#define cvector_clib_calloc  mmsmem_calloc
#undef  cvector_clib_realloc
#define cvector_clib_realloc mmsmem_realloc
#undef  cvector_clib_free
#define cvector_clib_free    mmsmem_free


const uint8_t * MemeStringImpl_default()
{
	static const uint8_t s[8] = { 0 };
	return s;
}

MemeString_ImplType_t MemeStringImpl_initSuggestType(
	MemeInteger_t _len, MemeString_ImplType_t _user_suggest)
{
	switch (_user_suggest) {
	case MemeString_ImplType_medium: {
		return MemeString_ImplType_medium;
	};
	case MemeString_ImplType_large: {
		return MemeString_ImplType_large;
	};
	default: {
		if (MemeString_ImplType_user < _user_suggest)
			return _user_suggest;

		if (_len <= MMSTR__GET_SMALL_BUF_MAX_SIZE)
			return MemeString_ImplType_small;

		do {
			MemeInteger_t medium_limit = MemeStringOption_getStorageMediumLimit();
			//if (0 < medium_limit && _len <= medium_limit)
			if (((-medium_limit) & (_len - 1 - medium_limit)) & INTPTR_MIN)
				return MemeString_ImplType_medium;
		} while (0);

		return MemeString_ImplType_large;
	};
	}

}

int MemeStringImpl_isModifiableType(MemeString_ImplType_t _type)
{
	switch (_type) {
	case MemeString_ImplType_small:
	case MemeString_ImplType_medium:
		return 1;
	default:
		return 0;
	}
}

//int
//MemeStringImpl_dumpToModifiable(const MemeStringStack_t* _s, MemeStringStack_t* _out)
//{
//	assert(_s);
//	assert(_out);
//
//	switch (MMSTR__GET_IMPLTYPE((MemeString_t)_s))
//	{
//	case MemeString_StorageType_small:
//	{
//		memcpy(_out, _s, MEME_STRING__OBJECT_SIZE);
//	} break;
//	case MemeString_StorageType_medium:
//	{
//
//	} break;
//	case MemeString_StorageType_large:
//	{
//
//	} break;
//	case MemeString_UnsafeStorageType_view:
//	{
//
//	} break;
//	case MemeString_StorageType_user:
//	{
//
//	} break;
//	default: {
//
//	} break;
//	}
//
//	return 0;
//}

/* Preserve the 1.667 growth factor without overflowing the intermediate
 * product on 32-bit targets. */
static mmint_t MemeStringImpl_scaleCapacity(mmint_t n)
{
	return (n / 1000) * 1667 + (n % 1000) * 1667 / 1000;
}

int MemeStringImpl_capacityExpansionWithModifiable(
	MemeStringStack_t* _s, MemeInteger_t _minSizeRequest)
{
	assert(_s && "MemeStringImpl_capacityExpansionWithModifiable");
	if (_minSizeRequest == 0)
		return 0;

	const int type = MMSTR__GET_IMPLTYPE((mmstr_cptr_t)_s);
	mmint_t current;
	if (type == MemeString_ImplType_small)
		current = MMSTR__GET_SMALL_BUF_MAX_SIZE;
	else if (type == MemeString_ImplType_medium)
		current = MemeStringMedium_maxByteCapacity((const MemeStringMedium_t*)_s);
	else
		return MGEC__OPNOTSUPP;

	/* capacity_ must also hold the terminator and alignment padding after clear. */
	const mmint_t limit = (mmint_t)(MMSTR__MAX_BYTE_SIZE - sizeof(size_t));
	if (_minSizeRequest < 0 || _minSizeRequest > limit || current > limit)
		return MGEC__2BIG;
	mmint_t capacity = MemeStringImpl_scaleCapacity(current);
	if (capacity < _minSizeRequest)
		capacity = MemeStringImpl_scaleCapacity(_minSizeRequest);
	if (capacity > limit)
		capacity = limit;

	if (type == MemeString_ImplType_medium)
		return MemeStringMedium_reallocate((MemeStringMedium_t*)_s, capacity);

	MemeStringMedium_t medium;
	int result = MemeStringMedium_initWithCapacity(&medium, capacity);
	if (result)
		return result;

	/* The new block always holds a full inline buffer. Small storage owns
	 * no heap block, so promotion only replaces the handle. */
	const MemeStringSmall_t* small = (const MemeStringSmall_t*)_s;
	const mmint_t len = MemeStringSmall_byteSize(small);
	memcpy(MemeStringMedium_data(&medium), MemeStringSmall_byteData(small), (size_t)len);
	MemeStringMedium_byteSizeOffsetAndSetZero(&medium, len);
	memcpy(_s, &medium, sizeof(medium));
	return 0;
}

void MemeStringImpl_setDataOffset(MemeStringStack_t* _s, MemeInteger_t _offset)
{
	switch (MMSTR__GET_IMPLTYPE((mmstr_cptr_t)_s)) {
	case MemeString_ImplType_large: {
		MemeStringLarge_setOffset((MemeStringLarge_t*)_s, _offset);
	} break;
	case MemeString_ImplType_user: {
		MemeStringUser_setOffset((MemeStringUser_t*)_s, _offset);
	} break;
	default: {

	} break;
	}
}

void MemeStringImpl_shrinkTailZero(MemeStringStack_t* _s)
{
	switch (MMSTR__GET_IMPLTYPE((mmstr_cptr_t)_s))
	{
	case MemeString_ImplType_small: {
		MemeStringSmall_shrinkTailZero((MemeStringSmall_t*)_s);
	} break;
	case MemeString_ImplType_large: {
		MemeStringLarge_shrinkTailZero((MemeStringLarge_t*)_s);
	} break;
	case MemeString_ImplType_medium: {
		MemeStringMedium_shrinkTailZero((MemeStringMedium_t*)_s);
	} break;
	case MemeString_ImplType_user: {
		MemeStringUser_shrinkTailZero((MemeStringUser_t*)_s);
	} break;
	default: {

	} break;
	}
}

MemeByte_t* MemeStringImpl_forcedData(MemeStringStack_t* _s)
{
	return (MemeByte_t*)MemeStringImpl_byteData((MemeString_t)_s);
}

MEME_EXTERN_C MEME_API MemeString_Storage_t MEME_STDCALL MemeString_storageType(MemeString_Const_t _s)
{
	assert(_s);
    return mmstrimpl_impltype_to_strgtype(MMSTR__GET_IMPLTYPE(_s));
}


MEME_EXTERN_C MEME_API int MEME_STDCALL MemeString_create(MemeString_t * _out)
{
	//MemeString_MallocFunction_t* c_func = NULL;

	assert(_out);

	//c_func = MemeString_getMallocFunction();
	*_out = (MemeString_t)(mmmem_malloc(sizeof(struct _MemeString_t)));
	if (!(*_out))
		return (MGEC__NOMEM);

	memset(*_out, 0, sizeof(struct _MemeString_t));
	(*_out)->small_.reg_size_ = MMSTR__OBJ_REG_SIZE;
	(*_out)->small_.type_ = MemeString_ImplType_small;
	(*_out)->small_.capacity_ = MMSTR__GET_SMALL_BUF_MAX_SIZE;
	return 0;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeString_destroy(MemeString_t* _out)
{
	int result = 0;
    
    assert(_out);
    assert(*_out);

	result = MemeStringStack_unInit((mmsstk_t*)(*_out), MMS__OBJECT_SIZE);
    
    mmmem_free(*_out);
    *_out = NULL;
    return result;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeString_reset(mmstr_ptr_t _out)
{
    assert(_out != NULL && "MemeString_reset");
    return MemeStringStack_reset((mmstrstk_t*)_out, MMSTR__OBJ_SIZE);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeString_assign(MemeString_t _s, MemeString_Const_t _other)
{
	return MemeStringStack_assign((mmsstk_t*)_s, MMS__OBJECT_SIZE, _other);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeString_swap(MemeString_t _lhs, MemeString_t _rhs)
{
	assert(_lhs);
	assert(_rhs);

	MemeStringStack_t temp;
	memcpy(&temp, _lhs, MEME_STRING__OBJECT_SIZE);
	memcpy(_lhs,  _rhs, MEME_STRING__OBJECT_SIZE);
	memcpy(_rhs, &temp, MEME_STRING__OBJECT_SIZE);

	return 0;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeString_isNonempty(MemeString_Const_t _s)
{
	assert(_s);

	switch (MMSTR__GET_IMPLTYPE(_s)) {
	case MemeString_ImplType_small:
	{
		return (_s->small_.capacity_ == MMSTR__GET_SMALL_BUF_MAX_SIZE ? 0: 1);
	} break;
	case MemeString_ImplType_medium:
	{
		return (_s->medium_.size_ == 0) ? 0 : 1;
	} break;
	case MemeString_ImplType_large:
	{
		return (_s->large_.size_ == 0) ? 0 : 1;
	} break;
	case MemeString_ImplType_view:
	{
		return (_s->viewUnsafe_.size_ == 0) ? 0 : 1;
	}
	case MemeString_ImplType_user:
	{
		return (_s->user_.size_ == 0) ? 0 : 1;
	}
	default: {
		return (MGEC__OPNOTSUPP);
	} break;
	}

}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeString_isEmpty(MemeString_Const_t _s)
{
	return MemeString_isNonempty(_s) == 0;
}

MEME_EXTERN_C MEME_API const char *MEME_STDCALL MemeString_cStr(MemeString_Const_t _s)
{
	assert(_s != NULL && MemeString_cStr);
	return (const char*)MemeStringImpl_byteData(_s);
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL MemeString_maxByteCapacity(MemeString_Const_t _s)
{
	assert(_s);
	
	switch (MMSTR__GET_IMPLTYPE(_s)) {
	case MemeString_ImplType_small:
	{
		return MMSTR__GET_SMALL_BUF_MAX_SIZE;
	};
	case MemeString_ImplType_medium:
	{
		return MemeStringMedium_maxByteCapacity(&(_s->medium_));
	};
	case MemeString_ImplType_large:
	{
		return _s->large_.size_;
	};
	case MemeString_ImplType_view:
	{
		return _s->viewUnsafe_.size_;
	}
	case MemeString_ImplType_user:
	{
		return _s->user_.size_;
	};
	default: {
		return 0;
	};
	}
}

MEME_EXTERN_C MEME_API const MemeByte_t* MEME_STDCALL MemeString_at(MemeString_Const_t _s, MemeInteger_t _index)
{
    assert(_s);

    //if (MEGO_SYMBOL__UNLIKELY(_index >= MemeString_byteSize(_s) || _index < 0))
    if ((((MemeStringImpl_byteSize(_s) - 1 - _index) | _index) < 0))
        return NULL;
    return MemeStringImpl_byteData(_s) + _index;
}

MEME_EXTERN_C MEME_API const MemeByte_t* MEME_STDCALL MemeString_front(mmstr_cptr_t _s)
{
    mmint_t byteSize;
    assert(_s != NULL);
    byteSize = MemeStringImpl_byteSize(_s);
    if (byteSize < 1)
        return NULL;
    return MemeStringImpl_byteData(_s);
}

MEME_EXTERN_C MEME_API const MemeByte_t* MEME_STDCALL MemeString_back(mmstr_cptr_t _s)
{
    mmint_t byteSize;
    assert(_s != NULL);
    byteSize = MemeStringImpl_byteSize(_s);
    if (byteSize < 1)
        return NULL;
    return MemeStringImpl_byteData(_s) + byteSize - 1;
}

MEME_EXTERN_C MEME_API mmrune_t MEME_STDCALL MemeString_runeFront(mmstr_cptr_t _s)
{
	mmrune_t runeData;
	mmint_t runeSize;
	mmint_t byteSize;
    const mmbyte_t* byteData;

	assert(_s != NULL);
	
    byteSize = MemeStringImpl_byteSize(_s);
	
	if (byteSize < 1) {
		runeData = MemeRune_getInitObject();
        runeData.attr.invalid = 1;
		return runeData;
	}
	byteData = MemeStringImpl_byteData(_s);
	runeSize = mmutf_u8rune_char_size(*byteData);
	if (runeSize == -1 || runeSize > byteSize) 
	{
		runeData = MemeRune_getInitObject();
		runeData.attr.invalid = 1;
		return runeData;
	}

	MemeRune_initByUtf8Bytes(&runeData, byteData, runeSize);
    return runeData;
}

MEME_EXTERN_C MEME_API mmrune_t MEME_STDCALL MemeString_runeBack(mmstr_cptr_t _s)
{
	mmrune_t runeData;
	mmint_t runeSize;
    mmint_t byteSize;
    const mmbyte_t* byteData;
	
    assert(_s != NULL);

    byteSize = MemeStringImpl_byteSize(_s);

    if (byteSize < 1) {
		runeData = MemeRune_getInitObject();
		runeData.attr.invalid = 1;
		return runeData;
	}

	byteData = MemeStringImpl_byteData(_s);
    runeSize = mmutf_u8rune_prev_char_size(byteData, byteData + byteSize);
    if (runeSize == -1 || runeSize > byteSize) 
	{
		runeData = MemeRune_getInitObject();
		runeData.attr.invalid = 1;
		return runeData;
	}
	
    MemeRune_initByUtf8Bytes(&runeData, byteData + byteSize - runeSize, runeSize);
    return runeData;
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL MemeString_maxByteSize(MemeString_Const_t _s)
{
	assert(_s);

	switch (MMSTR__GET_IMPLTYPE(_s)) {
	case MemeString_ImplType_small:
	{
		return MMSTR__GET_SMALL_BUF_MAX_SIZE;
	};
	case MemeString_ImplType_medium:
	{
		return MemeStringMedium_maxByteSize(&(_s->medium_));
	};
	case MemeString_ImplType_large:
	{
		return MMSTR__MAX_BYTE_SIZE;
	};
	case MemeString_ImplType_view:
	{
		return MMSTR__MAX_BYTE_SIZE;
	}
	case MemeString_ImplType_user:
	{
		return MMSTR__MAX_BYTE_SIZE;
	};
	default: {
		return 0;
	};
	}
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL MemeString_byteSize(MemeString_Const_t _s)
{
	assert(_s);

	/* Logic lives in MemeStringImpl_byteSize (impl/string.h) so that the 241
	 * internal call sites can inline it; this export stays for ABI. */
	return MemeStringImpl_byteSize(_s);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeString_runeSize(mmstr_cptr_t _s)
{
    return mmutf_u8rune_size(MemeStringImpl_byteData(_s), MemeStringImpl_byteSize(_s));
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeString_u16CharSize(mmstr_cptr_t _s)
{
    return mmutf_char_size_u16from8(MemeStringImpl_byteData(_s), MemeStringImpl_byteSize(_s));
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL MemeString_availableByteCapacity(MemeString_Const_t _s)
{
	assert(_s);

	switch (MMSTR__GET_IMPLTYPE(_s)) {
	//case MemeString_ImplType_user:
	//{
	//	return 0;
	//};
	case MemeString_ImplType_small:
	{
		return (MemeInteger_t)(_s->small_.capacity_);
	};
	case MemeString_ImplType_medium:
	{
		return (MemeInteger_t)MemeStringMedium_availableByteCapacity(&(_s->medium_));
	};
	//case MemeString_ImplType_large:
	//{
	//	return (MemeInteger_t)(0);
	//};
	default: {
		return 0;
	} break;
	}
}

//MEME_EXTERN_C MEME_API int MEME_STDCALL MemeString_setMallocFunction(MemeString_MallocFunction_t* _fn)
//{
//	return MMENO__POSIX_OFFSET(ENOTSUP);

	//if (!_fn)
	//	return MMENO__POSIX_OFFSET(EINVAL);

	//*__MemeString_mallocFuncObject() = _fn;
	//return 0;
//}

//MEME_EXTERN_C MEME_API int MEME_STDCALL MemeString_setFreeFunction(MemeString_FreeFunction_t* _fn)
//{
//	return MMENO__POSIX_OFFSET(ENOTSUP);

	//if (!_fn)
	//	return MMENO__POSIX_OFFSET(EINVAL);

	//*__MemeString_freeFuncObject() = _fn;
	//return 0;
//}
//
//MEME_EXTERN_C MEME_API MemeString_MallocFunction_t* MEME_STDCALL MemeString_getMallocFunction()
//{
//	return *__MemeString_mallocFuncObject();
//}
//
//MEME_EXTERN_C MEME_API MemeString_FreeFunction_t* MEME_STDCALL MemeString_getFreeFunction()
//{
//	return *__MemeString_freeFuncObject();
//}
//
//MEME_EXTERN_C MEME_API MemeString_ReallocFunction_t* MEME_STDCALL MemeString_getReallocFunction()
//{
//#if MMOPT__HEADTAIL_MEMCHECK_ENABLED
//	return MemeMemoryCheck_Realloc;
//#else
//	return realloc;
//#endif
//}
//
//MEME_EXTERN_C MEME_API MemeString_CallocFunction_t* MEME_STDCALL MemeString_getCallocFunction()
//{
//#if MMOPT__HEADTAIL_MEMCHECK_ENABLED
//    return MemeMemoryCheck_Calloc;
//#else
//    return calloc;
//#endif
//}

static MemeInteger_t* __MemeStringOption_storageMediumLimit()
{
	static MemeInteger_t limit = 
		sizeof(mmint_t) * 16 + (sizeof(MemeStringStack_t) + sizeof(MemeStringLarge_RefCounted_t) * 3);
	return &limit;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeStringOption_setStorageMediumLimit(MemeInteger_t _value)
{
	if (_value < 0)
		return (MGEC__INVAL);

	if (_value <= MMSTR__GET_SMALL_BUF_MAX_SIZE) {
		*__MemeStringOption_storageMediumLimit() = 0;
		return 0;
	}

	*__MemeStringOption_storageMediumLimit() = _value;
	return 0;
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL
	MemeStringOption_getStorageMediumLimit()
{
	return *__MemeStringOption_storageMediumLimit();
}

MEME_EXTERN_C MEME_API mmint_t MEME_STDCALL MemeStringOption_getStorageSmallLimit()
{
	return MMSTR__GET_SMALL_BUF_MAX_SIZE;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeString_isEqual(MemeString_Const_t _s,
	const char* _str, MemeInteger_t _len, int* _result)
{
	MemeInteger_t lhslen = 0;

	if (MEGO_SYMBOL__UNLIKELY(_result == NULL))
		return (MGEC__INVAL);

	lhslen = MemeStringImpl_byteSize(_s);

	if (_len < 0)
	{
		/* NUL-terminated right side. Probe only lhslen+1 bytes: a very long
		 * _str never forces a full strlen() when the lengths differ, and the
		 * probe stops at the terminator so it cannot read out of bounds. */
		if ((MemeInteger_t)mgu_strnlen_s(_str, (size_t)lhslen + 1) != lhslen)
		{
			*_result = 0;
			return 0;
		}
	}
	else if (_len != lhslen)
	{
		*_result = 0;
		return 0;
	}

	if (lhslen == 0)
	{
		*_result = 1;
		return 0;
	}

	/* Even a shared pointer must pass the length check in C-string mode. */
	const char* src = (const char*)MemeStringImpl_byteData(_s);
	const size_t tail_probe = sizeof(mmint_t);
	const size_t n = (size_t)lhslen;

	if (src == _str) {
		*_result = 1;
	} else if (n > tail_probe) {
		if (memcmp(src + n - tail_probe, _str + n - tail_probe, tail_probe) != 0) {
			*_result = 0;
			return 0;
		}
		*_result = (memcmp(src, _str, n - tail_probe) == 0);
	} else {
		*_result = (memcmp(src, _str, n) == 0);
	}
	return 0;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeString_isEqualWithOther(MemeString_Const_t _lhs,
	MemeString_Const_t _rhs, int* _result)
{
	if (MEGO_SYMBOL__UNLIKELY(_result == NULL))
		return (MGEC__INVAL);

	const mmint_t len = MemeStringImpl_byteSize(_lhs);
	if (len != MemeStringImpl_byteSize(_rhs)) {
		*_result = 0;
		return 0;
	}
	if (len == 0) {
		*_result = 1;
		return 0;
	}

	/* Resolve both offsets and user callbacks before checking for sharing. */
	const mmbyte_t* lhs = MemeStringImpl_byteData(_lhs);
	const mmbyte_t* rhs = MemeStringImpl_byteData(_rhs);
	if (lhs == rhs) {
		*_result = 1;
		return 0;
	}

	const size_t n = (size_t)len;
	const size_t word = sizeof(mmint_t);
	if (n < word) {
		*_result = memcmp(lhs, rhs, n) == 0;
		return 0;
	}
	if (memcmp(lhs + n - word, rhs + n - word, word) != 0) {
		*_result = 0;
		return 0;
	}
	if (n <= 10 * word) {
		*_result = memcmp(lhs, rhs, n - word) == 0;
		return 0;
	}

	/* Preserve the rejection point at floor(0.9 * n). Rounding up in
	 * size_t is safe because the input length fits in mmint_t. */
	const size_t suffix = (n + 9) / 10;
	const size_t split = n - suffix;
	if (memcmp(lhs + split, rhs + split, word) != 0) {
		*_result = 0;
		return 0;
	}
	/* The two suffix probes may overlap, leaving just the prefix. */
	if (suffix <= 2 * word) {
		*_result = memcmp(lhs, rhs, split) == 0;
		return 0;
	}
	/* Probe both ends of the prefix as well. The remaining two ranges
	 * are disjoint and exclude the four words already checked. */
	*_result = memcmp(lhs, rhs, word) == 0 &&
		memcmp(lhs + split - word, rhs + split - word, word) == 0 &&
		memcmp(lhs + split + word, rhs + split + word, suffix - 2 * word) == 0 &&
		memcmp(lhs + word, rhs + word, split - 2 * word) == 0;
	return 0;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeString_containsOnlyAscii(mmstr_cptr_t _s, int* _result)
{
    return MemeString_isOnlyAscii(_s, _result);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeString_isOnlyAscii(mmstr_cptr_t _s, int* _result)
{
	if (MEGO_SYMBOL__UNLIKELY(_result == NULL))
		return (MGEC__INVAL);

	mmint_t len;
	const mmbyte_t* src = MemeStringImpl_byteDataAndSize(_s, &len);
	if (len > 0 && *src >= 0x80) {
		*_result = 0;
		return 0;
	}

	/* Views need neither alignment nor padding. Any high bit rejects the
	 * entire block, including invalid UTF-8. Embedded NUL is ASCII. */
	while (len >= 16) {
		uint64_t words[2];
		memcpy(words, src, sizeof(words));
		if ((words[0] | words[1]) & UINT64_C(0x8080808080808080)) {
			*_result = 0;
			return 0;
		}
		src += 16;
		len -= 16;
	}
	if (len >= 8) {
		uint64_t word;
		memcpy(&word, src, sizeof(word));
		if (word & UINT64_C(0x8080808080808080)) {
			*_result = 0;
			return 0;
		}
		src += 8;
		len -= 8;
	}
	for (; len > 0; --len, ++src) {
		if (*src > 127) {
			*_result = 0;
			return 0;
		}
	}

	*_result = 1;
	return 0;
}

/* The same starting address only guarantees a common prefix. Compare
 * lengths even when the ranges share their first byte. */
MG_CAPI_INLINE int MemeStringImpl_compareBytes(const mmbyte_t* src, mmint_t size,
	const mmbyte_t* data, mmint_t len)
{
	if (src != data && size && len) {
		const int diff = memcmp(src, data, (size_t)MemeMath_Min(size, len));
		if (diff)
			return diff;
	}
	return (size > len) - (size < len);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeString_compare(mmstr_cptr_t _s, mmstr_cptr_t _other)
{
	assert(_s);
	assert(_other);
	if (_s == _other)
		return 0;

	const mmbyte_t* lhs = MemeStringImpl_byteData(_s);
	const mmbyte_t* rhs = MemeStringImpl_byteData(_other);
	const mmint_t size = MemeStringImpl_byteSize(_s);
	const mmint_t len = MemeStringImpl_byteSize(_other);
	if (size && len && *lhs != *rhs)
		return *lhs < *rhs ? -1 : 1;
	const int diff = MemeStringImpl_compareBytes(lhs, size, rhs, len);
	return (diff > 0) - (diff < 0);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeString_compareByUtf8bytes(
	mmstr_cptr_t _s, const mmbyte_t* _other, mmint_t _len)
{
	assert(_s);
	if (MEGO_SYMBOL__UNLIKELY(_other == NULL))
		return -1;
	if (_len < 0)
		_len = strlen((const char*)_other);

	mmint_t size;
	const mmbyte_t* src = MemeStringImpl_byteDataAndSize(_s, &size);
	return MemeStringImpl_compareBytes(src, size, _other, _len);
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL MemeString_indexOfWithUtf8bytes(
	MemeString_Const_t _s, MemeInteger_t _offset,
	const MemeByte_t* _needle, MemeInteger_t _needle_len,
	MemeFlag_CaseSensitivity_t _cs)
{
	MemeInteger_t count;
	MemeInteger_t index = -1;

	assert(_s);
	const mmbyte_t* pointer = MemeStringImpl_byteDataAndSize(_s, &count);

	if ((_offset < 0))
		_offset = 0;
	if (_offset >= count)
		return -1;

	index = MemeImpl_SearchByBoyerMooreWithSensitivity(
		pointer + _offset, count - _offset, _needle, _needle_len, _cs);
	return index == -1 ? -1 : _offset + index;
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL MemeString_indexOfWithUtf8bytesAndSizeLimit(
	mmstr_cptr_t _s, mmint_t _offset, mmint_t _limit,
	const mmbyte_t* _needle, mmint_t _needle_len, MemeFlag_CaseSensitivity_t _cs)
{
    const char* pointer;
    mmint_t count;
    mmint_t index = -1;

    pointer = MemeString_cStr(_s);
    count = MemeStringImpl_byteSize(_s);

    if (_offset < 0)
        _offset = 0;
    if (_offset >= count)
        return -1;

    if (_limit < 0)
        _limit = count - _offset;
    if (_limit > count - _offset)
        _limit = count - _offset;

    index = MemeImpl_SearchByBoyerMooreWithSensitivity(
        (const mmbyte_t*)(pointer + _offset), _limit, _needle, _needle_len, _cs);
    return index == -1 ? -1 : _offset + index;
}

MEME_EXTERN_C MEME_API mmint_t
MEME_STDCALL MemeString_indexOfUtf8bytes(
	mmstr_cptr_t _str, mmint_t _offset, mmint_t _limit,
	const mmbyte_t* _needle, mmint_t _needle_len,
	int _full_match, mmflag_case_sensit_t _cs)
{
	const mmbyte_t* srcPointer = MemeStringImpl_byteData(_str);
	mmint_t srcCount = MemeStringImpl_byteSize(_str);
	mmint_t index = -1;

	assert(_str != NULL && _needle != NULL && MemeString_indexOfUtf8bytes != NULL);

	if (_offset < 0)
		_offset = 0;
	if (_offset >= srcCount)
		return -1;

	if (_limit < 0 || _limit > srcCount - _offset)
		_limit = srcCount - _offset;

	if (_needle_len < 0)
		_needle_len = strlen((const char*)_needle);

	if (_full_match == 0) {
		index = MemeImpl_SearchByBoyerMooreWithSensitivity(
			srcPointer + _offset, _limit, _needle, _needle_len, _cs);
		return index == -1 ? -1 : _offset + index;
	}

	index = 0;
	for (; index < _limit; index += _needle_len)
	{
		const mmbyte_t* currPtr = srcPointer + _offset + index;
		mmint_t pos = MemeImpl_SearchByBoyerMooreWithSensitivity(
			currPtr, _limit - index, _needle, _needle_len, _cs);
		if (pos == -1)
			return -1;
		
		index   += pos;
        currPtr += pos;

		if (index != 0 || _offset != 0) {
			// Check the previous rune
			int chSize = mmutf_u8rune_prev_char_size(srcPointer, currPtr);
			if (chSize != -1 && !ispunct(currPtr[ - chSize])
				&& !MemeRuneIndex_isSpace(currPtr - chSize, chSize)
				&& !MemeRuneIndex_isChPunct(currPtr - chSize, chSize))
				continue;
		}

		if (index + _needle_len < _limit) {
			// Check the next rune
            const mmbyte_t* runePtr = currPtr + _needle_len;
            int chSize = mmutf_u8rune_valid(runePtr, _limit - index - _needle_len);
			if (chSize != -1 && !ispunct(*runePtr)
				&& !MemeRuneIndex_isSpace(runePtr, chSize)
				&& !MemeRuneIndex_isChPunct(runePtr, chSize))
				continue;
		}

        return _offset + index;
	}
	return -1;
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL MemeString_indexOfWithOther(
	MemeString_Const_t _s, MemeInteger_t _offset,
	MemeString_Const_t _other, MemeFlag_CaseSensitivity_t _cs)
{
	const MemeByte_t* pointer = MemeStringImpl_byteData(_s);
	MemeInteger_t count = MemeStringImpl_byteSize(_s);
	MemeInteger_t index = -1;

	if ((_offset < 0))
		_offset = 0;
	if ((_offset >= count))
		return -1; 

	index = MemeImpl_SearchByBoyerMooreWithSensitivity(
		pointer + _offset, count - _offset,
		MemeStringImpl_byteData(_other), MemeStringImpl_byteSize(_other), _cs);
	return index == -1 ? -1 : _offset + index;
}

MEME_EXTERN_C MEME_API mmint_t
MEME_STDCALL MemeString_indexOfOther(
	mmstr_cptr_t _str, mmint_t _offset, mmint_t _limit,
	mmstr_cptr_t _other, mmint_t _count, int _full_match, mmflag_case_sensit_t _cs)
{
    mmint_t dstCount = MemeStringImpl_byteSize(_other);

	assert(_str != NULL && _other != NULL && MemeString_indexOfOther != NULL);

	if (_count < 0)
		_count = dstCount;
    if (_count > dstCount)
        _count = dstCount;

	return MemeString_indexOfUtf8bytes(
		_str, _offset, _limit, MemeStringImpl_byteData(_other), _count, _full_match, _cs);
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL
MemeString_indexByCondByteFunc(
	MemeString_Const_t _s, MemeInteger_t _offset, MemeString_MatchCondByteFunc_t* _cond_func, void* _arg)
{
    const MemeByte_t* pointer = MemeStringImpl_byteData(_s);
    MemeInteger_t count = MemeStringImpl_byteSize(_s);

    if (MEGO_SYMBOL__UNLIKELY(_offset < 0))
        _offset = 0;
	if (MEGO_SYMBOL__UNLIKELY(_offset >= count))
		return MGEC__INVAL;

    for (MemeInteger_t index = _offset, result = 0; index < count; ++index)
    {
        result = _cond_func(pointer[index], _arg);
        if (result == 1)
            return index;
        else if (result < 0)
            return result;
    }
	return MGEC__RANGE;
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL
MemeString_lastIndexOfWithUtf8bytes(
	MemeString_Const_t _s, MemeInteger_t _limit,
	const MemeByte_t* _needle, MemeInteger_t _needle_len, MemeFlag_CaseSensitivity_t _cs)
{
    const MemeByte_t* pointer = MemeStringImpl_byteData(_s);
    MemeInteger_t count = MemeStringImpl_byteSize(_s);
    MemeInteger_t index = -1;

	if (_limit < 0)
		_limit = count;    
	if (_limit > count)
		_limit = count;

    index = MemeImpl_ReverseSearchByBoyerMooreWithSensitivity(
        pointer, _limit, _needle, _needle_len, _cs);
	return index == -1 ? -1 : index;
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL
MemeString_lastIndexOfWithByte(
	MemeString_Const_t _s, MemeInteger_t _limit, MemeByte_t _byte,
	MemeFlag_CaseSensitivity_t _cs)
{
    return MemeString_lastIndexOfWithUtf8bytes(_s, _limit, &_byte, 1, _cs);
}

MEME_EXTERN_C MEME_API mmint_t
MEME_STDCALL MemeString_lastIndexOfUtf8bytes(
	mmstr_cptr_t _s, mmint_t _offset, mmint_t _limit,
	const mmbyte_t* _needle, mmint_t _needle_len,
	int _full_match, mmflag_case_sensit_t _cs)
{
	const MemeByte_t* pointer = MemeStringImpl_byteData(_s);
    mmint_t count = MemeStringImpl_byteSize(_s);
    mmint_t index = -1;

    assert(_s != NULL && _needle != NULL && MemeString_lastIndexOfUtf8bytes != NULL);

    if (_offset < 0)
        _offset = 0;
	if (_offset >= count)
		return -1;
	
	if (_limit < 0)
		_limit = count - _offset;
    if (_limit > count - _offset)
        _limit = count - _offset;

	if (_needle_len < 0)
        _needle_len = strlen((const char*)_needle);

	if (_full_match == 0) {
		index = MemeImpl_ReverseSearchByBoyerMooreWithSensitivity(
			pointer + _offset, _limit, _needle, _needle_len, _cs);
        return index == -1 ? -1 : index + _offset;
	}
	
	index = _limit;
    pointer += _offset;
	while (index >= 0) {
		index = MemeImpl_ReverseSearchByBoyerMooreWithSensitivity(
			pointer, index, _needle, _needle_len, _cs);
        if (index == -1)
            return -1;

		if (index != 0 || _offset != 0) {
			// Check the previous rune
			const mmbyte_t* runePtr = pointer + index;
			int chSize = mmutf_u8rune_prev_char_size(pointer - _offset, runePtr);
			if (chSize != -1 && !ispunct(runePtr[-chSize])
				&& !MemeRuneIndex_isSpace(runePtr - chSize, chSize)
				&& !MemeRuneIndex_isChPunct(runePtr - chSize, chSize))
				continue;
		}

		if (index + _needle_len < _limit) {
			// Check the next rune
			const mmbyte_t* runePtr = pointer + index + _needle_len;
			int chSize = mmutf_u8rune_valid(runePtr, _limit - index - _needle_len);
			if (chSize != -1 && !ispunct(*runePtr)
				&& !MemeRuneIndex_isSpace(runePtr, chSize)
				&& !MemeRuneIndex_isChPunct(runePtr, chSize))
				continue;
		}

		return _offset + index;
	}
	
	return -1;
}

MEME_EXTERN_C MEME_API mmint_t
MEME_STDCALL MemeString_lastIndexOfOther(
	mmstr_cptr_t _s, mmint_t _offset, mmint_t _limit,
	mmstr_cptr_t _other, mmint_t _count, int _full_match, mmflag_case_sensit_t _cs)
{
	mmint_t dstCount = MemeStringImpl_byteSize(_other);

	assert(_s != NULL && _other != NULL && MemeString_lastIndexOfOther != NULL);

	if (_count < 0)
		_count = dstCount;
	if (_count > dstCount)
		_count = dstCount;

    return MemeString_lastIndexOfUtf8bytes(
		_s, _offset, _limit, MemeStringImpl_byteData(_other), _count, _full_match, _cs);
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL
MemeString_matchCountWithUtf8bytes(
	MemeString_Const_t _s, MemeInteger_t _offset, const MemeByte_t* _needle, MemeInteger_t _needle_len, MemeFlag_CaseSensitivity_t _cs)
{
    MemeInteger_t count;
    const mmbyte_t* data = NULL;
    MemeInteger_t index = -1;
    MemeInteger_t match_count = 0;

    /* User storage must still call the data callback for each lookup,
     * including the final miss, but never for an out-of-range offset. */
    if (MMSTR__GET_IMPLTYPE(_s) == MemeString_ImplType_user)
        count = _s->user_.size_;
    else
        data = MemeStringImpl_byteDataAndSize(_s, &count);

    if (MEGO_SYMBOL__UNLIKELY(_offset < 0))
        _offset = 0;
    if (_offset >= count)
        return 0;
    if (_needle && _needle_len < 0)
        _needle_len = strlen((const char*)_needle);

    if (_needle && data) {
        data += _offset;
        if (_needle_len == 1 && (_cs & MemeFlag_CaseSensitive))
            return mmsimd_u8_count(data, count - _offset, *_needle);
        if (_needle_len > 1)
            return MemeImpl_countMatches(data, count - _offset, _needle, _needle_len, _cs, 1);
    }

    index = MemeString_indexOfWithUtf8bytes(_s, _offset, _needle, _needle_len, _cs);
    while (index != -1)
    {
        match_count++;
        index = MemeString_indexOfWithUtf8bytes(_s, index + 1, _needle, _needle_len, _cs);
    }
    return match_count;
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL
MemeString_indexOfWithByte(MemeString_Const_t _s, MemeInteger_t _offset, MemeByte_t _byte, MemeFlag_CaseSensitivity_t _cs)
{
    const MemeByte_t* pointer = MemeStringImpl_byteData(_s);
    MemeInteger_t count = MemeStringImpl_byteSize(_s);
    MemeInteger_t index = -1;

	if ((_offset < 0))
		_offset = 0;
    if (_offset >= count)
        return -1;

    index = MemeImpl_SearchByViolenceWithSensitivity(
		pointer + _offset, count - _offset, _byte, _cs);
    return index == -1 ? -1 : _offset + index;
}

static int MemeStringImpl_matchBytes(const MemeByte_t* lhs, const MemeByte_t* rhs,
    MemeInteger_t length, MemeFlag_CaseSensitivity_t sensitivity)
{
    if (sensitivity & MemeFlag_CaseSensitive)
        return memcmp(lhs, rhs, length) == 0;
    for (MemeInteger_t i = 0; i < length; ++i) {
        if (MemeImpl_foldAscii(lhs[i]) != MemeImpl_foldAscii(rhs[i]))
            return 0;
    }
    return 1;
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL
MemeString_startsMatchWithOther(MemeString_Const_t _s, MemeString_Const_t _other, MemeFlag_CaseSensitivity_t _cs)
{
	const MemeByte_t* pointer_l = MemeStringImpl_byteData(_s);
	MemeInteger_t count_l = MemeStringImpl_byteSize(_s);
	const MemeByte_t* pointer_r = MemeStringImpl_byteData(_other);
	MemeInteger_t count_r = MemeStringImpl_byteSize(_other);
    
    if (count_l < count_r)
        return 0;
    if (count_r == 0)
        return 1;
    
    return MemeStringImpl_matchBytes(pointer_l, pointer_r, count_r, _cs);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeString_startsMatchWithUtf8bytes(
    MemeString_Const_t _s, const MemeByte_t* _needle, MemeInteger_t _needle_len, MemeFlag_CaseSensitivity_t _cs)
{
    const MemeByte_t* pointer = MemeStringImpl_byteData(_s);
    MemeInteger_t count = MemeStringImpl_byteSize(_s);
    
	/* A null needle means the empty needle: every string starts with "". */
	if (_needle == NULL)
		_needle_len = 0;
	else if (_needle_len < 0)
		_needle_len = strlen((const char*)_needle);

    if (count < _needle_len)
        return 0;
    if (_needle_len == 0)
        return 1;

    return MemeStringImpl_matchBytes(pointer, _needle, _needle_len, _cs);
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL
MemeString_endsMatchWithOther(
	MemeString_Const_t _s, MemeString_Const_t _other, MemeFlag_CaseSensitivity_t _cs)
{
    const MemeByte_t* pointer_l = MemeStringImpl_byteData(_s);
    MemeInteger_t count_l = MemeStringImpl_byteSize(_s);
    const MemeByte_t* pointer_r = MemeStringImpl_byteData(_other);
    MemeInteger_t count_r = MemeStringImpl_byteSize(_other);

    if (count_l < count_r)
        return 0;
    if (count_r == 0)
        return 1;

    return MemeStringImpl_matchBytes(pointer_l + count_l - count_r, pointer_r, count_r, _cs);
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL
MemeString_endsMatchWithUtf8bytes(
	MemeString_Const_t _s, const MemeByte_t* _needle, MemeInteger_t _needle_len, MemeFlag_CaseSensitivity_t _cs)
{
    const MemeByte_t* pointer = MemeStringImpl_byteData(_s);
    MemeInteger_t count = MemeStringImpl_byteSize(_s);

	/* A null needle means the empty needle: every string ends with "". */
	if (_needle == NULL)
		_needle_len = 0;
	else if (_needle_len < 0)
		_needle_len = strlen((const char*)_needle);

    if (count < _needle_len)
        return 0;
    if (_needle_len == 0)
        return 1;

    return MemeStringImpl_matchBytes(pointer + count - _needle_len, _needle, _needle_len, _cs);
}

MEME_EXTERN_C MEME_API mmint_t
MEME_STDCALL MemeString_foreach(
	mmstr_cptr_t _str, mmstr_foreach_rune_cb_t* _cb, void* _user_data)
{
	const mmbyte_t* pointer = MemeStringImpl_byteData(_str);
	mmint_t count = MemeStringImpl_byteSize(_str);
	mmint_t index = 0;
	
    assert(_str != NULL && _cb != NULL && MemeString_foreach != NULL);

    for (; index < count; )
    {
		mmflag_cbproc_t cbResult = mmflag_cbproc_continue;
		mmrune_t r;
		int runeSize = mmutf_u8rune_char_size(pointer[index]);
		if (runeSize < 0) {
			++index;
            continue;
		}
		if (runeSize + index > count)
			break;
		
        MemeRune_initByUtf8Bytes(&r, pointer + index, runeSize);
		cbResult = _cb(&r, _user_data);
		if (cbResult == mmflag_cbproc_break)
			return index;
		else if (cbResult < 0)
			return cbResult;
		
        index += runeSize;
    }
    return index;
}

//mgec_t 
//MemeString_extractFirstInDelimiters(
//	mmstr_cptr_t _str, 
//	const mmbyte_t* _delim_left,  mmint_t _left_len, 
//	const mmbyte_t* _delim_right, mmint_t _right_len, mmint_t* _begin, mmint_t* _end)
//{
//
//	mmint_t pos = 0;
//    cvector_vector_type(mmint_t) delims = NULL;
//
//    assert(_str != NULL && "MemeString_extractInDelimiters");
//
//	if (_begin == NULL || _end == NULL)
//		return MGEC__INVAL;
//    if (_delim_left == NULL || _delim_right == NULL)
//        return MGEC__INVAL;
//
//	if (_left_len < 0)
//        _left_len = strlen((const char*)_delim_left);
//	
//    if (_right_len < 0)
//        _right_len = strlen((const char*)_delim_right);
//
//	cvector_reserve(delims, 4);
//
//	cvector_free(delims);
//	return MGEC__OPNOTSUPP;
//}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL MemeString_split(
	MemeString_Const_t _s, const char* _key, MemeInteger_t _key_len, 
	MemeFlag_SplitBehavior_t _behavior, MemeFlag_CaseSensitivity_t _sensitivity,
	MemeStringStack_t* MEGO_SYMBOL__RESTRICT _out, 
	MemeInteger_t* MEGO_SYMBOL__RESTRICT _out_count, 
	MemeInteger_t* MEGO_SYMBOL__RESTRICT _search_index)
{
    return MemeStringStack_split(
		(const mmstrstk_t*)_s, _key, _key_len,
		_behavior, _sensitivity, _out, MMSTR__OBJ_SIZE, _out_count, _search_index);

	//int result = 0;
	//MemeInteger_t last_index = (_search_index == NULL ? 0 : *_search_index);
	//MemeInteger_t curr_index = -1;
	//MemeInteger_t output_index = 0;

	//assert(_s != NULL				&& MemeString_split);
	//assert(_out != NULL				&& MemeString_split);
	//assert(_out_count != NULL		&& MemeString_split);

	//if (*_out_count < 1)
	//	return (MGEC__INVAL);
	//if (_key_len < 0)
	//	_key_len = strlen(_key);

	//while (output_index < *_out_count)
	//{
	//	curr_index =
	//		MemeString_indexOfWithUtf8bytes(
	//			_s, last_index, (const MemeByte_t*)_key, _key_len, _sensitivity);
	//	if (curr_index == -1) {
	//		if (last_index < MemeString_byteSize(_s))
	//		{
	//			MemeStringStack_initByU8bytes(_out + output_index,
	//				MEME_STRING__OBJECT_SIZE, MemeString_byteData(_s) + last_index,
	//				MemeString_byteSize(_s) - last_index);
	//			*_out_count = output_index + 1;
	//		}
	//		else if (_behavior == MemeFlag_KeepEmptyParts) 
	//		{
	//			MemeStringStack_init(_out + output_index,
	//				MEME_STRING__OBJECT_SIZE);
	//			*_out_count = output_index + 1;
	//		}
	//		else {
	//			*_out_count = output_index;
	//		}
	//		if (_search_index)
	//			*_search_index = -1;
	//		return 0;
	//	}

	//	if ((curr_index - last_index) == 0 && _behavior == MemeFlag_SkipEmptyParts)
	//	{
	//		last_index += _key_len;
	//		continue;
	//	}

	//	result = MemeStringStack_initByU8bytes(_out + output_index,
	//		MEME_STRING__OBJECT_SIZE, MemeString_byteData(_s) + last_index, curr_index - last_index);
	//	if (result != 0) {
 //           for (MemeInteger_t i = 0; i < output_index; ++i)
 //               MemeStringStack_unInit(_out + i, MMS__OBJECT_SIZE);
 //           return result;
	//	}
	//	last_index = curr_index + _key_len;
	//	++output_index;
	//}
	//if (_behavior == MemeFlag_SkipEmptyParts) 
	//{
	//	curr_index =
	//		MemeString_indexOfWithUtf8bytes(
	//			_s, last_index, (const MemeByte_t*)_key, _key_len, _sensitivity);
	//	if ((curr_index - last_index) == 0)
	//	{
	//		last_index += _key_len;
	//	}
	//}

	//*_out_count = output_index;
	//if (last_index < MemeString_byteSize(_s))
	//{
	//	if (_search_index)
	//		*_search_index = last_index;
	//	return 0;
	//}
	//else {
	//	if (_search_index)
	//		*_search_index = -1;
	//	return 0;
	//}
}

MEME_EXTERN_C MEME_API mmint_t MEME_STDCALL MemeString_splitByCondByteFunc(
	mmstr_cptr_t _s, MemeString_MatchCondByteFunc_t* _cond_func, void* _user_data,
	mmstrstk_t* MEGO_SYMBOL__RESTRICT _out, 
	mmint_t* MEGO_SYMBOL__RESTRICT _out_count, 
	mmint_t* MEGO_SYMBOL__RESTRICT _search_index)
{
	return MemeStringStack_splitByCondByteFunc(
		(const mmstrstk_t*)_s, _cond_func, _user_data,
		_out, MMSTR__OBJ_SIZE, _out_count, _search_index);

    //int result = 0;
    //mmint_t last_index = (_search_index == NULL ? 0 : *_search_index);
    //mmint_t curr_index = -1;
    //mmint_t output_index = 0;

    //assert(_s != NULL && MemeString_splitByCondByteFunc);
    //assert(_out != NULL && MemeString_splitByCondByteFunc);
    //assert(_out_count != NULL && MemeString_splitByCondByteFunc);

    //if (*_out_count < 1)
    //    return (MGEC__INVAL);

    //while (output_index < *_out_count)
    //{
    //    curr_index =
    //        MemeString_indexByCondByteFunc(
    //            _s, last_index, _cond_func, _user_data);
    //    if (curr_index < 0) {
    //        if (last_index < MemeString_byteSize(_s))
    //        {
    //            MemeStringStack_initByU8bytes(_out + output_index,
    //                MEME_STRING__OBJECT_SIZE, MemeString_byteData(_s) + last_index,
    //                MemeString_byteSize(_s) - last_index);
    //            *_out_count = output_index + 1;
    //        }
    //        else {
    //            *_out_count = output_index;
    //        }
    //        if (_search_index)
    //            *_search_index = -1;
    //        return 0;
    //    }

    //    if ((curr_index - last_index) == 0)
    //    {
    //        last_index += 1;
    //        continue;
    //    }

    //    result = MemeStringStack_initByU8bytes(_out + output_index,
    //        MEME_STRING__OBJECT_SIZE, MemeString_byteData(_s) + last_index, curr_index - last_index);
    //    if (result != 0) {
    //        for (mmint_t i = 0; i < output_index; ++i)
    //            MemeStringStack_unInit(_out + i, MMS__OBJECT_SIZE);
    //        return result;
    //    }
    //    last_index = curr_index + 1;
    //    ++output_index;
    //}

    //*_out_count = output_index;
    //if (last_index < MemeString_byteSize(_s))
    //{
    //    if (_search_index)
    //        *_search_index = last_index;
    //    return 0;
    //}
    //else {
    //    if (_search_index)
    //        *_search_index = -1;
    //    return 0;
    //}
}

MEME_EXTERN_C MEME_API mmint_t MEME_STDCALL MemeString_writeBytes(
	mmstr_cptr_t _s, mmint_t _offset, mmint_t _count, mmbyte_t* _out)
{
    assert(_s   != NULL && MemeString_writeBytes);
    assert(_out != NULL && MemeString_writeBytes);

	if (_offset < 0)
        _offset = 0;
	if (_offset >= MemeStringImpl_byteSize(_s))
		return (MGEC__INVAL);
    if (_count < 0)
        _count = MemeStringImpl_byteSize(_s) - _offset;
    if (_count + _offset > MemeStringImpl_byteSize(_s))
        _count = MemeStringImpl_byteSize(_s) - _offset;

    memcpy(_out, MemeStringImpl_byteData(_s) + _offset, _count);
    return 0;
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeString_writeU16Chars(mmstr_cptr_t _s, uint16_t* _out)
{
    return mmutf_convert_u8to16(MemeStringImpl_byteData(_s), MemeStringImpl_byteSize(_s), _out);
}

MEME_EXTERN_C MEME_API const MemeByte_t* MEME_STDCALL MemeString_byteData(MemeString_Const_t _s)
{
	assert(_s != NULL && MemeString_byteData);

	/* Logic lives in MemeStringImpl_byteData (impl/string.h); see byteSize. */
	return MemeStringImpl_byteData(_s);
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL MemeString_isSharedStorageTypes(MemeString_Const_t _s)
{
	assert(_s != NULL && MemeString_isSharedStorageTypes);

	switch (MMSTR__GET_IMPLTYPE(_s)) {
	case MemeString_ImplType_user:
	case MemeString_ImplType_large:
	{
		return 1;
	}
	default: {
		return 0;
	};
	}
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL MemeString_getSharedHeapByteSize(MemeString_Const_t _s)
{
	if ((_s == NULL))
		return 0;
    
    switch (MMSTR__GET_IMPLTYPE(_s)) {
    case MemeString_ImplType_user:
    {
        return MemeStringUser_getSharedHeapByteSize(&(_s->user_));
    }
    case MemeString_ImplType_large:
    {
        return MemeStringLarge_getSharedHeapByteSize(&(_s->large_));
    }
    default: {
        return 0;
    };
    }
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL MemeString_getPrivateHeapByteSize(MemeString_Const_t _s)
{
    if ((_s == NULL))
        return 0;

    switch (MMSTR__GET_IMPLTYPE(_s)) {
    case MemeString_ImplType_large:
    {
        return MemeStringLarge_getPrivateHeapByteSize(&(_s->large_));
    }
	case MemeString_ImplType_medium:
	{
		return MemeStringMedium_maxByteCapacity(&(_s->medium_));
	}
	case MemeString_ImplType_user:
	{
		return MemeStringUser_getPrivateHeapByteSize(&(_s->user_));
	}
    default: {
        return 0;
    };
    }
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL MemeString_checkHeadTailMemory(MemeString_Const_t _s)
{
#if !(MMOPT__HEADTAIL_MEMCHECK_ENABLED)
	return 1;
#else
    if (_s == NULL)
        return 0;

    switch (MMSTR__GET_IMPLTYPE(_s)) {
	case MemeString_ImplType_medium: 
	{
        return MemeStringMedium_checkHeadTailMemory(&(_s->medium_));
    }
    case MemeString_ImplType_large:
    {
        return MemeStringLarge_checkHeadTailMemory(&(_s->large_));
    }
	case MemeString_ImplType_user: 
	{
        return MemeStringUser_checkHeadTailMemory(&(_s->user_));
	}
    default: {
        return 1;
    };
    }
#endif
}
