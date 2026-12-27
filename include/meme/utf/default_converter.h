
#ifndef MEME_UTF_DEFAULT_CONVERT_H_INCLUDED
#define MEME_UTF_DEFAULT_CONVERT_H_INCLUDED

#include <meme/string_fwd.h>
#include <mego/hardware/cpu/instruction.h>
#include <meme/utf/u8rune.h>
#include <meme/utf/u16rune.h>
#include <meme/utf/u32rune.h>

#include <assert.h>
#include <string.h>

MEME_EXTERN_C_SCOPE_START

mghw_simd_instruction_t
mmutf_default_required_simd_instruction_sets(void*);

MemeInteger_t
mmutf_default_u8valid(
    const MemeByte_t* _buf, MemeInteger_t _len, void*);
MemeInteger_t
mmutf_default_u16valid(
    const uint16_t* _buf, MemeInteger_t _len, void*);

MemeInteger_t 
mmutf_default_u8rune_size(
    const MemeByte_t* _buf, MemeInteger_t _len, void*);

MemeInteger_t 
mmutf_default_u16rune_size(
    const uint16_t* _buf, MemeInteger_t _len, void*);

MemeInteger_t 
mmutf_default_char_size_u8from16(
    const uint16_t* _buf, MemeInteger_t _len, void*);

MemeInteger_t 
mmutf_default_char_size_u16from8(
    const MemeByte_t* _buf, MemeInteger_t _len, void*);

MemeInteger_t 
mmutf_default_char_size_u8from32(
    const uint32_t* _buf, MemeInteger_t _len, void*);

MemeInteger_t 
mmutf_default_char_size_u16from32(
    const uint32_t* _buf, MemeInteger_t _len, void*);

MemeInteger_t
mmutf_default_char_size_u32from16(
    const uint16_t* _buf, MemeInteger_t _len, void*);

MemeInteger_t
mmutf_default_char_size_u32from8(
    const MemeByte_t* _buf, MemeInteger_t _len, void*);

MemeInteger_t
mmutf_default_convert_u8to16(
    const MemeByte_t* _buf, MemeInteger_t _len, uint16_t* _out, void*);

MemeInteger_t
mmutf_default_convert_u8to32(
    const MemeByte_t* _buf, MemeInteger_t _len, uint32_t* _out, void*);

MemeInteger_t 
mmutf_default_convert_u16to8(
    const uint16_t* _buf, MemeInteger_t _len, MemeByte_t* _out, void*);

MemeInteger_t 
mmutf_default_convert_u16to32(
    const uint16_t* _buf, MemeInteger_t _len, uint32_t* _out, void*);

MemeInteger_t
mmutf_default_convert_u32to8(
    const uint32_t* _buf, MemeInteger_t _len, MemeByte_t* _out, void*);

MemeInteger_t
mmutf_default_convert_u32to16(
    const uint32_t* _buf, MemeInteger_t _len, uint16_t* _out, void*);



inline mghw_simd_instruction_t
mmutf_default_required_simd_instruction_sets(void* _data)
{
    return MGHW_SIMD_INSTRUCTION__DEFAULT;
}

inline MemeInteger_t
mmutf_default_u8valid(
    const MemeByte_t* _buf, MemeInteger_t _len, void* _data)
{
    const MemeInteger_t total = _len;
    if (!_buf)
        return 0;

    while (_len > 0) {
        if (*_buf < 0x80) {
            /* Probe only at the start of an ASCII run. Load complete blocks
             * with memcpy so views need neither alignment nor padding. */
            while (_len >= 16) {
                uint64_t words[2];
                memcpy(words, _buf, sizeof(words));
                if ((words[0] | words[1]) & UINT64_C(0x8080808080808080))
                    break;
                _buf += 16;
                _len -= 16;
            }
            /* Stop at the first high bit. Embedded NUL is valid ASCII. */
            while (_len > 0 && *_buf < 0x80) {
                ++_buf;
                --_len;
            }
        } else {
            const int width = mmutf_impl_multibyte_width(_buf, _len);
            if (width < 0)
                break;
            _buf += width;
            _len -= width;
        }
    }
    return total - _len;
}

inline MemeInteger_t
mmutf_default_u16valid(
    const uint16_t* _buf, MemeInteger_t _len, void* _data)
{
    int charSize = 0;
    MemeInteger_t pos = 0;

    if (!_buf) {
        return pos;
    }

    while (_len > 0) {
        charSize = mmutf_u16rune_valid(_buf, _len);
        if (charSize == -1) {
            break;
        }
        _buf += charSize;
        _len -= charSize;
        pos  += charSize;
    }

    return pos;
}

