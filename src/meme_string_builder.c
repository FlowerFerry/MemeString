
#include "meme/string_builder.h"

#include <meme/string.h>
#include <meme/rune.h>
#include <meme/variable_buffer.h>
#include <meme/impl/variable_buffer.h>
#include "meme/impl/string.h"
#include <meme/impl/string_builder.h>
#include <meme/impl/string_memory.h>

#include <mego/err/ec.h>

#include <assert.h>
#include <string.h>
#include <errno.h>

int MemeStringBuilderPart_init(mmsbldr_part_t* _part)
{
    int result = 0;
    result = mmstrstk_init_v0(&(_part->str), MMSTR__OBJ_SIZE);
    return result;
}

int
MemeStringBuilderPart_initByOther(mmsbldr_part_t* _part, const mmsbldr_part_t* _other)
{
    int result = 0;
    result = MemeStringStack_initByOther(&(_part->str), MMSTR__OBJ_SIZE, (mmstr_cptr_t)&(_other->str));
    return result;
}

void MemeStringBuilderPart_unInit(void* _part)
{
    mmsbldr_part_t* part = (mmsbldr_part_t*)_part;
    mmstrstk_uninit_v0(&part->str, MMSTR__OBJ_SIZE);
}

int MemeStringBuilderParts_checkInit(mmsbldr_part_t** _part)
{
    int result = 0;
    if (*_part == NULL) {
        cvector_reserve(*_part, 2);
        cvector_set_elem_destructor(*_part, MemeStringBuilderPart_unInit);
    }
    if (*_part == NULL) {
        result = (MGEC__NOMEM);
    }
    return result;
}

int
MemeStringBuilderFormat_init(mmsbldr_fmt_t** _fmt)
{
    // nothing to do
    return 0;
}

int
MemeStringBuilderFormat_initByOther(mmsbldr_fmt_t** _fmt, const mmsbldr_fmt_t* _other)
{
    mgec_t result = 0;

    if (_other == NULL) {
        *_fmt = NULL;
        return 0;
    }

    *_fmt = (mmsbldr_fmt_t*)mmsmem_malloc(sizeof(mmsbldr_fmt_t));
    if (*_fmt == NULL) {
        return (MGEC__NOMEM);
    }
    
    result = MemeStringStack_initByOther(&((*_fmt)->fmt), MMS__OBJECT_SIZE, (mmstr_cptr_t)&(_other->fmt));
    if (result != 0) {
        mmsmem_free(*_fmt);
        *_fmt = NULL;
    }
    return result;
}

int 
MemeStringBuilderFormat_unInit(mmsbldr_fmt_t** _fmt)
{
    int result = 0;
    
    assert(_fmt != NULL && MemeStringBuilderFormat_unInit);

    if (*_fmt == NULL)
        return 0;

    result = MemeStringStack_unInit(&((*_fmt)->fmt), MMS__OBJECT_SIZE);
    mmsmem_free(*_fmt);
    *_fmt = NULL;
    return result;
}

