
#ifndef MEME_IMPL_VARIABLE_BUFFER_H_INCLUDED
#define MEME_IMPL_VARIABLE_BUFFER_H_INCLUDED

#include <meme/variable_buffer_fwd.h>
#include <meme/string_fwd.h>
#include <mego/err/ec.h>

//! The _lhs and _rhs parameters can be passed not only from the user side but also internally.
//! The value of @c _lhs_size may differ from @c _rhs_size. At this stage, the structure size is fixed, so this is not considered for now.
mgec_t
MemeVariableBufferStackImpl_swap(mmvbstk_t* _lhs, size_t _lhs_size, mmvbstk_t* _rhs, size_t _rhs_size);

/* Exact-length counterpart of MemeVariableBuffer_releaseToString(): performs
 * the same ownership transfer (small memcpy / medium->large takeover) but
 * does not call shrinkTailZero, so trailing 0x00 data bytes inside the
 * logical length stay part of the result.  _s is left empty on success and
 * unchanged on failure; error codes match MemeVariableBuffer_releaseToString. */
MemeInteger_t
MemeVariableBufferImpl_releaseToStringExact(
    MemeVariableBuffer_t _s, MemeStringStack_t* _out, MemeInteger_t _objectSize);

#endif // !MEME_IMPL_VARIABLE_BUFFER_H_INCLUDED