inline MemeInteger_t
mmutf_default_u8rune_size(
    const MemeByte_t* _buf, MemeInteger_t _len, void* _data)
{
    int byteSize = 0;
    MemeInteger_t runeSize = 0;

    if (!_buf) {
        return runeSize;
    }
    
    while (_len > 0) {
        byteSize = mmutf_u8rune_char_size(*_buf);
        if (byteSize == -1) {
            break;
        }
        _buf += byteSize;
        _len -= byteSize;

        if (_len >= 0)
            ++runeSize;
    }
    
    return runeSize;
}

inline MemeInteger_t
mmutf_default_u16rune_size(
    const uint16_t* _buf, MemeInteger_t _len, void* _data)
{
    int charSize = 0;
    MemeInteger_t runeSize = 0;

    if (!_buf) {
        return runeSize;
    }

    while (_len > 0) {
        charSize = mmutf_u16rune_char_size(*_buf);
        if (charSize == -1) {
            break;
        }
        
        _buf += charSize;
        _len -= charSize;

        if (_len >= 0)
            ++runeSize;
    }

    return runeSize;
}


#define MMUTF_DEFAULT_CHAR_SIZE_X_FROM_Y(UTFX, UTFY, BUF, LEN) \
do {\
    int srcCharSize = 0; \
    int dstCharSize = 0; \
    int sum = 0; \
    if (!BUF) \
        return 0; \
    \
    while (LEN > 0) {\
        dstCharSize = mmutf_##UTFX##char_size_from##UTFY(BUF, LEN, &srcCharSize); \
        if (dstCharSize == -1) \
            break; \
        BUF += srcCharSize; \
        LEN -= srcCharSize; \
        sum += dstCharSize; \
    } \
\
    return sum; \
} while (0)

inline MemeInteger_t
mmutf_default_char_size_u8from16(
    const uint16_t* _buf, MemeInteger_t _len, void* _data)
{
    MMUTF_DEFAULT_CHAR_SIZE_X_FROM_Y(u8, 16, _buf, _len);
}

inline MemeInteger_t
mmutf_default_char_size_u8from32(
    const uint32_t* _buf, MemeInteger_t _len, void* _data)
{
    MMUTF_DEFAULT_CHAR_SIZE_X_FROM_Y(u8, 32, _buf, _len);
}

inline MemeInteger_t
mmutf_default_char_size_u16from8(
    const MemeByte_t* _buf, MemeInteger_t _len, void* _data)
{
    MMUTF_DEFAULT_CHAR_SIZE_X_FROM_Y(u16, 8, _buf, _len);
}

inline MemeInteger_t
mmutf_default_char_size_u16from32(
    const uint32_t* _buf, MemeInteger_t _len, void* _data)
{
    MMUTF_DEFAULT_CHAR_SIZE_X_FROM_Y(u16, 32, _buf, _len);
}

inline MemeInteger_t
mmutf_default_char_size_u32from8(
    const MemeByte_t* _buf, MemeInteger_t _len, void* _data)
{
    MMUTF_DEFAULT_CHAR_SIZE_X_FROM_Y(u32, 8, _buf, _len);
}

inline MemeInteger_t
mmutf_default_char_size_u32from16(
    const uint16_t* _buf, MemeInteger_t _len, void* _data)
{
    MMUTF_DEFAULT_CHAR_SIZE_X_FROM_Y(u32, 16, _buf, _len);
}

#define MMUTF_DEFAULT_CONVERT_X_TO_Y(UTFX, UTFY, BUF, LEN, OUT) \
do{\
    MemeInteger_t pos = 0; \
    int srcCharSize   = 0; \
    int dstCharSize   = 0; \
    uint32_t u32rune  = 0; \
    \
    if (!BUF) { \
        return pos; \
    } \
    \
    while (LEN > 0) { \
        srcCharSize = mmutf_##UTFX##rune_get_u32(BUF, LEN, &u32rune); \
        if (srcCharSize == -1) { \
            break; \
        } \
        \
        dstCharSize = mmutf_##UTFY##rune_set_u32(OUT + pos, INTPTR_MAX, u32rune); \
        if (dstCharSize == -1) { \
            break; \
        } \
        \
        BUF += srcCharSize; \
        LEN -= srcCharSize; \
        pos += dstCharSize; \
    } \
    return pos; \
} while(0)

