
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

/* cvector_grow assumes successful allocation. Keep its layout and growth
 * policy, but commit a new pointer only after the allocation succeeds. */
static int MemeStringBuilderParts_reserve(mmsbldr_part_t** _parts, size_t capacity)
{
    const size_t header = sizeof(cvector_elem_destructor_t) + 2 * sizeof(size_t);
    const int init = *_parts == NULL;
    if (capacity <= cvector_capacity(*_parts))
        return 0;
    if (capacity > (SIZE_MAX - header) / sizeof(**_parts))
        return MGEC__2BIG;

    const size_t bytes = header + capacity * sizeof(**_parts);
    unsigned char* mem = init ? mmsmem_malloc(bytes)
        : mmsmem_realloc((unsigned char*)*_parts - header, bytes);
    if (!mem)
        return MGEC__NOMEM;

    *_parts = (mmsbldr_part_t*)(mem + header);
    cvector_set_capacity(*_parts, capacity);
    if (init) {
        cvector_set_size(*_parts, 0);
        cvector_set_elem_destructor(*_parts, MemeStringBuilderPart_unInit);
    }
    return 0;
}

static int MemeStringBuilder_hasByteSize(mmsbldr_cptr_t builder, size_t count)
{
    /* Old initializers zeroed out_, and an old DLL can add parts without
     * updating the stored size. Never repair metadata from a const query. */
    return builder->reg_size_ == MMSBLDR__OBJ_REG_SIZE &&
        builder->byte_size_plus_one_ && builder->sized_parts_ == count && !builder->fmt_;
}

/* Takes ownership of part even on failure. All storage tiers, including
 * user and view, hold a byte length snapshot in the stored string handle. */
static int MemeStringBuilder_addPart(mmsbldr_t builder, mmsbldr_part_t* part, int prepend)
{
    const size_t count = cvector_size(builder->parts_);
    const size_t capacity = cvector_capacity(builder->parts_);
    if (capacity <= count + prepend) {
        int result = MemeStringBuilderParts_reserve(&builder->parts_, cvector_compute_next_grow(capacity));
        if (result) {
            MemeStringBuilderPart_unInit(part);
            return result;
        }
    }
    /* cvector_insert also moves an unused slot, which may be out of bounds. */
    if (prepend && count)
        memmove(builder->parts_ + 1, builder->parts_, count * sizeof(*part));
    builder->parts_[prepend ? 0 : count] = *part;
    cvector_set_size(builder->parts_, count + 1);

    if (MemeStringBuilder_hasByteSize(builder, count)) {
        const size_t bytes = (size_t)MemeStringImpl_byteSize((mmstr_cptr_t)&part->str);
        builder->byte_size_plus_one_ = bytes > SIZE_MAX - builder->byte_size_plus_one_
            ? 0 : builder->byte_size_plus_one_ + bytes;
        ++builder->sized_parts_;
    }
    return 0;
}

