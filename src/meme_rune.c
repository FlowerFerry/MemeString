
#include "meme/string_fwd.h"
#include <meme/utf/u8rune_fwd.h>
#include <meme/rune.h>
#include <meme/impl/algorithm.h>
#include <mego/predef/symbol/likely.h>
#include <string.h>

MEME_EXTERN_C_SCOPE_START

MEME_API int MEME_STDCALL
MemeRuneIndex_isSpace(const mmbyte_t* _buf, int _size)
{
    int size = 0;
    assert(_buf != NULL);

    if (MEGO_SYMBOL__UNLIKELY(_size < 1))
        return 0;
    
    size = mmutf_u8rune_char_size(_buf[0]);
    if (MEGO_SYMBOL__UNLIKELY(size < 0))
        return 0;
    size = MemeMath_Min(size, _size);

    switch (size) {
    case 1:
        return isspace(_buf[0]) ? 1 : 0;
    case 2: {
        if (_buf[0] == 0xC2)
        {
            switch (_buf[1]) {
            case 0x85: // U+0085 NEXT LINE (NEL)
            case 0xA0: // U+00A0 NO-BREAK SPACE
                return 1;
            default:
                return 0;
            }
        }
        else {
            return 0;
        }
    }
    case 3: {
        if (_buf[0] == 0xE3 && _buf[1] == 0x80 && _buf[2] == 0x80)
        {
            // U+3000 IDEOGRAPHIC SPACE
            return 1;
        }
        else if (_buf[0] == 0xE2 && _buf[1] == 0x80)
        {
            switch (_buf[2]) {
            case 0x80: // U+2000 EN QUAD
            case 0x81: // U+2001 EM QUAD
            case 0x82: // U+2002 EN SPACE
            case 0x83: // U+2003 EM SPACE
            case 0x84: // U+2004 THREE-PER-EM SPACE
            case 0x85: // U+2005 FOUR-PER-EM SPACE
            case 0x86: // U+2006 SIX-PER-EM SPACE
            case 0x87: // U+2007 FIGURE SPACE
            case 0x88: // U+2008 PUNCTUATION SPACE
            case 0x89: // U+2009 THIN SPACE
            case 0x8A: // U+200A HAIR SPACE
            case 0x8B: // U+200B ZERO WIDTH SPACE
            case 0x8C: // U+200C ZERO WIDTH NON-JOINER (ZWNJ)
            case 0x8D: // U+200D ZERO WIDTH JOINER (ZWJ)
            case 0xA8: // U+2028 LINE SEPARATOR
            case 0xA9: // U+2029 PARAGRAPH SEPARATOR
            case 0xAF: // U+202F NARROW NO-BREAK SPACE
                return 1;
            default:
                return 0;
            }
        }
        else if (_buf[0] == 0xE2 && _buf[1] == 0x81)
        {
            switch (_buf[2]) {
            case 0x9F: // U+205F MEDIUM MATHEMATICAL SPACE (MMSP)
            case 0xA0: // U+2060 WORD JOINER
                return 1;
            default:
                return 0;
            }
        }
        else if (_buf[0] == 0xE1)
        {
            if (_buf[1] == 0x9A && _buf[2] == 0x80)
                return 1; // U+1680 OGHAM SPACE MARK
            else if (_buf[1] == 0xA0 && _buf[2] == 0x8E)
                return 1; // U+180E MONGOLIAN VOWEL SEPARATOR
            else
                return 0;
        }
        else if (_buf[0] == 0xEF && _buf[1] == 0xBB && _buf[2] == 0xBF)
        {
            // UTF-8 BOM
            return 1;
        }
        else {
            return 0;
        }
    }
    default:
        return 0;
    }
}

