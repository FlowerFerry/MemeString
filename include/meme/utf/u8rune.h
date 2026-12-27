
#ifndef MEGO_UTF_U8RUNE_H_INCLUDED
#define MEGO_UTF_U8RUNE_H_INCLUDED

#include <meme/string_fwd.h>
#include <meme/utf/u8rune_fwd.h>
#include <mego/predef/symbol/inline.h>

MEME_EXTERN_C_SCOPE_START

MEME_API int MEME_STDCALL
mmutf_u8rune_char_size(uint8_t _ch);
MEME_API int MEME_STDCALL
mmutf_u8rune_valid(const MemeByte_t* _buf, MemeInteger_t _len);
MEME_API int MEME_STDCALL
mmutf_u8char_size_from16(const uint16_t* _ch, MemeInteger_t _len, int* _ch_size);
MEME_API int MEME_STDCALL
mmutf_u8char_size_from32(const uint32_t* _ch, MemeInteger_t _len, int* _ch_size);
MEME_API int MEME_STDCALL
mmutf_u8rune_get_u32(
    const MemeByte_t* _buf, MemeInteger_t _len, uint32_t* _value);
MEME_API int MEME_STDCALL
mmutf_u8rune_set_u32(
    MemeByte_t* _buf, MemeInteger_t _len, uint32_t _value);

MEME_API int MEME_STDCALL
mmutf_u8rune_prev_char_size(const mmbyte_t* _first, const mmbyte_t* _last);

/* Called with at least one byte available at a non-ASCII character boundary.
 * This library validates the byte structure, including overlong forms,
 * surrogate values and the extended five- and six-byte encodings. */
MG_CAPI_INLINE int mmutf_impl_multibyte_width(const MemeByte_t* _buf, MemeInteger_t _len)
{
    uint8_t lead = _buf[0];
    if (lead < 0xC0 || lead >= 0xFE)
        return -1;
    if (_len < 2 || (_buf[1] >> 6) != 2)
        return -1;

    if (lead < 0xE0)
        return 2;
    if (_len < 3 || (_buf[2] >> 6) != 2)
        return -1;

    /* The first three leading ones are accounted for. Each additional one
     * requires one more continuation. The longest allowed lead is 0xFD. */
    mmint_t width = 3;
    while (lead & 0x10) {
        if (width >= _len || (_buf[width] >> 6) != 2)
            return -1;
        ++width;
        lead = (uint8_t)(lead << 1);
    }
    return (int)width;
}

MEME_EXTERN_C_SCOPE_ENDED

#endif // !MEGO_UTF_U8RUNE_H_INCLUDED