inline MemeInteger_t
mmutf_default_convert_u8to16(
    const MemeByte_t* _buf, MemeInteger_t _len, uint16_t* _out, void* _data)
{
    /* Hand-written rather than MMUTF_DEFAULT_CONVERT_X_TO_Y so that an overlong
       encoding of U+0000 can be replaced before it reaches the UTF-16 output.

       A multi-byte sequence that decodes to U+0000 (C0 80, E0 80 80,
       F0 80 80 80, F8 80 80 80 80, FC 80 80 80 80 80) would otherwise emit a
       literal NUL code unit, which silently truncates any consumer that treats
       the result as a C string.  Each byte of such a sequence becomes one
       U+FFFD, so a 2-byte sequence yields two replacement characters and a
       6-byte sequence yields six.  A single 0x00 byte still decodes to U+0000
       unchanged, and no other overlong form (C1 BF, E0 9F BF, ...) is affected.

       mmutf_u16char_size_from8 applies the same width rule, so the size pass
       and this one stay in step. */
    MemeInteger_t pos = 0;
    int srcCharSize   = 0;
    int dstCharSize   = 0;
    uint32_t u32rune  = 0;

    if (!_buf) {
        return pos;
    }

    while (_len > 0) {
        srcCharSize = mmutf_u8rune_get_u32(_buf, _len, &u32rune);
        if (srcCharSize == -1) {
            break;
        }

        if (u32rune == 0 && srcCharSize > 1) {
            /* Overlong encoding of U+0000: one U+FFFD per source byte. */
            for (int i = 0; i < srcCharSize; ++i) {
                dstCharSize = mmutf_u16rune_set_u32(_out + pos, INTPTR_MAX, 0xFFFD);
                if (dstCharSize == -1) {
                    return pos;
                }
                pos += dstCharSize;
            }
        }
        else {
            dstCharSize = mmutf_u16rune_set_u32(_out + pos, INTPTR_MAX, u32rune);
            if (dstCharSize == -1) {
                break;
            }
            pos += dstCharSize;
        }

        _buf += srcCharSize;
        _len -= srcCharSize;
    }
    return pos;
}

inline MemeInteger_t
mmutf_default_convert_u8to32(
    const MemeByte_t* _buf, MemeInteger_t _len, uint32_t* _out, void* _data)
{
    /* Same overlong-U+0000 rule as mmutf_default_convert_u8to16: every byte of
       such a sequence becomes one U+FFFD.  Hand-written rather than
       MMUTF_DEFAULT_CONVERT_X_TO_Y for that reason; mmutf_u32char_size_from8
       applies the matching width rule. */
    MemeInteger_t pos = 0;
    int srcCharSize   = 0;
    int dstCharSize   = 0;
    uint32_t u32rune  = 0;

    if (!_buf) {
        return pos;
    }

    while (_len > 0) {
        srcCharSize = mmutf_u8rune_get_u32(_buf, _len, &u32rune);
        if (srcCharSize == -1) {
            break;
        }

        if (u32rune == 0 && srcCharSize > 1) {
            for (int i = 0; i < srcCharSize; ++i) {
                dstCharSize = mmutf_u32rune_set_u32(_out + pos, INTPTR_MAX, 0xFFFD);
                if (dstCharSize == -1) {
                    return pos;
                }
                pos += dstCharSize;
            }
        }
        else {
            dstCharSize = mmutf_u32rune_set_u32(_out + pos, INTPTR_MAX, u32rune);
            if (dstCharSize == -1) {
                break;
            }
            pos += dstCharSize;
        }

        _buf += srcCharSize;
        _len -= srcCharSize;
    }
    return pos;
}

inline MemeInteger_t
mmutf_default_convert_u16to8(
    const uint16_t* _buf, MemeInteger_t _len, MemeByte_t* _out, void* _data)
{
    MMUTF_DEFAULT_CONVERT_X_TO_Y(u16, u8, _buf, _len, _out);
}

inline MemeInteger_t
mmutf_default_convert_u16to32(
    const uint16_t* _buf, MemeInteger_t _len, uint32_t* _out, void* _data)
{
    MMUTF_DEFAULT_CONVERT_X_TO_Y(u16, u32, _buf, _len, _out);
}

inline MemeInteger_t
mmutf_default_convert_u32to8(
    const uint32_t* _buf, MemeInteger_t _len, MemeByte_t* _out, void* _data)
{
    MMUTF_DEFAULT_CONVERT_X_TO_Y(u32, u8, _buf, _len, _out);
}

inline MemeInteger_t
mmutf_default_convert_u32to16(
    const uint32_t* _buf, MemeInteger_t _len, uint16_t* _out, void* _data)
{
    MMUTF_DEFAULT_CONVERT_X_TO_Y(u32, u16, _buf, _len, _out);
}

#undef MMUTF_DEFAULT_CONVERT_X_TO_Y
#undef MMUTF_DEFAULT_CHAR_SIZE_X_FROM_Y

MEME_EXTERN_C_SCOPE_ENDED

#endif // !MEME_UTF_DEFAULT_CONVERT_H_INCLUDED