MEME_API int MEME_STDCALL
MemeRuneIndex_isFullWidthDigit(const mmbyte_t* _buf, int _size)
{
    int size = 0;
    assert(_buf != NULL);

    if (MEGO_SYMBOL__UNLIKELY(_size < 1))
        return 0;

    size = mmutf_u8rune_char_size(_buf[0]);
    if (MEGO_SYMBOL__UNLIKELY(size < 0))
        return 0;
    size = MemeMath_Min(size, _size);

    if (MEGO_SYMBOL__LIKELY(size == 3))
    {
        return _buf[0] == 0xEF && _buf[1] == 0xBC && _buf[2] >= 0x90 && _buf[2] <= 0x99;
    }
    
    return 0;
}

MEME_API int MEME_STDCALL
MemeRuneIndex_isChineseDigit(const mmbyte_t* _buf, int _size)
{
    int size = 0;
    assert(_buf != NULL);

    if (MEGO_SYMBOL__UNLIKELY(_size < 1))
        return 0;

    size = mmutf_u8rune_char_size(_buf[0]);
    if (MEGO_SYMBOL__UNLIKELY(size < 0))
        return 0;
    size = MemeMath_Min(size, _size);

    if (MEGO_SYMBOL__LIKELY(size == 3)) 
    {
        switch (_buf[0]) {
        case 0xE3: {
            // U+3007 IDEOGRAPHIC NUMBER ZERO
            return _buf[1] == 0x80 && _buf[2] == 0x87;
        }
        case 0xE4: {
            switch (_buf[1]) {
            case 0xB8: {
                switch (_buf[2]) {
                case 0x80: // U+4E00 (one)
                case 0x83: // U+4E03 (seven)
                case 0x89: // U+4E09 (three)
                    return 1;
                default:
                    return 0;
                }
            }
            case 0xB9: {
                // U+4E5D (nine)
                return _buf[2] == 0x9D;
            }
            case 0xBA: {
                // U+4E8C (two) or U+4E94 (five)
                return _buf[2] == 0x8C || _buf[2] == 0x94;
            }
            case 0xBC: {
                // U+4F0D (five, financial form)
                return _buf[2] == 0x8D;
            }
            default:
                return 0;
            }
        case 0xE5: {
            switch (_buf[1]) {
            case 0x85: {
                // U+516B (eight) or U+516D (six)
                return _buf[2] == 0xAB || _buf[2] == 0xAD;
            }
            case 0x8F:
                // U+53C1 (three, financial form)
                return _buf[2] == 0x81;
            case 0x9B:
                // U+56DB (four)
                return _buf[2] == 0x9B;
            case 0xA3:
                // U+58F9 (one, financial form)
                return _buf[2] == 0xB9;
            default:
                return 0;
            }
        }
        case 0xE6: {
            // U+634C (eight, financial form) or U+67D2 (seven, financial form)
            return (_buf[1] == 0x8D && _buf[2] == 0x8C) || (_buf[1] == 0x9F && _buf[2] == 0x92);
        }
        case 0xE7: {
            // U+7396 (nine, financial form)
            return _buf[1] == 0x8E && _buf[2] == 0x96;
        }
        case 0xE8: {
            // U+8086 (four, financial form) or U+8D30 (two, financial form)
            return (_buf[1] == 0x82 && _buf[2] == 0x86) || (_buf[1] == 0xB4 && _buf[2] == 0xB0);
        }
        case 0xE9: {
            // U+9646 (six, financial form) or U+96F6 (zero)
            return (_buf[1] == 0x99 && _buf[2] == 0x86) || (_buf[1] == 0x9B && _buf[2] == 0xB6);
        }
        default:
            return 0;
        }
        }
    }

    return 0;
}

int MemeRune_compare(const MemeRune_t* _lhs, const MemeRune_t* _rhs)
{
    mmint_t lsize = MemeRune_size(_lhs);
    mmint_t rsize = MemeRune_size(_rhs);
    return memcmp(_lhs->byte, _rhs->byte, MemeMath_Min(lsize, rsize));
	
	//uint8_t index = 0;
	//while (_lhs->byte[index] && _rhs->byte[index]) 
	//{
	//	if(_lhs->byte[index] != _rhs->byte[index]) 
	//	{
	//		break;
	//	}
	//	++index;
	//}
	//return (int)_lhs->byte[index] - (int)_rhs->byte[index];
}