static size_t MemeStringBuilder_byteSize(mmsbldr_cptr_t builder)
{
    const size_t count = cvector_size(builder->parts_);
    if (MemeStringBuilder_hasByteSize(builder, count))
        return builder->byte_size_plus_one_ - 1;
    size_t bytes = 0;
    for (size_t i = 0; i < count; ++i)
        bytes += MemeStringImpl_byteSize((mmstr_cptr_t)&builder->parts_[i].str);
    return bytes;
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
    size_t totalSize = MemeStringBuilder_byteSize(_builder);
    int result = 0;
    mmvbstk_t vb;
    mmvb_t vbp = (mmvb_t)&vb;
    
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

static int MemeStringBuilder_initParts(mmsbldr_ptr_t builder, size_t size, size_t count)
{
    if (size < MMSBLDR__OBJ_SIZE)
        return MGEC__INVAL;
    memset(builder, 0, size);
    builder->reg_size_ = (mmbyte_t)(size / sizeof(mmint_t));
    builder->byte_size_plus_one_ = 1;
    return MemeStringBuilderParts_reserve(&builder->parts_, count < 2 ? 2 : count);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilderStack_init(MemeStringBuilderStack_t* _builder, size_t _builder_size)
{
    assert(_builder != NULL && MemeStringBuilderStack_init);
    return MemeStringBuilder_initParts((mmsbldr_ptr_t)_builder, _builder_size, 0);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilderStack_initByOther(
    mmsbldrstk_t* _builder, size_t _builder_size, mmsbldr_const_t _other)
{
    int result = 0;
    mmsbldr_t builder = (mmsbldr_t)_builder;

    assert(_builder != NULL && MemeStringBuilderStack_initByOther);
    assert(_other != NULL && MemeStringBuilderStack_initByOther);

    if (builder == _other)
        return MGEC__CANCELED;
    const size_t count = cvector_size(_other->parts_);
    result = MemeStringBuilder_initParts(builder, _builder_size, count);
    if (result != 0)
        return result;
    
    if (_other->fmt_) {
        result = MemeStringBuilderFormat_initByOther(&(builder->fmt_), _other->fmt_);
        if (result != 0)
            goto fail;
    }

    /* Copy directly into the final slots. Only constructed parts need cleanup. */
    for (size_t index = 0; index < count; ++index) {
        result = MemeStringBuilderPart_initByOther(&builder->parts_[index], &_other->parts_[index]);
        if (result != 0)
            goto fail;
        cvector_set_size(builder->parts_, index + 1);
    }
    if (MemeStringBuilder_hasByteSize(_other, count)) {
        builder->sized_parts_ = _other->sized_parts_;
        builder->byte_size_plus_one_ = _other->byte_size_plus_one_;
    }
    return 0;

fail:
    MemeStringBuilderStack_unInit(_builder, _builder_size);
    return result;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilderStack_unInit(MemeStringBuilderStack_t* _builder, size_t _builder_size)
{
    mmsbldr_t builder = (mmsbldr_t)_builder;
    int result = 0;

    assert(_builder != NULL && MemeStringBuilderStack_unInit);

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

    if (_builder_size < MMSBLDR__OBJ_SIZE)
        return MGEC__INVAL;
    if ((mmsbldr_cptr_t)_builder == _other)
        return 0;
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

static int MemeStringBuilder_addString(mmsbldr_t builder, mms_const_t arg, int prepend)
{
    mmsbldr_part_t part;
    /* These two assign paths copy the handle as-is. In particular a view
     * stays borrowed, whereas initByOther would materialize its bytes. */
    if (arg && !MemeStringImpl_checkObjFootprint(arg) &&
        (MMSTR__GET_IMPLTYPE(arg) == MemeString_ImplType_small ||
         MMSTR__GET_IMPLTYPE(arg) == MemeString_ImplType_view)) {
        memcpy(&part.str, arg, sizeof(part.str));
    } else {
        int result = MemeStringBuilderPart_init(&part);
        if (result != 0)
            return result;
        result = MemeStringStack_assign(&part.str, MMS__OBJECT_SIZE, arg);
        if (result != 0) {
            MemeStringBuilderPart_unInit(&part);
            return result;
        }
    }
    return MemeStringBuilder_addPart(builder, &part, prepend);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilder_appendArgWithString(mmsbldr_t _builder, mms_const_t _arg)
{
    return MemeStringBuilder_addString(_builder, _arg, 0);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilder_appendArgByOther(mmsbldr_ptr_t _builder, mmsbldr_cptr_t _other)
{
    mmsbldr_part_t part;
    int result = MemeStringBuilderPart_init(&part);
    if (result)
        return result;
    result = MemeStringBuilder_generate(_other, (mmstr_ptr_t)&part.str);
    if (result) {
        MemeStringBuilderPart_unInit(&part);
        return result;
    }
    /* The generated result already owns its storage. */
    return MemeStringBuilder_addPart(_builder, &part, 0);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilder_prependArgWithString(mmsbldr_t _builder, mms_const_t _arg)
{
    return MemeStringBuilder_addString(_builder, _arg, 1);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilderStack_release(
    mmsbldrstk_t* _builder, size_t _builder_size,
    mmstrstk_t* _out, size_t _object_size)
{
    int result = 0;

    assert(_builder != NULL && MemeStringBuilderStack_release);
    assert(_out != NULL && MemeStringBuilderStack_release);

    if (_builder_size < MMSBLDR__OBJ_SIZE)
        return MGEC__INVAL;
    /* generate resets the initialized destination, including when its
     * declared size is zero. Uninitializing it here would release it twice. */
    (void)_object_size;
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
    return (mmint_t)MemeStringBuilder_byteSize(_builder);
}

MEME_EXTERN_C MEME_API int MEME_STDCALL MemeStringBuilder_isEmpty(mmsbldr_cptr_t _builder)
{
    assert(_builder != NULL && MemeStringBuilder_isEmpty);
    for (size_t index = 0, partCount = cvector_size(_builder->parts_); index < partCount; ++index)
    {
        if (!MemeString_isEmpty((mmstr_cptr_t)&(_builder->parts_[index].str)))
            return 0;
    }
    return 1;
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
    mmsbldr_part_t part;
    int result = MemeStringStack_initByU8bytes(&part.str, MMSTR__OBJ_SIZE, &_byte, 1);
    if (result != 0)
        return result;
    return MemeStringBuilder_addPart(_builder, &part, 0);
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

    result = MemeStringStack_initByU8bytes(&part.str, MMSTR__OBJ_SIZE, MemeRune_data(_rune), rune_size);
    if (result != 0)
        return result;
    return MemeStringBuilder_addPart(_builder, &part, 0);
}

/* Both comparison entry points check the total length before reading data. */
static int MemeStringBuilder_partsEqual(mmsbldr_cptr_t builder, const mmbyte_t* bytes)
{
    for (size_t i = 0, cnt = cvector_size(builder->parts_); i < cnt; ++i) {
        mmstr_cptr_t part = (mmstr_cptr_t)&builder->parts_[i].str;
        const mmint_t len = MemeStringImpl_byteSize(part);
        if (!len)
            continue;
        if (memcmp(MemeStringImpl_byteData(part), bytes, len) != 0)
            return 0;
        bytes += len;
    }
    return 1;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilder_isEqualWithString(
    mmsbldr_cptr_t _builder, mmstr_cptr_t _rhs, int* _result)
{
    assert(_builder != NULL && "MemeStringBuilder_isEqualWithString");
    assert(_rhs != NULL && "MemeStringBuilder_isEqualWithString");
    assert(_result != NULL && "MemeStringBuilder_isEqualWithString");

    const mmint_t len = MemeStringImpl_byteSize(_rhs);
    *_result = MemeStringBuilder_size(_builder) == len &&
        (!len || MemeStringBuilder_partsEqual(_builder, MemeStringImpl_byteData(_rhs)));
    return 0;
}

MEME_EXTERN_C MEME_API int MEME_STDCALL
MemeStringBuilder_isEqualWithBytes(
    mmsbldr_cptr_t _builder, const mmbyte_t* _bytes, mmint_t _len, int* _result)
{
    assert(_builder != NULL && "MemeStringBuilder_isEqualWithBytes");
    assert(_bytes != NULL && "MemeStringBuilder_isEqualWithBytes");
    assert(_result != NULL && "MemeStringBuilder_isEqualWithBytes");

    *_result = MemeStringBuilder_size(_builder) == _len &&
        (!_len || MemeStringBuilder_partsEqual(_builder, _bytes));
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
    return MemeStringBuilderParts_reserve(&_builder->parts_, (size_t)_count);
}
