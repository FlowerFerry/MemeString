
#include "meme/buffer.h"
#include "meme/string.h"
#include "meme/unsafe/string_view.h"
#include "meme/unsafe/buffer_view.h"
#include "meme/impl/string.h"

#include <errno.h>
#include <assert.h>
#include <string.h>

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeBufferStack_init(mmbufstk_t* _out, size_t _object_size)
{
	return MemeStringStack_init((MemeStringStack_t*)_out, _object_size);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeBufferStack_initByOther(
	mmbufstk_t* _out, size_t _object_size, const mmbufstk_t* _other)
{
	return MemeStringStack_initByOther((MemeStringStack_t*)_out, _object_size, (MemeString_Const_t)_other);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeBufferStack_initByString(
	mmbufstk_t* _out, size_t _object_size, mmstr_cptr_t _s)
{
    return MemeStringStack_initByOther((MemeStringStack_t*)_out, _object_size, _s);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeBufferStack_initByBytes(
	mmbufstk_t* _out, size_t _object_size, const MemeByte_t* _utf8, MemeInteger_t _len)
{
	assert(_out != NULL && "MemeBufferStack_initByBytes");

	if (MEGO_SYMBOL__UNLIKELY(MemeStringImpl_checkDeclaredObjSize(_object_size)))
		return (MGEC__INVAL);

	/* A null source or a negative length cannot describe any bytes. Buffer is a
	 * binary container with no strlen() fallback, so treat the request as
	 * "empty" and always leave _out in a valid, destructible state. */
	if (_utf8 == NULL || _len < 0)
		return MemeBufferStack_init(_out, _object_size);

	/* Length must fit the size_ bitfield (MMSTR_IMPLTYPE_BITS reserved for the
	 * storage tag). Reject impossible sizes but keep _out valid. */
	if ((size_t)_len > MMSTR__MAX_BYTE_SIZE) {
		MemeBufferStack_init(_out, _object_size);
		return MGEC__2BIG;
	}

	return MemeStringStack_initByU8bytesAndType(
		(MemeStringStack_t*)_out, _object_size, _utf8, _len, MemeString_StorageType_large);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeBufferStack_initByU8bytesAndType(
	mmbufstk_t* _out, size_t _object_size, const MemeByte_t* _utf8, MemeInteger_t _len, MemeBuffer_Storage_t _suggest)
{
	return MemeStringStack_initByU8bytesAndType(
		(mmsstk_t*)_out, _object_size, _utf8, _len, _suggest);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeBufferStack_initAndConditionalConvert(
	mmbufstk_t* _out, size_t _object_size, mmbuf_cptr_t _other)
{
    return MemeStringStack_initAndConditionalConvert(
		(mmstrstk_t*)_out, _object_size, (mmstr_cptr_t)_other);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeBufferStack_unInit(mmbufstk_t* _out, size_t _object_size)
{
	return MemeStringStack_unInit((MemeStringStack_t*)_out, _object_size);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeBufferStack_reset(
	mmbufstk_t* _out, size_t _object_size)
{
	return MemeStringStack_reset((MemeStringStack_t*)_out, _object_size);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeBufferStack_assign(
	mmbufstk_t* _s, size_t _object_size, const MemeBufferStack_t* _other)
{
	return MemeStringStack_assign((MemeStringStack_t*)_s, _object_size, (MemeString_Const_t)_other);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeBufferStack_regSize(const mmbufstk_t* _obj)
{
	return MemeStringStack_regSize((const mmstrstk_t*)_obj);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeBufferStack_objSize(const mmbufstk_t* _obj)
{
    return MemeStringStack_objSize((const mmstrstk_t*)_obj);
}

MEME_EXTERN_C MEME_API mmint_t
MEME_STDCALL MemeBufferStack_split(
	const mmbufstk_t* _buf, const mmbyte_t* _key, mmint_t _key_len, 
	mmflag_split_behav_t _sb,
	mmbufstk_t* MEGO_SYMBOL__RESTRICT _out, mmint_t _obj_size, 
	mmint_t* MEGO_SYMBOL__RESTRICT _out_count, 
	mmint_t* MEGO_SYMBOL__RESTRICT _search_index)
{
	return MemeStringStack_split(
		(const mmstrstk_t*)_buf, (const char*)_key, _key_len, _sb, MemeFlag_AllSensitive,
		(mmstrstk_t*)_out, _obj_size, _out_count, _search_index);
}

MEME_EXTERN_C MEME_API MemeBuffer_Storage_t
MEME_STDCALL MemeBuffer_storageType(MemeBuffer_Const_t _s)
{
	return MemeString_storageType((MemeString_Const_t)_s);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeBuffer_swap(MemeBuffer_t _lhs, MemeBuffer_t _rhs)
{
	return MemeString_swap((MemeString_t)_lhs, (MemeString_t)_rhs);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeBuffer_isNonempty(MemeBuffer_Const_t _s)
{
	return MemeString_isNonempty((MemeString_Const_t)_s);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeBuffer_isEmpty(MemeBuffer_Const_t _s)
{
	return MemeString_isEmpty((MemeString_Const_t)_s);
}

MEME_EXTERN_C MEME_API const mmbyte_t*
MEME_STDCALL MemeBuffer_at(mmbuf_cptr_t _s, mmint_t _pos)
{
    return MemeString_at((MemeString_Const_t)_s, _pos);
}

MEME_EXTERN_C MEME_API const MemeByte_t*
MEME_STDCALL MemeBuffer_data(MemeBuffer_Const_t _s)
{
	return MemeStringImpl_byteData((MemeString_Const_t)_s);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeBuffer_size(MemeBuffer_Const_t _s)
{
	return MemeStringImpl_byteSize((MemeString_Const_t)_s);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeBuffer_availableByteCapacity(MemeBuffer_Const_t _s)
{
	return MemeString_availableByteCapacity((MemeString_Const_t)_s);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeBuffer_isEqual(
	MemeBuffer_Const_t _s, const MemeByte_t* _buf, MemeInteger_t _len, int* _result)
{
	return MemeString_isEqual((MemeString_Const_t)_s, (const char*)_buf, _len, _result);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeBuffer_isEqualWithOther(
	MemeBuffer_Const_t _lhs, MemeBuffer_Const_t _rhs, int* _result)
{
	return MemeString_isEqualWithOther(
		(MemeString_Const_t)_lhs, (MemeString_Const_t)_rhs, _result);
}

MEME_EXTERN_C MEME_API mmint_t MEME_STDCALL MemeBuffer_isSharedStorageTypes(mmbuf_const_t _b)
{
    return MemeString_isSharedStorageTypes((mms_const_t)_b);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeBuffer_compare(mmbuf_cptr_t _lhs, mmbuf_cptr_t _rhs)
{
    return MemeString_compare((mmstr_cptr_t)_lhs, (mmstr_cptr_t)_rhs);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeBuffer_compareWithBytes(
    mmbuf_cptr_t _s, const mmbyte_t* _buf, mmint_t _len)
{
    return MemeString_compareByUtf8bytes((mmstr_cptr_t)_s, _buf, _len);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeBufferStack_slice(
    mmbufstk_t* _out, size_t _object_size,
    const mmbufstk_t* _s, mmint_t _pos, mmint_t _count)
{
    const mmbuf_cptr_t s = (mmbuf_cptr_t)_s;
    const mmint_t sz = MemeBuffer_size(s);
    if (_pos < 0 || _pos >= sz)
        return MemeBufferStack_init(_out, _object_size);
    if (_count < 0)
        _count = sz - _pos;
    else {
        const mmint_t avail = sz - _pos;
        if (_count > avail)
            _count = avail;
    }
    if (MemeBuffer_storageType(s) == MemeBuffer_UnsafeStorageType_view)
        return MemeBufferViewUnsafeStack_init(
            _out, _object_size, MemeBuffer_data(s) + _pos, _count);
    else
        return MemeBufferStack_initByBytes(
            _out, _object_size, MemeBuffer_data(s) + _pos, _count);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeBuffer_indexOfWithBytes(
	MemeBuffer_Const_t _s, MemeInteger_t _offset, const MemeByte_t* _needle, MemeInteger_t _needle_len)
{
	return MemeString_indexOfWithUtf8bytes(
		(MemeString_Const_t)_s, _offset, _needle, _needle_len, MemeFlag_AllSensitive);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeBuffer_indexOfWithOther(
	MemeBuffer_Const_t _s, MemeInteger_t _offset, MemeBuffer_Const_t _other)
{
	return MemeString_indexOfWithOther(
		(MemeString_Const_t)_s, _offset, (MemeString_Const_t)_other, MemeFlag_AllSensitive);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeBuffer_startsMatchWithBytes(
	MemeBuffer_Const_t _s, const MemeByte_t* _needle, MemeInteger_t _needle_len)
{
    return MemeString_startsMatchWithUtf8bytes(
        (MemeString_Const_t)_s, _needle, _needle_len, MemeFlag_AllSensitive);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeBuffer_startsMatchWithOther(MemeBuffer_Const_t _s, MemeBuffer_Const_t _other)
{
    return MemeString_startsMatchWithOther(
        (MemeString_Const_t)_s, (MemeString_Const_t)_other, MemeFlag_AllSensitive);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeBuffer_endsMatchWithBytes(
	MemeBuffer_Const_t _s, const MemeByte_t* _needle, MemeInteger_t _needle_len)
{
    return MemeString_endsMatchWithUtf8bytes(
        (MemeString_Const_t)_s, _needle, _needle_len, MemeFlag_AllSensitive);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeBuffer_endsMatchWithOther(MemeBuffer_Const_t _s, MemeBuffer_Const_t _other)
{
    return MemeString_endsMatchWithOther(
        (MemeString_Const_t)_s, (MemeString_Const_t)_other, MemeFlag_AllSensitive);
}

MEME_EXTERN_C MEME_API MemeInteger_t
MEME_STDCALL MemeBuffer_split(
	MemeBuffer_Const_t _s, const MemeByte_t* _key, MemeInteger_t _key_len, 
	MemeFlag_SplitBehavior_t _sb, MemeBufferStack_t* _out, MemeInteger_t* _out_count, 
	MemeInteger_t* _search_index
)
{
	return MemeStringStack_split(
		(const mmstrstk_t*)_s, (const char*)_key, _key_len, _sb, MemeFlag_AllSensitive,
		(mmstrstk_t*)_out, MMSTR__OBJ_SIZE, _out_count, _search_index);
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeBufferViewUnsafeStack_init(
	mmbufstk_t* _self,
    size_t _object_size,
	const MemeByte_t* _buf, MemeInteger_t _len
)
{	
	MemeStringViewUnsafe_t* p = (MemeStringViewUnsafe_t*)_self;

	assert(_self != NULL && MemeBufferViewUnsafeStack_init);

	if (MEGO_SYMBOL__UNLIKELY(MemeStringImpl_checkDeclaredObjSize(_object_size)))
		return (MGEC__INVAL);

    if (_buf == NULL)
	{
		p->reg_size_ = MMSTR__OBJ_REG_SIZE;
        p->data_ = NULL;
        p->size_ = 0;
        p->type_ = MemeBuffer_UnsafeStorageType_view;
        return 0;
    }

	if (_len < 0)
		_len = strlen((const char*)_buf);
	
	p->reg_size_ = MMSTR__OBJ_REG_SIZE;
	p->data_ = _buf;
	p->size_ = _len;
	p->type_ = MemeBuffer_UnsafeStorageType_view;
	return 0;
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeBufferViewUnsafeStack_initByOther(
	mmbufstk_t* _self,
	size_t _object_size,
	const mmbufstk_t* _other
)
{
	mmsstk_t* s = (mmsstk_t*)_self;
	
	assert(_self != NULL  && MemeBufferViewUnsafeStack_initByOther);
	assert(_other != NULL && MemeBufferViewUnsafeStack_initByOther);

	if (MEGO_SYMBOL__UNLIKELY(MemeStringImpl_checkDeclaredObjSize(_object_size)))
		return (MGEC__INVAL);

	if (MEGO_SYMBOL__UNLIKELY(MemeStringImpl_checkObjFootprint((mmstr_cptr_t)_other)))
		return (MGEC__OPNOTSUPP);

	if (MMSTR__GET_IMPLTYPE((mmstr_cptr_t)_other) == MemeString_ImplType_view)
	{
		memcpy(_self, _other, MMSTR__OBJ_SIZE);
		return 0;
	}
	else if (MemeString_isSharedStorageTypes((MemeString_t)_other) == 1)
	{
		return MemeStringStack_initByOther(s, _object_size, (MemeString_t)_other);
	}
	else {
		return MemeStringViewUnsafeStack_init(
			s, _object_size,
			MemeStringImpl_byteData((MemeString_t)_other),
			MemeStringImpl_byteSize((MemeString_t)_other));
	}
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeBufferViewUnsafeStack_initByString(
	mmbufstk_t* _self, size_t _object_size, const mmsstk_t* _other)
{
    return MemeBufferViewUnsafeStack_initByOther(_self, _object_size, (mmbufstk_t*)_other);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeBufferViewUnsafeStack_initByVariableBuffer(
	mmbufstk_t* _self, size_t _object_size, const mmvbstk_t* _other)
{
	mmsstk_t* s = (mmsstk_t*)_self;

	assert(_self != NULL  && MemeBufferViewUnsafeStack_initByOther);
	assert(_other != NULL && MemeBufferViewUnsafeStack_initByOther);

	if (MEGO_SYMBOL__UNLIKELY(MemeStringImpl_checkDeclaredObjSize(_object_size)))
		return (MGEC__INVAL);

	if (MEGO_SYMBOL__UNLIKELY(MemeStringImpl_checkObjFootprint((mmstr_cptr_t)_other)))
		return (MGEC__OPNOTSUPP);

	return MemeStringViewUnsafeStack_init(
		s, _object_size,
		MemeStringImpl_byteData((MemeString_t)_other),
		MemeStringImpl_byteSize((MemeString_t)_other));
}

MEME_EXTERN_C MEME_API int
MEME_STDCALL MemeBufferViewUnsafeStack_assignByOther(
	mmbufstk_t* _self,
	size_t _object_size,
	const mmbufstk_t* _other
)
{
	mmsstk_t* s = (mmsstk_t*)_self;
	
	assert(_self != NULL  && MemeStringViewUnsafeStack_assignByOther);
	assert(_other != NULL && MemeStringViewUnsafeStack_assignByOther);

	if (MEGO_SYMBOL__UNLIKELY(MemeStringImpl_checkDeclaredObjSize(_object_size)))
		return (MGEC__INVAL);

	if (MEGO_SYMBOL__UNLIKELY(MemeStringImpl_checkObjFootprint((mmstr_cptr_t)_other)))
		return (MGEC__OPNOTSUPP);

	if (MMSTR__GET_IMPLTYPE((mmstr_cptr_t)_other) == MemeString_ImplType_view)
	{
		int result = MemeStringStack_unInit(s, sizeof(MemeStringStack_t));
		if (result)
			return result;
		memcpy(_self, _other, MEME_STRING__OBJECT_SIZE);
		return 0;
	}
	else if (MemeString_isSharedStorageTypes((MemeString_t)_other) == 1)
	{
		return MemeStringStack_assign(s, _object_size, (MemeString_t)_other);
	}
	else {
		int result = MemeStringStack_unInit(s, sizeof(MemeStringStack_t));
		if (result)
			return result;
		return MemeStringViewUnsafeStack_init(
			s, _object_size,
			MemeStringImpl_byteData((MemeString_t)_other),
			MemeStringImpl_byteSize((MemeString_t)_other));
	}
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeBufferViewUnsafeStack_assignByString(
	mmbufstk_t* _self, size_t _object_size, const mmsstk_t* _other)
{
    return MemeBufferViewUnsafeStack_assignByOther(_self, _object_size, (mmbufstk_t*)_other);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeBufferViewUnsafeStack_assignByVariableBuffer(
	mmbufstk_t* _self, size_t _object_size, const mmvbstk_t* _other)
{
	mmsstk_t* s = (mmsstk_t*)_self;

    assert(_self != NULL  && MemeStringViewUnsafeStack_assignByOther);
    assert(_other != NULL && MemeStringViewUnsafeStack_assignByOther);

    if (MEGO_SYMBOL__UNLIKELY(MemeStringImpl_checkDeclaredObjSize(_object_size)))
        return (MGEC__INVAL);

    if (MEGO_SYMBOL__UNLIKELY(MemeStringImpl_checkObjFootprint((mmstr_cptr_t)_other)))
        return (MGEC__OPNOTSUPP);

    int result = MemeStringStack_unInit(s, sizeof(MemeStringStack_t));
    if (result)
        return result;
    return MemeStringViewUnsafeStack_init(
        s, _object_size,
        MemeStringImpl_byteData((MemeString_t)_other),
        MemeStringImpl_byteSize((MemeString_t)_other));
}