int MemeRune_withinCjkUnifiedIdeographs(const MemeRune_t* _ch)
{
	// CJK Unified Ideographs U+4E00 - U+9FFF
	// U+4E00 is encoded as UTF-8: 0xE4 0xB8 0x80
	MemeRune_t begin = { .byte = { 0xE4, 0xB8, 0x80, 0x00 } };
	MemeRune_t end   = { .byte = { 0xE9, 0xBE, 0xBF, 0x00 } };
	return 0 <= MemeRune_compare(_ch, &begin) && MemeRune_compare(_ch, &end) <= 0;
}

int MemeRune_withinCjkUnifiedIdeographsExtensionA(const MemeRune_t* _ch)
{
	// CJK Unified Ideographs Extension A U+3400 - U+4DBF
	MemeRune_t begin = { .byte = { 0xE3, 0x90, 0x80, 0x00 } };
	MemeRune_t end   = { .byte = { 0xE4, 0xB6, 0xBF, 0x00 } };
	return 0 <= MemeRune_compare(_ch, &begin) && MemeRune_compare(_ch, &end) <= 0;
}

int MemeRune_withinCjkUnifiedIdeographsExtensionB(const MemeRune_t* _ch)
{
	(void)_ch;
	return MGEC__NOSYS;
}

int MemeRune_withinCjkUnifiedIdeographsExtensionC(const MemeRune_t* _ch)
{
	(void)_ch;
	return MGEC__NOSYS;
}

int MemeRune_withinCjkUnifiedIdeographsExtensionD(const MemeRune_t* _ch)
{
	(void)_ch;
	return MGEC__NOSYS;
}

int MemeRune_withinCjkUnifiedIdeographsExtensionE(const MemeRune_t* _ch)
{
	(void)_ch;
	return MGEC__NOSYS;
}

int MemeRune_withinCjkUnifiedIdeographsExtensionF(const MemeRune_t* _ch)
{
	(void)_ch;
	return MGEC__NOSYS;
}

int MemeRune_withinCjkUnifiedIdeographsExtensionG(const MemeRune_t* _ch)
{
	(void)_ch;
	return MGEC__NOSYS;
}

int MemeRune_withinCjkCompatibilityIdeographs(const MemeRune_t* _ch)
{
	(void)_ch;
	return MGEC__NOSYS;
}

int MemeRune_isChineseCharacter(const MemeRune_t* _ch)
{
	/* Only check the ranges that are fully implemented (main + Extension A).
	   Extensions B-G and Compatibility return MGEC__NOSYS to signal that
	   they are unimplemented; those negative codes must NOT be treated as
	   a positive match. */
	return MemeRune_withinCjkUnifiedIdeographs(_ch)
		|| MemeRune_withinCjkUnifiedIdeographsExtensionA(_ch);
	/*
	 * Unimplemented ranges (reserved for future implementation):
	 *   MemeRune_withinCjkUnifiedIdeographsExtensionB(_ch)
	 *   MemeRune_withinCjkUnifiedIdeographsExtensionC(_ch)
	 *   MemeRune_withinCjkUnifiedIdeographsExtensionD(_ch)
	 *   MemeRune_withinCjkUnifiedIdeographsExtensionE(_ch)
	 *   MemeRune_withinCjkUnifiedIdeographsExtensionF(_ch)
	 *   MemeRune_withinCjkUnifiedIdeographsExtensionG(_ch)
	 *   MemeRune_withinCjkCompatibilityIdeographs(_ch)
	 */
}

MEME_EXTERN_C_SCOPE_ENDED