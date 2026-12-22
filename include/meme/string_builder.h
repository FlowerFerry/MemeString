
#ifndef MEME_STRING_BUILDER_H_INCLUDED
#define MEME_STRING_BUILDER_H_INCLUDED

#include "string_builder_fwd.h"

MEME_EXTERN_C_SCOPE_START

MEME_API int
	MEME_STDCALL MemeStringBuilderStack_init(
		MemeStringBuilderStack_t* _builder, size_t _builder_size);

MEME_API int
	MEME_STDCALL MemeStringBuilderStack_initAssociated(
		MemeStringBuilderStack_t* _builder, size_t _builder_size, 
		MemeString_Const_t _in, MemeStringStack_t* _out, size_t _object_size);

MEME_API int
	MEME_STDCALL MemeStringBuilderStack_initWithString(
		MemeStringBuilderStack_t* _builder, size_t _builder_size,
		MemeString_Const_t _in, size_t _object_size);

MEME_API int
	MEME_STDCALL MemeStringBuilderStack_initByOther(
		mmsbldrstk_t* _builder, size_t _builder_size, mmsbldr_const_t _other);

//! @param _builder must be initialized
MEME_API int
	MEME_STDCALL MemeStringBuilderStack_unInit(
		MemeStringBuilderStack_t* _builder, size_t _builder_size);

//! @param _builder must be initialized
MEME_API int
	MEME_STDCALL MemeStringBuilderStack_assignByOther(
		mmsbldrstk_t* _builder, size_t _builder_size, mmsbldr_const_t _other);

//! @param _builder must be initialized
//! @param _other   must be initialized
MEME_API int
	MEME_STDCALL MemeStringBuilderStack_swap(
		MemeStringBuilderStack_t* _builder, 
		MemeStringBuilderStack_t* _other, size_t _builder_size);

MEME_API int
MEME_STDCALL MemeStringBuilderStack_regSize(const mmsbldrstk_t* _obj);

MEME_API int
MEME_STDCALL MemeStringBuilderStack_objSize(const mmsbldrstk_t* _obj);

MEME_API int
	MEME_STDCALL MemeStringBuilderStack_release(
		mmsbldrstk_t* _builder, size_t _builder_size, 
		mmstrstk_t* _out, size_t _object_size);

MEME_API int
	MEME_STDCALL MemeStringBuilderStack_isEqual(
		const MemeStringBuilderStack_t* _builder, size_t _builder_size, 
		const char* _str, MemeInteger_t _len, int* _result);

MEME_API int
	MEME_STDCALL MemeStringBuilderStack_isEqualWithString(
		const MemeStringBuilderStack_t* _builder, size_t _builder_size, 
		MemeString_Const_t _rhs, int* _result);

//! @param _builder must be initialized
//! @param _out     must be initialized
MEME_API int
MEME_STDCALL MemeStringBuilder_generate(mmsbldr_const_t _builder, mms_t _out);

//! @param _builder must be initialized
//! @param _arg     must be initialized
MEME_API int
MEME_STDCALL MemeStringBuilder_appendArgWithString(mmsbldr_t _builder, mms_const_t _arg);

//! @param _builder must be initialized
//! @param _other   must be initialized
MEME_API int
MEME_STDCALL MemeStringBuilder_appendArgByOther(mmsbldr_ptr_t _builder, mmsbldr_cptr_t _other);

//! @param _builder must be initialized
//! @param _arg     must be initialized
MEME_API int
MEME_STDCALL MemeStringBuilder_prependArgWithString(mmsbldr_t _builder, mms_const_t _arg);

MEME_API mmint_t
MEME_STDCALL MemeStringBuilder_partCapacity(mmsbldr_cptr_t _builder);

MEME_API mmint_t
MEME_STDCALL MemeStringBuilder_partCount(mmsbldr_cptr_t _builder);

MEME_API int
MEME_STDCALL MemeStringBuilder_reserveParts(mmsbldr_ptr_t _builder, mmint_t _count);

MEME_API mmint_t
MEME_STDCALL MemeStringBuilder_size(mmsbldr_cptr_t _builder);

//! @return 1 if the builder has no content, 0 otherwise.
MEME_API int
MEME_STDCALL MemeStringBuilder_isEmpty(mmsbldr_cptr_t _builder);

MEME_API int
MEME_STDCALL MemeStringBuilder_clear(mmsbldr_ptr_t _builder);

//! @brief Append a single byte to the builder as a new part.
MEME_API int
MEME_STDCALL MemeStringBuilder_appendArgByByte(mmsbldr_ptr_t _builder, mmbyte_t _byte);

//! @brief Append a single UTF-8 rune to the builder as a new part.
MEME_API int
MEME_STDCALL MemeStringBuilder_appendArgByRune(mmsbldr_ptr_t _builder, const mmrune_t* _rune);

//! @brief Compare builder content with a string for equality (no temporary generation).
MEME_API int
MEME_STDCALL MemeStringBuilder_isEqualWithString(
	mmsbldr_cptr_t _builder, mmstr_cptr_t _rhs, int* _result);

//! @brief Compare builder content with raw bytes for equality (no temporary generation).
MEME_API int
MEME_STDCALL MemeStringBuilder_isEqualWithBytes(
	mmsbldr_cptr_t _builder, const mmbyte_t* _bytes, mmint_t _len, int* _result);

MEME_EXTERN_C_SCOPE_ENDED
#endif // !MEME_STRING_BUILDER_H_INCLUDED