int
MemeStringBuilder_generateWithParts(mmsbldr_cptr_t _builder, mmstr_ptr_t _out)
{
    size_t totalSize = 0;
    int result = 0;
    mmvbstk_t vb;
    mmvb_t vbp = (mmvb_t)&vb;
    
    for (size_t index = 0; index < cvector_size(_builder->parts_); ++index)
    {
        mms_t sp = (mms_t)&(_builder->parts_[index].str);
        totalSize += MemeStringImpl_byteSize(sp);
    }
    
    totalSize = (totalSize % sizeof(size_t) == 0) ? totalSize : 
        (totalSize + sizeof(size_t) - (totalSize % sizeof(size_t))); 
    
    if (totalSize == 0) {
        return 0;
    }

    MemeVariableBufferStack_init(&vb, sizeof(vb));
    result = (int)MemeVariableBuffer_reserve(vbp, totalSize);
    if (result != 0)
        return result;

    for (size_t index = 0; index < cvector_size(_builder->parts_); ++index)
    {
        mms_t sp = (mms_t) & (_builder->parts_[index].str);
        result = (int)MemeVariableBuffer_appendWithBytes(vbp, MemeStringImpl_byteData(sp), MemeStringImpl_byteSize(sp));
        if (result != 0) {
            MemeVariableBufferStack_unInit(&vb, sizeof(vb));
            return result;
        }
    }
    result = (int)MemeVariableBufferImpl_releaseToStringExact(
        vbp, (MemeStringStack_t*)_out, MMS__OBJECT_SIZE);
    if (result) {
        MemeVariableBufferStack_unInit(&vb, sizeof(vb));
    }
    return result;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilderStack_init(MemeStringBuilderStack_t* _builder, size_t _builder_size)
{
    mgec_t result = 0;

    mmsbldr_t builder = (mmsbldr_t)_builder;

    assert(_builder != NULL && MemeStringBuilderStack_init);

    memset(builder, 0 , _builder_size);
    builder->reg_size_ = (mmbyte_t)(_builder_size / sizeof(mmint_t));

    result = MemeStringBuilderFormat_init(&(builder->fmt_));
    if (result != 0)
        return result;
    result = MemeStringBuilderParts_checkInit(&builder->parts_);
    if (result != 0)
    {
        MemeStringBuilderFormat_unInit(&(builder->fmt_));
    }
    return result;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilderStack_initByOther(
    mmsbldrstk_t* _builder, size_t _builder_size, mmsbldr_const_t _other)
{
    int result = 0;
    mmsbldr_t builder = (mmsbldr_t)_builder;

    assert(_builder != NULL && MemeStringBuilderStack_initByOther);
    assert(_other != NULL && MemeStringBuilderStack_initByOther);
    
    result = MemeStringBuilderStack_init(_builder, _builder_size);
    if (result != 0)
        return result;
    
    builder->reg_size_ = (mmbyte_t)(_builder_size / sizeof(mmint_t));
    builder->flag_ = _other->flag_;

    //if (_other->out_) {
    //    result = MemeString_create(&builder->out_);
    //    if (result != 0)
    //        return result;
    //    result = MemeStringStack_assign(
    //        (mmsstk_t*)builder->out_, MMS__OBJECT_SIZE, _other->out_);
    //    if (result != 0)
    //        return result;
    //}

    if (_other->fmt_) {
        result = MemeStringBuilderFormat_initByOther(&(builder->fmt_), _other->fmt_);
        if (result != 0)
            return result;
    }

    for (size_t index = 0; index < cvector_size(_other->parts_); ++index)
    {
        mmsbldr_part_t part;
        result = MemeStringBuilderPart_initByOther(&part, &(_other->parts_[index]));
        if (result != 0)
            return result;
        
        cvector_push_back(builder->parts_, part);
    }

    return result;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilderStack_unInit(MemeStringBuilderStack_t* _builder, size_t _builder_size)
{
    mmsbldr_t builder = (mmsbldr_t)_builder;
    int result = 0;

    assert(_builder != NULL && MemeStringBuilderStack_unInit);

    //if (builder->out_ != NULL) {
    //    MemeStringBuilder_generate(builder, builder->out_);
    //    MemeString_destroy(&builder->out_);
    //}
    
    if (builder->parts_ != NULL) {
        cvector_free(builder->parts_);
        builder->parts_ = NULL;
    }
    
    MemeStringBuilderFormat_unInit(&(builder->fmt_));
    return result;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilderStack_assignByOther(
    mmsbldrstk_t* _builder, size_t _builder_size, mmsbldr_const_t _other)
{
    int result = 0;

    assert(_builder != NULL && MemeStringBuilderStack_assignByOther);
    assert(_other != NULL && MemeStringBuilderStack_assignByOther);

    result = MemeStringBuilderStack_unInit(_builder, _builder_size);
    if (result != 0)
        return result;
    result = MemeStringBuilderStack_initByOther(_builder, _builder_size, _other);
    return result;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeStringBuilderStack_swap(
	MemeStringBuilderStack_t* _editor, MemeStringBuilderStack_t* _other, size_t _editor_size)
{
	assert(_editor	&& MemeStringBuilderStack_swap);
	assert(_other	&& MemeStringBuilderStack_swap);

	MemeStringBuilderStack_t temp;
	memcpy(&temp, _editor,  MMSBLDR__OBJ_SIZE);
	memcpy(_editor, _other, MMSBLDR__OBJ_SIZE);
	memcpy(_other, &temp,   MMSBLDR__OBJ_SIZE);
	return 0;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeStringBuilderStack_regSize(const mmsbldrstk_t* _obj)
{
    assert(_obj && "MemeStringBuilderStack_regSize");
    return ((mmsbldr_cptr_t)_obj)->reg_size_;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeStringBuilderStack_objSize(const mmsbldrstk_t* _obj)
{
    assert(_obj && "MemeStringBuilderStack_objSize");
    return ((mmsbldr_cptr_t)_obj)->reg_size_ * sizeof(mmint_t);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilder_generate(mmsbldr_const_t _builder, mms_t _out)
{
    MemeStringStack_reset((MemeStringStack_t*)_out, MMS__OBJECT_SIZE);
    if (_builder->fmt_ == NULL) {
        return MemeStringBuilder_generateWithParts(_builder, _out);
    }
    else {
        // Format-based generation is not yet implemented.
        return MGEC__NOSYS;
    }
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilder_appendArgWithString(mmsbldr_t _builder, mms_const_t _arg)
{
    int result = 0;
    mmsbldr_part_t part;
    result = MemeStringBuilderPart_init(&part);
    if (result != 0)
        return result;
    result = MemeStringStack_assign(&part.str, MMS__OBJECT_SIZE, _arg);
    if (result != 0) {
        MemeStringBuilderPart_unInit(&part);
        return result;
    }
    cvector_push_back(_builder->parts_, part);
    return result;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilder_appendArgByOther(mmsbldr_ptr_t _builder, mmsbldr_cptr_t _other)
{
    mgec_t result = 0;
    mmstrstk_t str;
    mmstrstk_init_v0(&str, MMSTR__OBJ_SIZE);
    result = MemeStringBuilder_generate(_other, (mmstr_ptr_t)&str);
    if (result) {
        mmstrstk_uninit_v0(&str, MMSTR__OBJ_SIZE);
        return result;
    }
    
    result = MemeStringBuilder_appendArgWithString(_builder, (mmstr_cptr_t)&str);
    mmstrstk_uninit_v0(&str, MMSTR__OBJ_SIZE);
    return result;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilder_prependArgWithString(mmsbldr_t _builder, mms_const_t _arg)
{
    int result = 0;
    mmsbldr_part_t part;
    result = MemeStringBuilderPart_init(&part);
    if (result != 0)
        return result;
    result = MemeStringStack_assign(&part.str, MMS__OBJECT_SIZE, _arg);
    if (result != 0) {
        MemeStringBuilderPart_unInit(&part);
        return result;
    }
    cvector_insert(_builder->parts_, 0, part);
    return result;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilderStack_release(
    mmsbldrstk_t* _builder, size_t _builder_size,
    mmstrstk_t* _out, size_t _object_size)
{
    int result = 0;

    assert(_builder != NULL && MemeStringBuilderStack_release);
    assert(_out != NULL && MemeStringBuilderStack_release);

    /*
     * When _object_size == 0 the caller did not know the stack size;
     * auto-detect it by reading the built-in size field.  When the
     * caller passes a non-zero _object_size it already knows the
     * correct value so we trust it — no override needed.
     */
    if (_object_size == 0) {
		_object_size = MemeStringImpl_objByteSize((mmstr_cptr_t)_out);
        mmstrstk_uninit_v0(_out, 0);
	}

    result = MemeStringBuilder_generate(
        (mmsbldr_cptr_t)_builder, (mmstr_ptr_t)_out);
    if (result != 0)
        return result;

    MemeStringBuilderStack_unInit(_builder, _builder_size);
    return MemeStringBuilderStack_init(_builder, _builder_size);
}

MEME_EXTERN_C MEME_API mmint_t MEME_STDCALL MemeStringBuilder_size(mmsbldr_cptr_t _builder)
{
    assert(_builder != NULL && MemeStringBuilder_size); 
    size_t count = 0;
    for (size_t index = 0, partCount = cvector_size(_builder->parts_); index < partCount; ++index)
    {
        count += MemeStringImpl_byteSize((mmstr_cptr_t)&(_builder->parts_[index].str));
    }
    return count;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeStringBuilder_isEmpty(mmsbldr_cptr_t _builder)
{
    assert(_builder != NULL && MemeStringBuilder_isEmpty);
    for (size_t index = 0, partCount = cvector_size(_builder->parts_); index < partCount; ++index)
    {
        if (!MemeString_isEmpty((mmstr_cptr_t)&(_builder->parts_[index].str)))
            return 1;
    }
    return 0;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeStringBuilder_clear(mmsbldr_ptr_t _builder)
{
    assert(_builder != NULL && MemeStringBuilder_clear);
    
    mgec_t result = MemeStringBuilderStack_unInit((mmsbldrstk_t*)_builder, MMSBLDR__OBJ_SIZE);
    if (result)
        return result;
    return MemeStringBuilderStack_init((mmsbldrstk_t*)_builder, MMSBLDR__OBJ_SIZE);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilder_appendArgByByte(mmsbldr_ptr_t _builder, mmbyte_t _byte)
{
    int result = 0;
    mmsbldr_part_t part;
    result = MemeStringBuilderPart_init(&part);
    if (result != 0)
        return result;
    result = MemeStringStack_initByU8bytes(&part.str, MMSTR__OBJ_SIZE, &_byte, 1);
    if (result != 0) {
        MemeStringBuilderPart_unInit(&part);
        return result;
    }
    cvector_push_back(_builder->parts_, part);
    return result;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilder_appendArgByRune(mmsbldr_ptr_t _builder, const mmrune_t* _rune)
{
    int result = 0;
    mmsbldr_part_t part;
    mmint_t rune_size;

    assert(_builder != NULL && "MemeStringBuilder_appendArgByRune");
    assert(_rune != NULL && "MemeStringBuilder_appendArgByRune");

    rune_size = MemeRune_size(_rune);
    if (rune_size == 0)
        return 0;

    result = MemeStringBuilderPart_init(&part);
    if (result != 0)
        return result;
    result = MemeStringStack_initByU8bytes(&part.str, MMSTR__OBJ_SIZE, MemeRune_data(_rune), rune_size);
    if (result != 0) {
        MemeStringBuilderPart_unInit(&part);
        return result;
    }
    cvector_push_back(_builder->parts_, part);
    return result;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilder_isEqualWithString(
    mmsbldr_cptr_t _builder, mmstr_cptr_t _rhs, int* _result)
{
    assert(_builder != NULL && "MemeStringBuilder_isEqualWithString");
    assert(_rhs != NULL && "MemeStringBuilder_isEqualWithString");
    assert(_result != NULL && "MemeStringBuilder_isEqualWithString");

    *_result = 0;

    mmint_t builder_size = MemeStringBuilder_size(_builder);
    mmint_t rhs_size = MemeStringImpl_byteSize(_rhs);
    if (builder_size != rhs_size)
        return 0;

    if (builder_size == 0) {
        *_result = 1;
        return 0;
    }

    const mmbyte_t* rhs_data = MemeStringImpl_byteData(_rhs);
    mmint_t offset = 0;
    for (size_t i = 0, cnt = cvector_size(_builder->parts_); i < cnt; ++i)
    {
        mmint_t psz = MemeStringImpl_byteSize((mmstr_cptr_t)&_builder->parts_[i].str);
        if (psz == 0)
            continue;
        const mmbyte_t* pdata = MemeStringImpl_byteData((mmstr_cptr_t)&_builder->parts_[i].str);
        if (memcmp(pdata, rhs_data + offset, psz) != 0)
            return 0;
        offset += psz;
    }

    *_result = 1;
    return 0;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilder_isEqualWithBytes(
    mmsbldr_cptr_t _builder, const mmbyte_t* _bytes, mmint_t _len, int* _result)
{
    assert(_builder != NULL && "MemeStringBuilder_isEqualWithBytes");
    assert(_bytes != NULL && "MemeStringBuilder_isEqualWithBytes");
    assert(_result != NULL && "MemeStringBuilder_isEqualWithBytes");

    *_result = 0;

    mmint_t builder_size = MemeStringBuilder_size(_builder);
    if (builder_size != _len)
        return 0;

    if (builder_size == 0) {
        *_result = 1;
        return 0;
    }

    mmint_t offset = 0;
    for (size_t i = 0, cnt = cvector_size(_builder->parts_); i < cnt; ++i)
    {
        mmint_t psz = MemeStringImpl_byteSize((mmstr_cptr_t)&_builder->parts_[i].str);
        if (psz == 0)
            continue;
        const mmbyte_t* pdata = MemeStringImpl_byteData((mmstr_cptr_t)&_builder->parts_[i].str);
        if (memcmp(pdata, _bytes + offset, psz) != 0)
            return 0;
        offset += psz;
    }

    *_result = 1;
    return 0;
}

MEME_EXTERN_C MEME_API mmint_t MEME_STDCALL
MemeStringBuilder_partCapacity(mmsbldr_cptr_t _builder)
{
    assert(_builder != NULL && MemeStringBuilder_partCapacity);
    return (mmint_t)cvector_capacity(_builder->parts_);
}

MEME_EXTERN_C MEME_API mmint_t MEME_STDCALL
MemeStringBuilder_partCount(mmsbldr_cptr_t _builder)
{
    assert(_builder != NULL && MemeStringBuilder_partCount);
    return (mmint_t)cvector_size(_builder->parts_);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilder_reserveParts(mmsbldr_ptr_t _builder, mmint_t _count)
{
    assert(_builder != NULL && MemeStringBuilder_reserveParts);
    if (_count < 0)
        return MGEC__INVAL;
    cvector_reserve(_builder->parts_, (size_t)_count);
    return 0;
}
