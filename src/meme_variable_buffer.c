
#include "meme/variable_buffer.h"
#include "meme/string.h"
#include "meme/buffer.h"
#include "meme/string_memory.h"
#include "meme/impl/algorithm.h"
#include "meme/impl/simd/simd.h"
#include "meme/impl/string.h"
#include "meme/impl/string_p__medium.h"
#include "meme/impl/string_p__small.h"
#include "meme/impl/string_p__large.h"
#include "meme/impl/variable_buffer.h"

#include <assert.h>

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeVariableBufferStack_init(mmvbstk_t* _out, size_t _object_size)
{
	return MemeStringStack_init((MemeStringStack_t*)_out, _object_size);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeVariableBufferStack_initByOther(
	mmvbstk_t* _out, size_t _object_size, const mmvbstk_t* _other)
{

	assert(_out);
	assert(_other);
	
	if (MEGO_SYMBOL__UNLIKELY(MemeStringImpl_checkDeclaredObjSize(_object_size)))
		return MGEC__INVAL;

	if (MEGO_SYMBOL__UNLIKELY(MemeStringImpl_checkObjFootprint((mmstr_cptr_t)_other)))
		return MGEC__OPNOTSUPP;

	switch (MMSTR__GET_IMPLTYPE((mmstr_cptr_t)_other)) 
	{
	case MemeString_ImplType_small: {
		memcpy(_out, _other, MEME_STRING__OBJECT_SIZE);
	} break;
	case MemeString_ImplType_user:
	case MemeString_ImplType_large:
	case MemeString_ImplType_medium: {
		MemeStringStack_init((MemeStringStack_t*)_out, MEME_STRING__OBJECT_SIZE);
		return (int)MemeVariableBuffer_appendWithBytes((MemeVariableBuffer_t)_out,
			MemeStringImpl_byteData((MemeString_t)_other), MemeStringImpl_byteSize((MemeString_t)_other));
	};
	default: {
		return (MGEC__OPNOTSUPP);
	};
	}

	return 0;
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeVariableBufferStack_initByBytes(
	mmvbstk_t* _out, size_t _object_size, const MemeByte_t* _buf, MemeInteger_t _len)
{
	assert(_len >= 0 && "MemeVariableBufferStack_initByBytes");
	assert(_out && "MemeVariableBufferStack_initByBytes");

	if (MEGO_SYMBOL__UNLIKELY(MemeStringImpl_checkDeclaredObjSize(_object_size)))
		return MGEC__INVAL;

	MemeStringStack_init((MemeStringStack_t*)_out, MEME_STRING__OBJECT_SIZE);
	return (int)MemeVariableBuffer_appendWithBytes((MemeVariableBuffer_t)_out, _buf, _len);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeVariableBufferStack_initWithRepeatBytes(
	mmvbstk_t* _out, size_t _object_size, MemeInteger_t _count, MemeByte_t _byte)
{
	assert(_count >= 0 && "MemeVariableBufferStack_initWithRepeatBytes");
	assert(_out && "MemeVariableBufferStack_initWithRepeatBytes");

	if (MEGO_SYMBOL__UNLIKELY(MemeStringImpl_checkDeclaredObjSize(_object_size)))
		return MGEC__INVAL;

	MemeStringStack_init((MemeStringStack_t*)_out, MEME_STRING__OBJECT_SIZE);
	return (int)MemeVariableBuffer_appendWithRepeatBytes((MemeVariableBuffer_t)_out, _count, _byte);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeVariableBufferStack_unInit(mmvbstk_t* _out, size_t _object_size)
{
	return MemeStringStack_unInit((MemeStringStack_t*)_out, _object_size);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeVariableBufferStack_reset(MemeVariableBufferStack_t* _out, size_t _object_size)
{
	return MemeStringStack_reset((MemeStringStack_t*)_out, _object_size);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeVariableBufferStack_assign(
	mmvbstk_t* _s, size_t _object_size, const mmvbstk_t* _other)
{
	return MemeStringStack_assign((MemeStringStack_t*)_s, _object_size, (MemeString_Const_t)_other);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeVariableBufferStack_regSize(const mmvbstk_t* _obj)
{
	return MemeStringStack_regSize((const mmstrstk_t*)_obj);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeVariableBufferStack_objSize(const mmvbstk_t* _obj)
{
    return MemeStringStack_objSize((const mmstrstk_t*)_obj);
}

MEME_EXTERN_C MEME_API mmint_t
MEME_STDCALL MemeVariableBufferStack_split(
	const mmvbstk_t* _buf, const mmbyte_t* _key, mmint_t _key_len, 
	mmflag_split_behav_t _sb,
	mmvbstk_t* MEGO_SYMBOL__RESTRICT _out, mmint_t _obj_size, 
	mmint_t* MEGO_SYMBOL__RESTRICT _out_count, 
	mmint_t* MEGO_SYMBOL__RESTRICT _search_index)
{
	return MemeStringStack_split(
		(const mmstrstk_t*)_buf, (const char*)_key, _key_len, _sb, MemeFlag_AllSensitive,
		(mmstrstk_t*)_out, _obj_size, _out_count, _search_index);
}

MEME_EXTERN_C MEME_API MemeVariableBuffer_Storage_t
MEME_STDCALL MemeVariableBuffer_storageType(MemeVariableBuffer_Const_t _s)
{
	return MemeString_storageType((MemeString_Const_t)_s);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeVariableBuffer_swap(MemeVariableBuffer_t _lhs, MemeVariableBuffer_t _rhs)
{
	return MemeString_swap((MemeString_t)_lhs, (MemeString_t)_rhs);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeVariableBuffer_isNonempty(MemeVariableBuffer_Const_t _s)
{
	return MemeString_isNonempty((MemeString_Const_t)_s);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeVariableBuffer_isEmpty(MemeVariableBuffer_Const_t _s)
{
	return MemeString_isEmpty((MemeString_Const_t)_s);
}

MEME_EXTERN_C MEME_API const MemeByte_t*
MEME_STDCALL MemeVariableBuffer_data(MemeVariableBuffer_Const_t _s)
{
	return MemeStringImpl_byteData((MemeString_Const_t)_s);
}

MEME_EXTERN_C MEME_API MemeByte_t* MEME_STDCALL MemeVariableBuffer_dataWithNotConst(MemeVariableBuffer_t _s)
{
	return (MemeByte_t*)MemeStringImpl_byteData((MemeString_Const_t)_s);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_size(MemeVariableBuffer_Const_t _s)
{
	return MemeStringImpl_byteSize((MemeString_Const_t)_s);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_maxByteSize(MemeVariableBuffer_Const_t _s)
{
	return MemeString_maxByteSize((MemeString_Const_t)_s);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeVariableBuffer_isEqual(
	MemeVariableBuffer_Const_t _s, const MemeByte_t* _buf, MemeInteger_t _len, int* _result)
{
	return MemeString_isEqual((MemeString_Const_t)_s, (const char*)_buf, _len, _result);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeVariableBuffer_isEqualWithOther(
	MemeVariableBuffer_Const_t _lhs, MemeVariableBuffer_Const_t _rhs, int* _result)
{
	return MemeString_isEqualWithOther(
		(MemeString_Const_t)_lhs, (MemeString_Const_t)_rhs, _result);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeVariableBuffer_compare(
	mmvb_cptr_t _lhs, mmvb_cptr_t _rhs)
{
    return MemeString_compare((mmstr_cptr_t)_lhs, (mmstr_cptr_t)_rhs);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeVariableBuffer_compareWithBytes(
	mmvb_cptr_t _s, const mmbyte_t* _buf, mmint_t _len)
{
    return MemeString_compareByUtf8bytes((mmstr_cptr_t)_s, _buf, _len);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_availableByteCapacity(MemeVariableBuffer_Const_t _s)
{
	return MemeString_availableByteCapacity((MemeString_t)_s);
}

MEME_EXTERN_C MEME_API const MemeByte_t*
MEME_STDCALL MemeVariableBuffer_constBackItem(MemeVariableBuffer_Const_t _s)
{
	const MemeByte_t* p = MemeVariableBuffer_data(_s) + MemeVariableBuffer_size(_s) - 1;
	return p;
}

MEME_EXTERN_C MEME_API MemeByte_t*
MEME_STDCALL MemeVariableBuffer_backItem(MemeVariableBuffer_t _s)
{
	const MemeByte_t* p = MemeVariableBuffer_data(_s) + MemeVariableBuffer_size(_s) - 1;
	return (MemeByte_t*)p;
}

MEME_EXTERN_C MEME_API const MemeByte_t*
MEME_STDCALL MemeVariableBuffer_constAt(MemeVariableBuffer_Const_t _s, MemeInteger_t _pos)
{
	if (!_s)
		return NULL;
	if (_pos < 0 || MemeVariableBuffer_size(_s) <= _pos)
		return NULL;

	return MemeVariableBuffer_data(_s) + _pos;
}

MEME_EXTERN_C MEME_API MemeByte_t*
MEME_STDCALL MemeVariableBuffer_at(MemeVariableBuffer_t _s, MemeInteger_t _pos)
{
	if (!_s)
		return NULL;
	if (_pos < 0 || MemeVariableBuffer_size(_s) <= _pos)
		return NULL;

	return MemeVariableBuffer_dataWithNotConst(_s) + _pos;
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_indexOfWithBytes(
	MemeVariableBuffer_Const_t _s, MemeInteger_t _offset, const MemeByte_t* _needle, MemeInteger_t _needle_len)
{
	return MemeString_indexOfWithUtf8bytes(
		(MemeString_Const_t)_s, _offset, _needle, _needle_len, MemeFlag_AllSensitive);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_indexOfWithOther(
	MemeVariableBuffer_Const_t _s, MemeInteger_t _offset, MemeVariableBuffer_Const_t _other)
{
	return MemeString_indexOfWithOther(
		(MemeString_Const_t)_s, _offset, (MemeString_Const_t)_other, MemeFlag_AllSensitive);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_indexOfWithByte(
	MemeVariableBuffer_Const_t _s, MemeInteger_t _offset, MemeByte_t _byte)
{
    return MemeString_indexOfWithByte(
        (MemeString_Const_t)_s, _offset, _byte, MemeFlag_AllSensitive);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_lastIndexOfWithBytes(
	MemeVariableBuffer_Const_t _s, MemeInteger_t _limit,
	const MemeByte_t* _needle, MemeInteger_t _needle_len)
{
    return MemeString_lastIndexOfWithUtf8bytes(
        (MemeString_Const_t)_s, _limit, _needle, _needle_len, MemeFlag_AllSensitive);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_lastIndexOfWithOther(
	MemeVariableBuffer_Const_t _s, MemeInteger_t _limit,
	MemeVariableBuffer_Const_t _other)
{
    return MemeString_lastIndexOfWithUtf8bytes(
        (MemeString_Const_t)_s, _limit,
        MemeVariableBuffer_data(_other), MemeVariableBuffer_size(_other),
        MemeFlag_AllSensitive);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_lastIndexOfWithByte(
	MemeVariableBuffer_Const_t _s, MemeInteger_t _limit, MemeByte_t _byte)
{
    return MemeString_lastIndexOfWithByte(
        (MemeString_Const_t)_s, _limit, _byte, MemeFlag_AllSensitive);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_countWithBytes(
	MemeVariableBuffer_Const_t _s,
	const MemeByte_t* _needle, MemeInteger_t _needle_len)
{
	const MemeInteger_t total = MemeVariableBuffer_size(_s);
	MemeInteger_t match_count = 0;
	MemeInteger_t pos = 0;

	// Empty needle can never match; needle longer than buffer cannot match either.
	if (_needle_len <= 0 || _needle_len > total)
		return 0;
	if (_needle_len == 1)
		return MemeString_matchCountWithUtf8bytes(
			(MemeString_Const_t)_s, 0, _needle, 1, MemeFlag_AllSensitive);

	// Non-overlapping: after a hit, resume search strictly past the matched region.
	while (pos <= total - _needle_len)
	{
		const MemeInteger_t idx = MemeVariableBuffer_indexOfWithBytes(
			_s, pos, _needle, _needle_len);
		if (idx < 0)
			break;
		++match_count;
		pos = idx + _needle_len;
	}
	return match_count;
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_countWithByte(
	MemeVariableBuffer_Const_t _s, MemeByte_t _byte)
{
	return MemeString_matchCountWithUtf8bytes(
		(MemeString_Const_t)_s, 0, &_byte, 1, MemeFlag_AllSensitive);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_appendWithByte(MemeVariableBuffer_t _s, MemeByte_t _byte)
{
	assert(_s && "MemeVariableBuffer_appendWithByte");

	return MemeVariableBuffer_appendWithRepeatBytes(_s, 1, _byte);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_prependWithByte(mmvb_ptr_t _s, MemeByte_t _byte)
{
	assert(_s && "MemeVariableBuffer_prependWithByte");

	return MemeVariableBuffer_prependWithBytes(_s, &_byte, 1);
}

/*
 * If _buf points into the buffer's own byte range, copy _len bytes to a heap staging
 * block so the caller can mutate the buffer safely (shifts or reallocation would
 * invalidate _buf).  On success *_staged is the pointer to read from (_buf
 * unchanged for non-aliasing sources, the staging block otherwise) and
 * *_staging is the block to free (or NULL).  Returns 0 or MGEC__NOMEM;
 * on failure nothing is allocated and the buffer is untouched.
 */
static MemeInteger_t
__MemeVariableBuffer_stageIfAliased(
	const MemeByte_t* own, MemeInteger_t own_size, const MemeByte_t* _buf, MemeInteger_t _len,
	const MemeByte_t** _staged, MemeByte_t** _staging)
{
	MemeByte_t* block = NULL;

	*_staging = NULL;
	*_staged = _buf;

	if (MG_SYM__UNLIKELY(_buf == NULL || _len <= 0))
		return 0;
	if (own == NULL || own_size <= 0)
		return 0;
	if ((uintptr_t)_buf - (uintptr_t)own >= (uintptr_t)own_size)
		return 0;

	block = (MemeByte_t*)mmmem_malloc((size_t)_len);
	if (block == NULL)
		return MGEC__NOMEM;
	memcpy(block, _buf, (size_t)_len);
	*_staging = block;
	*_staged = block;
	return 0;
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_prependWithBytes(
	mmvb_ptr_t _s, const MemeByte_t* _buf, MemeInteger_t _len)
{
	MemeString_Const_t s = (MemeString_Const_t)_s;
	const MemeByte_t* src = NULL;
	MemeByte_t* staging = NULL;
	MemeInteger_t result = 0;

	assert(s && "MemeVariableBuffer_prependWithBytes");
	assert(MemeStringImpl_isModifiableType(MMSTR__GET_IMPLTYPE(s)) == 1
		&& "MemeVariableBuffer_prependWithBytes");

	if (MG_SYM__UNLIKELY(_buf == NULL))
		_len = 0;
	else if (_len < 0)
		_len = strlen((const char*)_buf);

	if (_len == 0)
		return 0;

	/* Self-referential source slices (any pointer inside _s's own byte range)
	 * are snapshotted first; prepend shifts/reallocates _s, so reading _buf
	 * later would see moved or freed memory. */
	result = __MemeVariableBuffer_stageIfAliased(
		MemeVariableBuffer_data(_s), MemeVariableBuffer_size(_s), _buf, _len, &src, &staging);
	if (result)
		return result;

	switch (MMSTR__GET_IMPLTYPE(s))
	{
	case MemeString_ImplType_small:
	{
		if (0 == MemeStringSmall_canBeAppendIt((const MemeStringSmall_t*)s, _len))
		{
			result = MemeStringSmall_prependWithBytes((MemeStringSmall_t*)s, src, _len);
		}
		else {
			result = MemeStringImpl_capacityExpansionWithModifiable(
				(MemeStringStack_t*)s, MemeStringSmall_byteSize(&s->small_) + _len);
			if (result == 0)
				result = MemeStringMedium_prependWithBytes((MemeStringMedium_t*)s, src, _len);
		}
	} break;
	case MemeString_ImplType_medium:
	{
		result = MemeStringMedium_prependWithBytes((MemeStringMedium_t*)s, src, _len);
	} break;
	default: {
		result = MGEC__OPNOTSUPP;
	} break;
	}

	if (staging != NULL)
		mmmem_free(staging);

	return result;
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_prependWithOther(
	mmvb_ptr_t _s, mmvb_cptr_t _other)
{
	mmstr_ptr_t str = (mmstr_ptr_t)_s;

	assert(str != NULL && "MemeVariableBuffer_prependWithOther");
	assert(_other != NULL && "MemeVariableBuffer_prependWithOther");
	assert(MemeStringImpl_isModifiableType(MMSTR__GET_IMPLTYPE(str)) == 1
		&& "MemeVariableBuffer_prependWithOther");

	if (MG_SYM__UNLIKELY(MemeVariableBuffer_size(_other) == 0))
		return 0;

	/* Self-object prepend (str == _other) is handled by prependWithBytes:
	 * the overlapping source range is staged before any mutation. */
	return MemeVariableBuffer_prependWithBytes(
		_s, MemeVariableBuffer_data(_other), MemeVariableBuffer_size(_other));
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_startsMatchWithBytes(
	MemeVariableBuffer_Const_t _s, const MemeByte_t* _needle, MemeInteger_t _needle_len)
{
    return MemeString_startsMatchWithUtf8bytes(
        (MemeString_Const_t)_s, _needle, _needle_len, MemeFlag_AllSensitive);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_endsMatchWithBytes(
	MemeVariableBuffer_Const_t _s, const MemeByte_t* _needle, MemeInteger_t _needle_len)
{
    return MemeString_endsMatchWithUtf8bytes(
        (MemeString_Const_t)_s, _needle, _needle_len, MemeFlag_AllSensitive);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_appendWithBytes(
	MemeVariableBuffer_t _s, const MemeByte_t* _buf, MemeInteger_t _len)
{
	MemeString_Const_t s = (MemeString_Const_t)_s;
	const MemeByte_t* src = NULL;
	MemeByte_t* staging = NULL;
	MemeInteger_t result = 0;

	assert(s && "MemeVariableBuffer_appendWithBytes");
	assert(MemeStringImpl_isModifiableType(MMSTR__GET_IMPLTYPE(s)) == 1
		&& "MemeVariableBuffer_appendWithBytes");

	if (MG_SYM__UNLIKELY(_buf == NULL))
		_len = 0;
	else if (_len < 0)
		_len = strlen((const char*)_buf);

	/* Self-referential source slices (any pointer inside _s's own byte range)
	 * are snapshotted first so growth/reallocation cannot invalidate _buf. */
	result = __MemeVariableBuffer_stageIfAliased(
		MemeVariableBuffer_data(_s), MemeVariableBuffer_size(_s), _buf, _len, &src, &staging);
	if (result)
		return result;

	switch (MMSTR__GET_IMPLTYPE(s))
	{
	case MemeString_ImplType_small:
	{
		if (0 == MemeStringSmall_canBeAppendIt((const MemeStringSmall_t*)s, _len))
		{
			result = MemeStringSmall_appendWithBytes((MemeStringSmall_t*)s, src, _len);
		}
		else {
			result = MemeStringImpl_capacityExpansionWithModifiable(
				(MemeStringStack_t*)s, MemeStringSmall_byteSize(&s->small_) + _len);
			if (result == 0)
				result = MemeStringMedium_appendWithBytes((MemeStringMedium_t*)s, src, _len);
		}
	} break;
	case MemeString_ImplType_medium:
	{
		result = MemeStringMedium_appendWithBytes((MemeStringMedium_t*)s, src, _len);
	} break;
	default: {
		result = MGEC__OPNOTSUPP;
	} break;
	}

	if (staging != NULL)
		mmmem_free(staging);

	return result;
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_appendWithRepeatBytes(
	MemeVariableBuffer_t _s, MemeInteger_t _count, MemeByte_t _byte)
{
	MemeString_Const_t s = (MemeString_Const_t)_s;

	assert(s && "MemeVariableBuffer_appendWithRepeatBytes");
	assert(MemeStringImpl_isModifiableType(MMSTR__GET_IMPLTYPE(s)) == 1
		&& "MemeVariableBuffer_appendWithRepeatBytes");
	assert(_count >= 0 && "MemeVariableBuffer_appendWithRepeatBytes");

	switch (MMSTR__GET_IMPLTYPE(s))
	{
	case MemeString_ImplType_small:
	{
		//int result = 0;
		if (0 == MemeStringSmall_canBeAppendIt((const MemeStringSmall_t*)s, _count))
		{
			return MemeStringSmall_appendWithByte((MemeStringSmall_t*)s, _count, _byte);
		}
		else {
			int result = MemeStringImpl_capacityExpansionWithModifiable(
				(MemeStringStack_t*)s, MemeStringSmall_byteSize(&s->small_) + _count);
			if (result)
				return result;
			return MemeStringMedium_appendWithByte((MemeStringMedium_t*)s, _count, _byte);
		}
	} break;
	case MemeString_ImplType_medium:
	{
		return MemeStringMedium_appendWithByte((MemeStringMedium_t*)s, _count, _byte);
	};
	default: {
		return (MGEC__OPNOTSUPP);
	} break;
	}

	//return 0;
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_appendWithOther(
	MemeVariableBuffer_t _s, MemeVariableBuffer_Const_t _other)
{
	mmstr_ptr_t str = (mmstr_ptr_t)_s;

	assert(str != NULL && "MemeVariableBuffer_appendWithOther");
	assert(_other != NULL && "MemeVariableBuffer_appendWithOther");
	assert(MemeStringImpl_isModifiableType(MMSTR__GET_IMPLTYPE(str)) == 1
		&& "MemeVariableBuffer_appendWithOther");

	if (MG_SYM__UNLIKELY(MemeVariableBuffer_size(_other) == 0))
		return 0;

	/* Self-object append (str == _other) is handled by appendWithBytes:
	 * the overlapping source range is staged before any mutation. */
	return MemeVariableBuffer_appendWithBytes(
		_s, MemeVariableBuffer_data(_other), MemeVariableBuffer_size(_other));
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_insertWithBytes(
	MemeVariableBuffer_t _s, MemeInteger_t _pos, const MemeByte_t* _buf, MemeInteger_t _len)
{
    MemeString_Const_t s = (MemeString_Const_t)_s;
    const MemeByte_t* src = NULL;
    MemeByte_t* staging = NULL;
    MemeInteger_t result;

    assert(s != 0 && "MemeVariableBuffer_insertWithBytes");
    assert(MemeStringImpl_isModifiableType(MMSTR__GET_IMPLTYPE(s)) == 1
        && "MemeVariableBuffer_insertWithBytes");

	if ((_len < 0))
		_len = strlen((const char*)_buf);
	if ((_buf == NULL || _len == 0))
		return (MGEC__INVAL);
	if (_pos < 0 || _pos > MemeStringImpl_byteSize(s))
		return (MGEC__INVAL);

    /* Self-alias: the source pointer lies inside _s's own byte range.  The
       insert may promote small->medium or realloc the medium storage, which
       would invalidate _buf before it is read; stage a snapshot first. */
    result = __MemeVariableBuffer_stageIfAliased(
        MemeVariableBuffer_data(_s), MemeVariableBuffer_size(_s), _buf, _len, &src, &staging);
    if (result)
        return result;

    switch (MMSTR__GET_IMPLTYPE(s))
    {
    case MemeString_ImplType_small:
    {
        if (0 == MemeStringSmall_canBeAppendIt((const MemeStringSmall_t*)s, _len))
        {
            result = MemeStringSmall_insertWithBytes((MemeStringSmall_t*)s, _pos, src, _len);
        }
        else {
            result = MemeStringImpl_capacityExpansionWithModifiable(
                (MemeStringStack_t*)s, MemeStringSmall_byteSize(&s->small_) + _len);
            if (result == 0)
                result = MemeStringMedium_insertWithBytes((MemeStringMedium_t*)s, _pos, src, _len);
        }
    } break;
    case MemeString_ImplType_medium:
    {
        result = MemeStringMedium_insertWithBytes((MemeStringMedium_t*)s, _pos, src, _len);
    } break;
    default: {
        result = MGEC__OPNOTSUPP;
    } break;
    }

    if (staging != NULL)
        mmmem_free(staging);

    return result;
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_clear(MemeVariableBuffer_t _s)
{
	MemeString_t s = (MemeString_t)_s;

	assert(s != NULL && "MemeVariableBuffer_clear");
	assert(MemeStringImpl_isModifiableType(MMSTR__GET_IMPLTYPE(s)) == 1);

	switch (MMSTR__GET_IMPLTYPE(s)) {
	case MemeString_ImplType_small:
	{
		MemeStringSmall_clear(&(s->small_));
	} break;
	case MemeString_ImplType_medium:
	{
		MemeStringMedium_clear(&(s->medium_));
	} break;
	default: {
		return (MGEC__OPNOTSUPP);
	} break;
	}

	return 0;
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_insertWithByte(
	MemeVariableBuffer_t _s, MemeInteger_t _pos, MemeByte_t _byte)
{
	assert(_s && "MemeVariableBuffer_insertWithByte");

	return MemeVariableBuffer_insertWithBytes(_s, _pos, &_byte, 1);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_resize(MemeVariableBuffer_t _s, MemeInteger_t _size)
{
	return MemeVariableBuffer_resizeWithByte(_s, _size, 0);
}

MEME_EXTERN_C MEME_API mgec_t MEME_STDCALL MemeVariableBuffer_resizeAndOverwrite(mmvb_ptr_t _b, mmint_t _size)
{
    mmstr_ptr_t s = (mmstr_ptr_t)_b;
	
    assert(s != NULL  && "MemeVariableBuffer_resizeAndOverwrite");
    assert(_size >= 0 && "MemeVariableBuffer_resizeAndOverwrite");
    assert(MemeStringImpl_isModifiableType(MMSTR__GET_IMPLTYPE(s)) == 1 && "MemeVariableBuffer_resizeAndOverwrite");

	switch (MMSTR__GET_IMPLTYPE(s)) {
	case mmstr_impltype_small: {
		if (_size <= MMSTR__GET_SMALL_BUF_MAX_SIZE)
			return MemeStringSmall_resizeAndOverwrite((MemeStringSmall_t*)s, _size);
		else {
            int rc = MemeStringImpl_capacityExpansionWithModifiable((mmstrstk_t*)s, _size);
            if (rc)
                return rc;
			
            return MemeStringMedium_resizeAndOverwrite((MemeStringMedium_t*)s, _size);
		}
	} break;
	case mmstr_impltype_medium: {
        return MemeStringMedium_resizeAndOverwrite((MemeStringMedium_t*)s, _size);
    } break;
    default: {
        return MGEC__OPNOTSUPP;
    } break;
	}

	//return 0;
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_resizeWithByte(MemeVariableBuffer_t _s, MemeInteger_t _size, MemeByte_t _byte)
{
	MemeString_t s = (MemeString_t)_s;

	assert(s != NULL && "MemeVariableBuffer_resizeWithByte");
	assert(_size >= 0 && "MemeVariableBuffer_resizeWithByte");
	assert(MemeStringImpl_isModifiableType(MMSTR__GET_IMPLTYPE(s)) == 1);

	switch (MMSTR__GET_IMPLTYPE(s)) {
	case MemeString_ImplType_small:
	{
		if (_size <= MMSTR__GET_SMALL_BUF_MAX_SIZE)
		{
			return MemeStringSmall_resizeWithByte((MemeStringSmall_t*)_s, _size, _byte);
		}
		else {
			int result = MemeStringImpl_capacityExpansionWithModifiable((MemeStringStack_t*)s, _size);
			if (result)
				return result;
			return MemeStringMedium_resizeWithByte((MemeStringMedium_t*)_s, _size, _byte);
		}
	} break;
	case MemeString_ImplType_medium:
	{
		return MemeStringMedium_resizeWithByte((MemeStringMedium_t*)_s, _size, _byte);
	} break;
	default: {
		return (MGEC__OPNOTSUPP);
	} break;
	}

	//return 0;
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_remove(
	MemeVariableBuffer_t _s, MemeInteger_t _pos, MemeInteger_t _count)
{
    MemeString_t s = (MemeString_t)_s;

    assert(s != NULL && "MemeVariableBuffer_remove");
    assert(MemeStringImpl_isModifiableType(MMSTR__GET_IMPLTYPE(s)) == 1);

	if (_pos < 0)
		_pos = 0;

	if (_count == 0)
		return 0;

    switch (MMSTR__GET_IMPLTYPE(s)) {
    case MemeString_ImplType_small:
    {
		return MemeStringSmall_remove ((MemeStringSmall_t*)_s, _pos, _count);
    } break;
    case MemeString_ImplType_medium:
    {
        return MemeStringMedium_remove((MemeStringMedium_t*)_s, _pos, _count);
    } break;
    default: {
        return (MGEC__OPNOTSUPP);
    } break;
    }

    //return 0;
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_releaseToBuffer(
	MemeVariableBuffer_t _s, MemeBufferStack_t* _out, MemeInteger_t _objectSize)
{
	MemeString_t s = (MemeString_t)_s;

	assert(s != NULL    && "MemeVariableBuffer_releaseToBuffer");
	assert(_out != NULL && "MemeVariableBuffer_releaseToBuffer");

	switch (MMSTR__GET_IMPLTYPE(s))
	{
	case MemeString_ImplType_small:
	{
		MemeBufferStack_initByBytes(
			_out, MEME_STRING__OBJECT_SIZE, 
			MemeVariableBuffer_data(_s), MemeVariableBuffer_size(_s));
		MemeStringSmall_clear(&(s->small_));
		return 0;
	} break;
	case MemeString_ImplType_medium:
	{
		MemeByte_t* data_pointer = s->medium_.real_;
		int result = MemeStringLarge_initAndTakeover(
			(MemeStringLarge_t*)_out, data_pointer,
			MemeStringMedium_realByteSize (&(s->medium_)),
			MemeStringMedium_frontCapacity(&(s->medium_)), s->medium_.size_
		);
		if (result)
			return result;

		s->medium_.real_ = NULL;
		MemeStringMedium_reset(&(s->medium_));

		return 0;
	} break;
	default:
	{
		return (MGEC__OPNOTSUPP);
	} break;
	}
}

/**
 * @brief Transfer the content of a MemeVariableBuffer into a stack string
 *        without copying heap memory where possible.
 *
 * Implementation dispatches on the internal storage type of @p _s:
 *
 *  <b>Small storage</b>
 *   - @c memcpy the entire small-string struct into @p _out (fixed
 *     @c MEME_STRING__OBJECT_SIZE bytes, regardless of @p _objectSize).
 *   - Strip trailing null bytes via @c MemeStringSmall_shrinkTailZero().
 *   - Clear the source slot via @c MemeStringSmall_clear().
 *   - Return @c 0.  Cannot fail.
 *
 *  <b>Medium storage</b>
 *   - Snapshot @c real_ (the heap buffer pointer) from the medium struct.
 *   - Call @c MemeStringLarge_initAndTakeover() to hand the pointer, total
 *     capacity, front-capacity, and content size directly to @p _out as a
 *     large-string object — no heap allocation, no data copy.
 *   - On failure of the takeover, return the error immediately.  @p _out is
 *     indeterminate; @p _s still owns the buffer.
 *   - Strip trailing null bytes via @c MemeStringLarge_shrinkTailZero().
 *   - Null @c s->medium_.real_ and call @c MemeStringMedium_reset() to mark
 *     the source as empty.  These steps happen only after a successful
 *     takeover, so the source buffer is never double-freed.
 *   - Return @c 0.
 *
 *  <b>All other types</b>
 *   - Return @c MGEC__OPNOTSUPP.  Neither @p _s nor @p _out is modified.
 *
 * @param[in,out] _s          Variable buffer to release.  Must be non-NULL.
 *                            Left empty on success; unchanged on failure.
 * @param[out]    _out        Uninitialized raw storage for the result.
 *                            Must be non-NULL.  Indeterminate on medium
 *                            takeover failure; untouched on MGEC__OPNOTSUPP.
 * @param[in]     _objectSize Accepted but currently unused by the
 *                            implementation.
 *
 * @return @c 0 on success, @c MGEC__OPNOTSUPP for unsupported types, or a
 *         non-zero error code from @c MemeStringLarge_initAndTakeover.
 */
static MemeInteger_t
__MemeVariableBuffer_releaseToStringImpl(
	MemeVariableBuffer_t _s, MemeStringStack_t* _out,
	MemeInteger_t _objectSize, int _trim_tail_zero);

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_releaseToString(
	MemeVariableBuffer_t _s, MemeStringStack_t* _out, MemeInteger_t _objectSize)
{
	return __MemeVariableBuffer_releaseToStringImpl(_s, _out, _objectSize, 1);
}

/*
 * Shared implementation for releaseToString() and its exact-length variant.
 * With _trim_tail_zero != 0 the trailing 0x00 data bytes are removed exactly
 * as the documented MemeVariableBuffer_releaseToString() behaviour; with 0
 * the byte length (including trailing 0x00 data bytes) is preserved.
 */
static MemeInteger_t
__MemeVariableBuffer_releaseToStringImpl(
	MemeVariableBuffer_t _s, MemeStringStack_t* _out,
	MemeInteger_t _objectSize, int _trim_tail_zero)
{
	MemeString_t s = (MemeString_t)_s;

	assert(s != NULL    && "MemeVariableBuffer_releaseToString");
	assert(_out != NULL && "MemeVariableBuffer_releaseToString");

	switch (MMSTR__GET_IMPLTYPE(s))
	{
	case MemeString_ImplType_small:
	{
		memcpy(_out, &(s->small_), MEME_STRING__OBJECT_SIZE);
		if (_trim_tail_zero)
			MemeStringSmall_shrinkTailZero((MemeStringSmall_t*)_out);
		MemeStringSmall_clear(&(s->small_));
		return 0;
	} break;
	case MemeString_ImplType_medium:
	{
		MemeByte_t* data_pointer = s->medium_.real_;
		int result = MemeStringLarge_initAndTakeover(
			(MemeStringLarge_t*)_out, data_pointer,
			MemeStringMedium_realByteSize (&(s->medium_)),
			MemeStringMedium_frontCapacity(&(s->medium_)), s->medium_.size_
		);
		if (result)
			return result;
		if (_trim_tail_zero)
			MemeStringLarge_shrinkTailZero((MemeStringLarge_t*)_out);

		s->medium_.real_ = NULL;
		MemeStringMedium_reset(&(s->medium_));
		return 0;
	} break;
	default:
	{
		return (MGEC__OPNOTSUPP);
	} break;
	}
}

MemeInteger_t
MemeVariableBufferImpl_releaseToStringExact(
	MemeVariableBuffer_t _s, MemeStringStack_t* _out, MemeInteger_t _objectSize)
{
	return __MemeVariableBuffer_releaseToStringImpl(_s, _out, _objectSize, 0);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_split(
	MemeVariableBuffer_Const_t _s, const MemeByte_t* _key, MemeInteger_t _key_len,
	MemeFlag_SplitBehavior_t _sb, MemeVariableBufferStack_t* _out, MemeInteger_t* _out_count,
	MemeInteger_t* _search_index
)
{
	return MemeStringStack_split(
		(const mmstrstk_t*)_s, (const char*)_key, _key_len, _sb, MemeFlag_AllSensitive,
		(mmstrstk_t*)_out, MMSTR__OBJ_SIZE, _out_count, _search_index);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_reserve(MemeVariableBuffer_t _s, MemeInteger_t _size)
{
	assert(_s != NULL && "MemeVariableBuffer_reserve");
	assert(_size >= 0 && "MemeVariableBuffer_reserve");
	assert(MemeStringImpl_isModifiableType(MMSTR__GET_IMPLTYPE((MemeString_t)_s)) == 1);

	return MemeStringImpl_capacityExpansionWithModifiable((MemeStringStack_t*)_s, _size);
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL MemeVariableBuffer_selfChop(MemeVariableBuffer_t _s, MemeInteger_t _n)
{
	assert(_s != NULL && "MemeVariableBuffer_selfChop");
	assert(MemeStringImpl_isModifiableType(MMSTR__GET_IMPLTYPE((MemeString_t)_s)) == 1);

	if (_n <= 0)
		return 0;
	else if (_n > MemeStringImpl_byteSize((MemeString_t)_s)) 
	{
		MemeVariableBuffer_clear(_s);
		return 0;
	}

	switch (MMSTR__GET_IMPLTYPE((mmstr_cptr_t)_s)) 
	{
	case MemeString_ImplType_small:
	{
		MemeStringSmall_byteSizeOffsetAndSetZero(&(((MemeString_t)_s)->small_), _n);
	} break;
	case MemeString_ImplType_medium:
	{
		MemeStringMedium_byteSizeOffsetAndSetZero(&(((MemeString_t)_s)->medium_), _n);
	} break;
	default: {
		return (MGEC__OPNOTSUPP);
	} break;
	}
	return 0;
}

MEME_EXTERN_C MEME_API MemeInteger_t MEME_STDCALL MemeVariableBuffer_capacityCorrectness(MemeVariableBuffer_Const_t _s)
{
	if (_s == NULL)
		return 0;

	if (MemeString_maxByteCapacity((MemeString_Const_t)_s) ==
		MemeString_availableByteCapacity((MemeString_Const_t)_s) + MemeStringImpl_byteSize((MemeString_Const_t)_s))
		return 1;
	else
		return 0;
}

/* No tables or heap allocations. This search also runs after the first write. */
static mmint_t MemeVariableBuffer_findMatch(
	const mmbyte_t* data, mmint_t size, const mmbyte_t* pattern, mmint_t len)
{
	if (size < len)
		return -1;
	if (*data == *pattern && (len == 1 || !memcmp(data, pattern, (size_t)len)))
		return 0;
	if (len == 1) {
		const mmbyte_t* hit = (const mmbyte_t*)memchr(data + 1, *pattern, (size_t)(size - 1));
		return hit ? hit - data : -1;
	}
	return MemeImpl_shortForwardSearch(data, size, pattern, len, MemeFlag_AllSensitive);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_replace(
	mmvb_ptr_t _s,
	const MemeByte_t* _from, MemeInteger_t _from_len,
	const MemeByte_t* _to, MemeInteger_t _to_len,
	MemeInteger_t _max_count)
{
	assert(_s && "MemeVariableBuffer_replace");
	mmstr_ptr_t s = (mmstr_ptr_t)_s;
	const int type = MMSTR__GET_IMPLTYPE(s);
	assert(MemeStringImpl_isModifiableType(type));

	if (_from_len < 0 || _to_len < 0)
		return MGEC__INVAL;
	if (!_from_len || !_max_count)
		return 0;
	if (!_from || (!_to && _to_len))
		return MGEC__INVAL;

	mmint_t total;
	mmbyte_t* data;
	if (type == MemeString_ImplType_small) {
		total = MemeStringSmall_byteSize(&s->small_);
		data = s->small_.buffer_;
		/* For inline data, keep direct equal-size overwrites when both
		 * inputs remain stable. Aliased ranges use the general path below. */
		if (_to_len == _from_len &&
			(uintptr_t)_from - (uintptr_t)data >= (uintptr_t)total &&
			(uintptr_t)_to - (uintptr_t)data >= (uintptr_t)total) {
			for (mmint_t pos = 0; pos <= total - _from_len; ) {
				if (memcmp(data + pos, _from, (size_t)_from_len)) {
					++pos;
					continue;
				}
				memcpy(data + pos, _to, (size_t)_to_len);
				if (_max_count > 0 && !--_max_count)
					break;
				pos += _from_len;
			}
			return 0;
		}
	} else if (type == MemeString_ImplType_medium) {
		total = s->medium_.size_;
		data = MemeStringMedium_data(&s->medium_);
	} else {
		return MGEC__OPNOTSUPP;
	}
	const mmint_t first = MemeVariableBuffer_findMatch(data, total, _from, _from_len);
	if (first < 0)
		return 0;

	const mmint_t delta = _to_len - _from_len;
	mmint_t remaining = _max_count > 0 ? _max_count : total;
	mmint_t growth = 0;
	if (delta > 0) {
		/* Only growth needs a counting pass. Stop at the caller's limit. */
		mmint_t count = 1;
		if (_from_len == 1 && remaining >= total - first) {
			count += mmsimd_u8_count(data + first + 1, total - first - 1, *_from);
		} else {
			mmint_t pos = first + _from_len;
			while (count < remaining) {
				const mmint_t gap = MemeVariableBuffer_findMatch(data + pos, total - pos, _from, _from_len);
				if (gap < 0)
					break;
				pos += gap + _from_len;
				++count;
			}
		}
		if (count > ((mmint_t)MMSTR__MAX_BYTE_SIZE - total) / delta)
			return MGEC__2BIG;
		growth = count * delta;
		remaining = count;
	}

	/* Preserve the replacement across both reallocation and in-place writes.
	 * One byte (including the old terminator) needs no heap snapshot. */
	mmbyte_t byte;
	mmbyte_t* staging = NULL;
	if (_to_len == 1) {
		byte = *_to;
		_to = &byte;
	} else if (_to_len) {
		const mmint_t rc = __MemeVariableBuffer_stageIfAliased(
			data, total, _to, _to_len, &_to, &staging);
		if (rc)
			return rc;
	}

	mmbyte_t* write;
	if (growth) {
		/* Keep the historical small-to-medium promotion. Reuse spare space
		 * on medium buffers instead of growing on every replacement. */
		if (type == MemeString_ImplType_small ||
			growth > MemeStringMedium_availableByteCapacity(&s->medium_)) {
			const mmint_t rc = MemeVariableBuffer_reserve(_s, total + growth);
			if (rc) {
				if (staging)
					mmmem_free(staging);
				return rc;
			}
			data = MemeStringMedium_data(&s->medium_);
		}
		/* No gaps or untouched suffix. The count proves that every byte
		 * from the first match on is replaced, even with a finite limit. */
		if (remaining * _from_len == total - first) {
			write = data + total + growth;
			MemeStringImpl_fillRepeat(data + first, _to, (size_t)_to_len, (size_t)(total + growth - first));
			goto finish;
		}
		memmove(data + first + growth, data + first, (size_t)(total - first));
	}

	write = data + first;
	const mmbyte_t* read = write + growth;
	const mmbyte_t* end = data + total + growth;
	do {
		/* Before overwriting this exact match, use it as the pattern for
		 * the next one. This keeps even an aliased _from valid without a
		 * snapshot or an array of positions. Never search inserted bytes. */
		const mmbyte_t* tail = read + _from_len;
		mmint_t bytes = _to_len;
		/* Batch adjacent matches before moving or overwriting any of them. */
		while (--remaining && end - tail >= _from_len && *tail == *read &&
			(_from_len == 1 || !memcmp(tail, read, (size_t)_from_len))) {
			tail += _from_len;
			bytes += _to_len;
		}
		const mmint_t gap = remaining && end - tail > _from_len
			? MemeVariableBuffer_findMatch(tail, end - tail, read, _from_len) : -1;
		const mmint_t span = gap < 0 ? end - tail : gap;

		/* After k replacements the unread bytes lead the output by
		 * growth - k * delta >= 0. Move each intervening run at most once. */
		if (bytes)
			MemeStringImpl_fillRepeat(write, _to, (size_t)_to_len, (size_t)bytes);
		write += bytes;
		if (span && write != tail)
			memmove(write, tail, (size_t)span);
		write += span;
		read = tail + span;
	} while (read != end);

finish:
	if (staging)
		mmmem_free(staging);
	/* Space was secured before the first write. Commit length and NUL once. */
	return delta ? MemeVariableBuffer_resizeAndOverwrite(_s, write - data) : 0;
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_slice(
	mmvb_cptr_t _s,
	MemeInteger_t _pos, MemeInteger_t _count,
	mmvbstk_t* _out, mmint_t _object_size)
{
	assert(_s != NULL && "MemeVariableBuffer_slice");
	assert(_out != NULL && "MemeVariableBuffer_slice");

	const MemeInteger_t total = MemeVariableBuffer_size(_s);

	/* pos out of range: return empty buffer */
	if (_pos < 0 || _pos > total)
	{
		if (_object_size > 0)
		{
			int rc = MemeVariableBufferStack_init(_out, (size_t)_object_size);
			if (rc)
				return rc;
		}
		else
		{
			int rc = MemeVariableBuffer_clear((MemeVariableBuffer_t)_out);
			if (rc)
				return rc;
		}
		return 0;
	}

	if (_count < 0 || _pos + _count > total)
		_count = total - _pos;

	if (_object_size > 0)
	{
		int rc = MemeVariableBufferStack_init(_out, (size_t)_object_size);
		if (rc)
			return rc;
	}
	else
	{
		int rc = MemeVariableBuffer_clear((MemeVariableBuffer_t)_out);
		if (rc)
			return rc;
	}

	return MemeVariableBuffer_appendWithBytes(
		(MemeVariableBuffer_t)_out,
		MemeVariableBuffer_data(_s) + _pos, _count);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeVariableBuffer_reverse(mmvb_ptr_t _s)
{
	MemeString_t s = (MemeString_t)_s;

	assert(s != NULL && "MemeVariableBuffer_reverse");
	assert(MemeStringImpl_isModifiableType(MMSTR__GET_IMPLTYPE(s)) == 1
		&& "MemeVariableBuffer_reverse");

	switch (MMSTR__GET_IMPLTYPE(s)) {
	case MemeString_ImplType_small:
	case MemeString_ImplType_medium:
		break;
	default:
		return (MGEC__OPNOTSUPP);
	}

	MemeByte_t* data = MemeVariableBuffer_dataWithNotConst(_s);
	const MemeInteger_t size = MemeVariableBuffer_size(_s);

	for (MemeInteger_t i = 0, j = size - 1; i < j; ++i, --j) {
		const MemeByte_t tmp = data[i];
		data[i] = data[j];
		data[j] = tmp;
	}

	return 0;
}
