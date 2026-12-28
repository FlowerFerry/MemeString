
#include "meme/impl/algorithm.h"
#include <meme/impl/casefold.h>
#include <meme/impl/simd/simd.h>
#include <meme/impl/string.h>
#include <meme/simd/simd.h>
#include <mego/predef/charset.h>
#include <mego/predef/symbol/likely.h>

#include <assert.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

static MemeInteger_t __MemeBoyerMoore_isPrefix(
    const uint8_t* _word, MemeInteger_t _word_len, MemeInteger_t _pos)
{
    MemeInteger_t index;
    MemeInteger_t suffixlen = _word_len - _pos;

    for (index = 0; index < suffixlen; ++index)
    {
        if (_word[index] != _word[_pos + index])
        {
            return 0;
        }
    }
    return 1;
}

static MemeInteger_t __MemeBoyerMoore_suffixLength(
    const uint8_t* _word, MemeInteger_t _word_len, MemeInteger_t _pos)
{
    MemeInteger_t index;
    for (index = 0; (_word[_pos - index] == _word[_word_len - 1 - index]) && (index < _pos); ++index);
    return index;
}

void MemeBoyerMoore_makeBadDelta(
    MemeInteger_t* _delta1, MemeInteger_t _delta1_len,
    const uint8_t* _pat, MemeInteger_t _pat_len) 
{
    mmsimd_iptr_fill(_delta1, _delta1_len, _pat_len);

    // TO_DO : It can also be optimized
    //for (MemeInteger_t index = 0; index < _delta1_len; ++index) 
    //    _delta1[index] = _pat_len;
    
    for (MemeInteger_t index = 0; index < _pat_len - 1; ++index)
        _delta1[_pat[index]] = _pat_len - 1 - index;
    
}

/* Linear-time suffix table used by the good-suffix construction.
 *
 * suff[i] is the length of the longest suffix of pat[0..i] that is also a
 * suffix of the whole pattern.  Built by the classic Z-algorithm-style scan
 * (Gusfield, "Algorithms on Strings, Trees, and Sequences", section 2.3.2),
 * O(m) time and O(m) extra space. */
/* Allocates _count MemeInteger_t, rejecting sizes whose byte count would wrap
 * size_t.  Without this check a needle length near SIZE_MAX / sizeof would
 * truncate the product to a small number, malloc would succeed, and the
 * caller would then write far past the block.
 * Returns NULL when the request is impossible or the allocation fails. */
static MemeInteger_t* __MemeBoyerMoore_allocTables(MemeInteger_t _count)
{
    if (_count <= 0)
        return NULL;
    if ((size_t)_count > SIZE_MAX / sizeof(MemeInteger_t))
        return NULL;
    return (MemeInteger_t*)malloc((size_t)_count * sizeof(MemeInteger_t));
}

static void __MemeBoyerMoore_computeSuffixes(
    const uint8_t* _pat, MemeInteger_t _pat_len, MemeInteger_t* _suff)
{
    MemeInteger_t f = 0;
    MemeInteger_t g = _pat_len - 1;
    MemeInteger_t i;

    _suff[_pat_len - 1] = _pat_len;

    for (i = _pat_len - 2; i >= 0; --i)
    {
        if (i > g && _suff[i + _pat_len - 1 - f] < i - g)
        {
            _suff[i] = _suff[i + _pat_len - 1 - f];
        }
        else
        {
            if (i < g)
                g = i;
            f = i;
            while (g >= 0 && _pat[g] == _pat[g + _pat_len - 1 - f])
                --g;
            _suff[i] = f - g;
        }
    }
}

void MemeBoyerMoore_makeGoodDelta(MemeInteger_t* _delta2, const uint8_t* _pat, MemeInteger_t _pat_len)
{
    MemeInteger_t  small_suff[MEME_IMPL_LOCAL_NEEDLE_MAX];
    MemeInteger_t* suff = small_suff;
    MemeInteger_t  i, j;

    if (_pat_len > MEME_IMPL_LOCAL_NEEDLE_MAX)
    {
        suff = __MemeBoyerMoore_allocTables(_pat_len);
        if (suff == NULL)
        {
            /* Allocation failure: fall back to the always-correct naive
             * construction so callers never receive an uninitialised table. */
            MemeInteger_t p;
            MemeInteger_t last_prefix_index = 1;
            for (p = _pat_len - 1; p >= 0; --p)
            {
                if (__MemeBoyerMoore_isPrefix(_pat, _pat_len, p + 1))
                    last_prefix_index = p + 1;
                _delta2[p] = (_pat_len - 1 - p) + last_prefix_index;
            }
            for (p = 0; p < _pat_len - 1; ++p)
            {
                MemeInteger_t slen = __MemeBoyerMoore_suffixLength(_pat, _pat_len, p);
                if (slen > p)
                    slen = p;
                if (_pat[p - slen] != _pat[_pat_len - 1 - slen])
                    _delta2[_pat_len - 1 - slen] = _pat_len - 1 - p + slen;
            }
            return;
        }
    }

    __MemeBoyerMoore_computeSuffixes(_pat, _pat_len, suff);

    /* Build window shifts directly in the output, then convert in place. */
    for (i = 0; i < _pat_len; ++i)
        _delta2[i] = _pat_len;

    /* Case 1: a proper suffix of pat[0..i] also occurs earlier in the pattern. */
    j = 0;
    for (i = _pat_len - 1; i >= 0; --i)
        if (suff[i] == i + 1)
            for (; j < _pat_len - 1 - i; ++j)
                if (_delta2[j] == _pat_len)
                    _delta2[j] = _pat_len - 1 - i;

    /* Case 2: the longest suffix of the whole pattern that is also a prefix. */
    for (i = 0; i <= _pat_len - 2; ++i)
        _delta2[_pat_len - 1 - suff[i]] = _pat_len - 1 - i;

    /* The search loops in this file add the shift to the MISMATCHED byte's
     * index, not to the pattern's right end, so convert the window shift into
     * a distance from the mismatch position.  Without this offset the tables
     * would be shifted by (m - 1 - j) and matches would be missed. */
    for (j = 0; j < _pat_len; ++j)
        _delta2[j] += _pat_len - 1 - j;

    if (suff != small_suff) free(suff);
}

enum MemeImpl_SearchMode {
    MemeImpl_FindFirst,
    MemeImpl_FindLast,
    MemeImpl_CountOverlapping,
    MemeImpl_CountDisjoint
};

/* Search one explicit-length range with one set of tables. The pattern has
 * already been folded when matching without ASCII case sensitivity. */
static mmint_t MemeImpl_scanBoyerMoore(
    const uint8_t* hay, mmint_t n, const uint8_t* pat, mmint_t m,
    const mmint_t* bad, const mmint_t* good, int fold, enum MemeImpl_SearchMode mode)
{
    const mmint_t last = m - 1;
    /* good[0] is relative to the mismatch at byte zero. Removing last
     * recovers the window shift to the longest proper border (period). */
    const mmint_t shift = mode == MemeImpl_CountOverlapping ? good[0] - last : m;
    const uint8_t tail = pat[last];
    /* Both end and the bad-character shift fit in a signed index.
     * Their sum fits in size_t, even when it passes the end of the input. */
    size_t end = (size_t)last;
    mmint_t known = 0, count = 0;
    while (end < (size_t)n) {
        const uint8_t byte = fold ? MemeImpl_foldAscii(hay[end]) : hay[end];
        if (byte != tail) {
            /* A bad-character shift alone is sufficient on a tail miss. */
            end += (size_t)bad[byte];
            known = 0;
            continue;
        }
        mmint_t j = last - 1, i = (mmint_t)end - 1;
        while (j >= known && (fold ? MemeImpl_foldAscii(hay[i]) : hay[i]) == pat[j]) {
            --i;
            --j;
        }
        if (j >= known) {
            const uint8_t mismatch = fold ? MemeImpl_foldAscii(hay[i]) : hay[i];
            const mmint_t move = MemeMath_Max(bad[mismatch], good[j]);
            if (move >= n - i)
                break;
            end = (size_t)(i + move);
            known = 0;
            continue;
        }
        if (mode == MemeImpl_FindFirst)
            return (mmint_t)end - last;
        ++count;
        end += (size_t)shift;
        /* Galil's rule: the previous match proves the overlapping
         * prefix. Any mismatch discards that proof before we shift. */
        known = m - shift;
    }
    return mode == MemeImpl_FindFirst ? -1 : count;
}

/* In NUL-terminated mode, check only new bytes passed by a shift. */
static mmint_t MemeImpl_findTerminated(
    const uint8_t* hay, const uint8_t* pat, mmint_t m,
    const mmint_t* bad, const mmint_t* good, int fold)
{
    mmint_t end = m - 1;
    mmint_t checked = -1;
    for (;;) {
        while (checked < end)
            if (!hay[++checked])
                return -1;
        mmint_t i = end;
        for (mmint_t j = m - 1; ; --j, --i) {
            const uint8_t byte = fold ? MemeImpl_foldAscii(hay[i]) : hay[i];
            if (byte != pat[j]) {
                const mmint_t move = MemeMath_Max(bad[byte], good[j]);
                if (move > MMINT_MAX - i)
                    return -1;
                end = i + move;
                break;
            }
            if (!j)
                return i;
        }
    }
}

/* Prefer a distinct second probe in runs of a repeated byte. Keep the
 * widest separation when there is no such byte in the pattern. */
static mmint_t MemeImpl_secondProbe(const uint8_t* pat, mmint_t m)
{
    mmint_t i = m - 1;
    while (i && pat[i] == pat[0])
        --i;
    return i ? i : m - 1;
}

/* The pattern is reversed, but the haystack stays in original coordinates.
 * A mismatch at i moves the left edge to i - shift. A negative result
 * finishes the search without forming a pointer before the buffer. */
static mmint_t MemeImpl_scanReverse(
    const uint8_t* hay, mmint_t n, const uint8_t* pat, mmint_t m,
    const mmint_t* bad, const mmint_t* good, int fold)
{
    mmint_t start = n - m;
    while (start >= 0) {
        mmint_t i = start;
        for (mmint_t j = m - 1; ; --j, ++i) {
            const uint8_t byte = fold ? MemeImpl_foldAscii(hay[i]) : hay[i];
            if (byte != pat[j]) {
                start = i - MemeMath_Max(bad[byte], good[j]);
                break;
            }
            if (!j)
                return start;
        }
    }
    return -1;
}

static mmint_t MemeImpl_longSearch(
    const uint8_t* hay, mmint_t n, const uint8_t* pat, mmint_t m,
    mmflag_case_sensit_t cs, enum MemeImpl_SearchMode mode)
{
    mmint_t bad[256], good_local[MEME_IMPL_LOCAL_NEEDLE_MAX];
    uint8_t copy_local[MEME_IMPL_LOCAL_NEEDLE_MAX];
    mmint_t* good = good_local;
    uint8_t* copy = copy_local;
    const int fold = !(cs & MemeFlag_CaseSensitive);
    const int reverse = mode == MemeImpl_FindLast;
    mmint_t result;

    /* Very long needles can skip hundreds of bytes at a time. For those,
     * only try a sequential SIMD scan if building the tables would already
     * touch a sizeable fraction of the input. */
    mmint_t start = 0, matches = 0;
    if (!fold && !reverse && n >= 0) {
        if ((m <= 256 || n / m <= 256) && mmsimd_u8_has_fast_dual_pos()) {
            const mmint_t probe = MemeImpl_secondProbe(pat, m);
            const mmint_t candidates = n - m + 1;
            /* Bound total verification work to one input length plus a
             * single pattern. Also cap the number of SIMD restarts. */
            mmint_t budget = 1 + candidates / MemeMath_Max(m, MEME_IMPL_FEW_CANDIDATES);
            while (budget-- > 0 && start < candidates) {
                /* Only legal starts, even when probe is not the last byte. */
                const mmint_t hit = mmsimd_u8_find_dual_pos(hay + start,
                    candidates - start + probe, pat[0], 0, pat[probe], probe);
                if (hit < 0)
                    return mode == MemeImpl_FindFirst ? -1 : matches;
                start += hit;
                if (!memcmp(hay + start, pat, (size_t)m)) {
                    if (mode == MemeImpl_FindFirst)
                        return start;
                    ++matches;
                    start += mode == MemeImpl_CountDisjoint ? m : 1;
                } else {
                    ++start;
                }
            }
            if (start >= candidates)
                return mode == MemeImpl_FindFirst ? -1 : matches;
        } else if (mode == MemeImpl_FindFirst && !memcmp(hay, pat, (size_t)m)) {
            return 0;
        }
    }

    if (m > MEME_IMPL_LOCAL_NEEDLE_MAX) {
        /* -1 also tells the counting wrapper to retry without tables.
         * Never return a partial count from the vector prefix. */
        good = __MemeBoyerMoore_allocTables(m);
        if (!good)
            return -1;
        if (fold || reverse) {
            copy = (uint8_t*)malloc((size_t)m);
            if (!copy) {
                free(good);
                return -1;
            }
        }
    }
    if (fold || reverse) {
        for (mmint_t i = 0; i < m; ++i) {
            const uint8_t b = pat[reverse ? m - 1 - i : i];
            copy[i] = fold ? MemeImpl_foldAscii(b) : b;
        }
        pat = copy;
    }

    MemeBoyerMoore_makeBadDelta(bad, 256, pat, m);
    MemeBoyerMoore_makeGoodDelta(good, pat, m);
    if (reverse)
        result = MemeImpl_scanReverse(hay, n, pat, m, bad, good, fold);
    else if (n < 0)
        result = MemeImpl_findTerminated(hay, pat, m, bad, good, fold);
    else
        result = MemeImpl_scanBoyerMoore(hay + start, n - start, pat, m, bad, good, fold, mode);

    if (copy != copy_local) free(copy);
    if (good != good_local) free(good);
    if (mode == MemeImpl_FindFirst)
        return result < 0 ? -1 : start + result;
    return matches + result;
}

/* ── short-needle fast paths ──────────────────────────────────────────── */

/*
 * Boyer-Moore pays a fixed preprocessing cost (a 256-entry bad-character
 * table plus a good-suffix table) before it examines a single
 * byte.  For a short needle that cost dominates: measured on this host, a
 * 3-byte needle in a 91-byte haystack took 103 ns through BM versus 5 ns
 * through strstr.
 *
 * These helpers therefore avoid BM for the cases where it cannot pay for
 * itself:
 *   - needle_len <= MEME_IMPL_SHORT_NEEDLE_MAX, or
 *   - at most MEME_IMPL_FEW_CANDIDATES possible start positions
 *
 * Strategy: locate the first needle byte with the SIMD dispatcher (which
 * already picks AVX2 / NEON / scalar at runtime), verify the LAST byte, then
 * memcmp the middle.  Checking the last byte before the middle is what makes
 * this cheap: real text usually differs at the end of a candidate rather than
 * in the interior, so most candidates are rejected by a single compare.
 *
 * Both helpers require a non-negative _haystack_len and 2 <= _needle_len.
 */

static int __MemeImpl_shouldUseShortPath(mmint_t _haystack_len, mmint_t _needle_len)
{
    if (_needle_len <= MEME_IMPL_SHORT_NEEDLE_MAX)
        return 1;

    /* Unknown haystack length: the candidate count cannot be evaluated yet,
     * so only the needle-length rule applies. */
    if (_haystack_len < 0)
        return 0;

    /* A haystack shorter than the needle can never match; the short helpers
     * return -1 immediately for this case too. */
    if (_haystack_len < _needle_len)
        return 1;

    /* candidate_count = _haystack_len - _needle_len + 1
     *
     * Keep FastScan while candidate_count <= MEME_IMPL_FEW_CANDIDATES:
     *   _haystack_len - _needle_len + 1 <= FEW
     *   _haystack_len - _needle_len     <  FEW
     * Computing it as a strict '<' avoids the +1 (and the overflow it could
     * cause at the extremes). */
    return (_haystack_len - _needle_len) < (mmint_t)MEME_IMPL_FEW_CANDIDATES;
}

/* memcmp equivalent that optionally folds both operands.  Kept as a tiny
 * loop rather than two call sites so the case-sensitive case still compiles
 * down to a real memcmp on MSVC. */
static int __MemeImpl_windowEquals(
    const uint8_t* _hay, const uint8_t* _needle,
    mmint_t _len, int _fold)
{
    if (!_fold)
        return memcmp(_hay, _needle, (size_t)_len) == 0;

    for (mmint_t i = 0; i < _len; ++i)
        if (MemeImpl_foldAscii(_hay[i]) != MemeImpl_foldAscii(_needle[i]))
            return 0;
    return 1;
}

mmint_t MemeImpl_shortForwardSearch(
    const uint8_t* _haystack, mmint_t _haystack_len,
    const uint8_t* _needle, mmint_t _needle_len,
    mmflag_case_sensit_t _cs)
{
    /* Highest index at which the needle can still fit (inclusive). */
    const mmint_t last_start = _haystack_len - _needle_len;
    const int     fold    = ((_cs & MemeFlag_CaseSensitive) == 0);
    const uint8_t first   = fold ? MemeImpl_foldAscii(_needle[0]) : _needle[0];
    const uint8_t last    = fold ? MemeImpl_foldAscii(_needle[_needle_len - 1])
                                : _needle[_needle_len - 1];
    const mmint_t mid_len = _needle_len - 2;
    mmint_t       pos = 0;

    /* Only ASCII letters have a case pair.  Folding '@' (0x40) gives '`'
     * (0x60), '[' (0x5B) gives '{' (0x7B), 0x80 gives 0xA0 -- none of those
     * are case variants, so pairing them would produce false matches.
     * first_is_letter gates the two-key scan for exactly this reason. */
    const int     first_is_letter =
        fold && first >= 0x61u && first <= 0x7au;
    const uint8_t alternate =
        first_is_letter ? (uint8_t)(first ^ 0x20u) : first;

    /* Dual-position prefilter.  A single-byte scan returns one candidate at a
     * time, so a needle whose first byte is common in the haystack ("ab" over
     * "aaaa...") re-enters the SIMD routine for every position.  Filtering on
     * two needle positions inside the vector unit rejects almost all of those
     * candidates before they cost a scalar verification.
     *
     * Only usable when the two positions differ (a 2-byte needle uses
     * offsets 0 and 1) and when neither position needs case folding, because
     * the SIMD compare is exact: a folded first byte would need the two-key
     * (lower/upper) variant, which the dual-position entry point does not
     * provide. */
    const int use_dual = (!fold && _needle_len >= 2);
    mmint_t span = _needle_len - 1;
    mmint_t alternate_span = span;
    mmint_t verify_len = mid_len;

    while (pos <= last_start)
    {
        mmint_t hit;

        if (use_dual)
        {
            const mmint_t limit = last_start - pos;   /* relative last start */
            mmint_t rel = mmsimd_u8_find_dual_pos(
                _haystack + pos, limit + 1 + span,
                first, 0, _needle[span], span);

            if (rel < 0)
                return -1;
            if (rel > limit)
                return -1;

            hit = pos + rel;
            /* Offsets 0 and span already matched inside the vector filter. */
            if (verify_len < 1
                || !memcmp(_haystack + hit + 1, _needle + 1, (size_t)verify_len))
            {
                return hit;
            }

            /* Equal endpoints can admit every start in a run of one byte.
             * Alternate probes after false positives: the interior probe
             * can itself be common in a periodic input. Compute it once. */
            if (first == last) {
                if (verify_len == mid_len) {
                    alternate_span = MemeImpl_secondProbe(_needle, _needle_len);
                    ++verify_len; /* The tail is no longer guaranteed. */
                }
                span = span == _needle_len - 1 ? alternate_span : _needle_len - 1;
            }
            pos = hit + 1;
            continue;
        }

        {
            const mmint_t scan_len = last_start - pos + 1;
            mmint_t rel;

            if (first_is_letter)
            {
                /* Both cases of the first byte in one SIMD pass. */
                rel = mmsimd_u8_find_dual_val(_haystack + pos, scan_len, first, alternate);
            }
            else
            {
                rel = mmsimd_u8_find(_haystack + pos, scan_len, first);
            }

            if (rel < 0)
                return -1;

            hit = pos + rel;
        }

        /* Last byte next: a single compare rejects most candidates.
         * mid_len < 1 covers both the 1-byte needle (mid_len == -1: first
         * and last are the same byte, already compared above) and the
         * 2-byte needle (mid_len == 0: nothing between first and last). */
        {
            const uint8_t hay_last = _haystack[hit + _needle_len - 1];
            if ((fold ? MemeImpl_foldAscii(hay_last) : hay_last) == last
                && (mid_len < 1
                    || __MemeImpl_windowEquals(_haystack + hit + 1,
                                               _needle + 1, mid_len, fold)))
            {
                return hit;
            }

            pos = hit + 1;
        }
    }

    return -1;
}

static mmint_t __MemeImpl_shortReverseSearch(
    const uint8_t* _haystack, mmint_t _haystack_len,
    const uint8_t* _needle, mmint_t _needle_len,
    mmflag_case_sensit_t _cs)
{
    const int     fold    = ((_cs & MemeFlag_CaseSensitive) == 0);
    const uint8_t first   = fold ? MemeImpl_foldAscii(_needle[0]) : _needle[0];
    const uint8_t last    = fold ? MemeImpl_foldAscii(_needle[_needle_len - 1])
                                : _needle[_needle_len - 1];
    const mmint_t mid_len = _needle_len - 2;
    mmint_t       last_start = _haystack_len - _needle_len;

    /* See MemeImpl_shortForwardSearch: only ASCII letters have a case
     * pair, so only they may be searched as a two-key set. */
    const int     first_is_letter =
        fold && first >= 0x61u && first <= 0x7au;
    const uint8_t alternate =
        first_is_letter ? (uint8_t)(first ^ 0x20u) : first;

    while (last_start >= 0)
    {
        const mmint_t scan_len = last_start + 1;
        mmint_t rel;

        /* mmsimd_u8_rfind_dual_val scans 32-byte blocks from the end and takes the
         * highest matching bit, so the whole search stays linear.  Calling
         * rfind twice per candidate (the previous approach) rescanned the
         * remaining prefix each round, which is quadratic: 16 KiB of 'a'
         * with needle "ab" took 31 ms. */
        if (first_is_letter)
        {
            rel = mmsimd_u8_rfind_dual_val(_haystack, scan_len, first, alternate);
        }
        else
        {
            rel = mmsimd_u8_rfind(_haystack, scan_len, first);
        }

        if (rel < 0)
            return -1;

        const uint8_t hay_last = _haystack[rel + _needle_len - 1];
        /* mid_len < 1: see MemeImpl_shortForwardSearch -- a 1-byte needle
         * has nothing between first and last either. */
        if ((fold ? MemeImpl_foldAscii(hay_last) : hay_last) == last
            && (mid_len < 1
                || __MemeImpl_windowEquals(_haystack + rel + 1,
                                           _needle + 1, mid_len, fold)))
        {
            return rel;
        }

        /* Next candidate must start strictly before this one. */
        last_start = rel - 1;
    }

    return -1;
}

/* ── sensitivity-dispatching wrappers ────────────────────────────────── */

mmint_t MemeImpl_SearchByBoyerMooreWithSensitivity
(
	const uint8_t* _haystack, mmint_t _haystack_len,
	const uint8_t* _needle, mmint_t _needle_len,
    mmflag_case_sensit_t _cs
)
{
    if ((_haystack == NULL || _needle == NULL))
        return -1;

    /* Record original length semantics before overwriting _needle_len. */
    const int needle_is_cstr     = (_needle_len < 0);
    const int haystack_is_cstr   = (_haystack_len < 0);

    if (needle_is_cstr)
        _needle_len = (mmint_t)strlen((const char*)_needle);
    if ((_haystack_len == 0 || _needle_len == 0))
        return -1;

    /* An explicitly-sized haystack cannot contain a longer needle. */
    if (_haystack_len > 0 && _haystack_len < _needle_len)
        return -1;

    if (_needle_len == 1) {
        return MemeImpl_SearchByViolenceWithSensitivity(
            _haystack, _haystack_len, *_needle, _cs);
    }

    /* Short needle, or too few candidate positions for BM preprocessing to
     * ever pay off: scan with SIMD instead of building the delta tables.
     * Handles both case-sensitive and case-insensitive matching; the latter
     * folds through MemeImpl_foldAscii() so it agrees with the BM path. */
    if (__MemeImpl_shouldUseShortPath(_haystack_len, _needle_len))
    {
        if (haystack_is_cstr)
        {
            /* NUL-terminated haystack.  Case-sensitive matching can only
             * safely use strstr() when the needle is ALSO a NUL-terminated
             * C string; otherwise the explicit length might be shorter than
             * the actual bytes, causing strstr() to read past the intended
             * needle. */
            if (needle_is_cstr && (_cs & MemeFlag_CaseSensitive) != 0)
            {
                const char* hit = strstr((const char*)_haystack,
                                         (const char*)_needle);
                return hit ? (mmint_t)(hit - (const char*)_haystack) : -1;
            }

            const mmint_t hay_len = (mmint_t)strlen((const char*)_haystack);
            if (hay_len < _needle_len)
                return -1;

            return MemeImpl_shortForwardSearch(
                _haystack, hay_len, _needle, _needle_len, _cs);
        }

        return MemeImpl_shortForwardSearch(
            _haystack, _haystack_len, _needle, _needle_len, _cs);
    }

    return MemeImpl_longSearch(
        _haystack, _haystack_len, _needle, _needle_len, _cs, MemeImpl_FindFirst);
}

mmint_t MemeImpl_countMatches(
    const uint8_t* hay, mmint_t n, const uint8_t* pat, mmint_t m,
    mmflag_case_sensit_t cs, int overlapping)
{
    if (!pat || m < 2 || m > n)
        return 0;
    if (!__MemeImpl_shouldUseShortPath(n, m)) {
        const mmint_t result = MemeImpl_longSearch(hay, n, pat, m, cs,
            overlapping ? MemeImpl_CountOverlapping : MemeImpl_CountDisjoint);
        if (result >= 0)
            return result;
        /* Setup failed. Retry from the original start without allocating. */
    }

    mmint_t pos = 0, count = 0;
    while (pos <= n - m) {
        const mmint_t hit = MemeImpl_shortForwardSearch(hay + pos, n - pos, pat, m, cs);
        if (hit < 0)
            break;
        ++count;
        pos += hit + (overlapping ? 1 : m);
    }
    return count;
}

mmint_t MemeImpl_ReverseSearchByBoyerMooreWithSensitivity(
    const uint8_t* _haystack, mmint_t _haystack_len,
    const uint8_t* _needle, mmint_t _needle_len, mmflag_case_sensit_t _cs)
{
    if ((_haystack == NULL || _needle == NULL))
        return -1;

    /* Record original length semantics before overwriting _needle_len. */
    const int needle_is_cstr     = (_needle_len < 0);
    const int haystack_is_cstr   = (_haystack_len < 0);

    if (needle_is_cstr)
        _needle_len = strlen((const char*)_needle);
    if ((_haystack_len == 0 || _needle_len == 0))
        return -1;

    /* An explicitly-sized haystack cannot contain a longer needle. */
    if (_haystack_len > 0 && _haystack_len < _needle_len)
        return -1;

    if (_needle_len == 1) {
         return MemeImpl_ReverseSearchByViolenceWithSensitivity(_haystack, _haystack_len, *_needle, _cs);
     }

    /* Both reverse scans need a bounded haystack. */
    if (haystack_is_cstr) {
        _haystack_len = (mmint_t)strlen((const char*)_haystack);
        if (_haystack_len < _needle_len)
            return -1;
    }
    if (__MemeImpl_shouldUseShortPath(_haystack_len, _needle_len))
        return __MemeImpl_shortReverseSearch(
            _haystack, _haystack_len, _needle, _needle_len, _cs);

    return MemeImpl_longSearch(
        _haystack, _haystack_len, _needle, _needle_len, _cs, MemeImpl_FindLast);
}

mmint_t MemeImpl_SearchByViolenceWithSensitivity(
    const uint8_t* _source, mmint_t _source_len, uint8_t _key,
    mmflag_case_sensit_t _cs)
{
    if (_source_len < 0) {
        /* NUL-terminated path.  Use the CRT strchr instead of a byte loop:
         * the MSVC strchr is SIMD-vectorised, whereas strpbrk is a scalar
         * loop.  Measured on this host over a 64 KiB NUL-terminated buffer
         * with an absent key: strchr 2.4 us, strpbrk 38.7 us, byte loop
         * 183.6 us.  Two strchr calls therefore beat one strpbrk by ~8x.
         *
         * _key == 0 is rejected first because strchr(s, 0) returns a pointer
         * to the terminator rather than NULL, which would turn "not found"
         * into "found at end of string" and change the previous behaviour. */
        const char* p_lo;
        const char* p_hi;

        if (_key == 0)
            return -1;

        if ((_cs & MemeFlag_CaseSensitive) == 0)
        {
            /* ASCII-only case folding through the shared helper
             * (MemeImpl_foldAscii, meme/impl/casefold.h).  Locale-independent:
             * toupper/tolower would follow the CRT locale, and tr_TR folds
             * 'I' to U+0131. */
            const unsigned folded = (unsigned)MemeImpl_foldAscii((uint8_t)_key);

            if (folded >= 0x61u && folded <= 0x7au) {
                p_lo = strchr((const char*)_source, (char)folded);
                p_hi = strchr((const char*)_source, (char)(folded ^ 0x20u));

                if (p_lo == NULL)
                    return p_hi ? (mmint_t)(p_hi - (const char*)_source) : -1;
                if (p_hi == NULL)
                    return (mmint_t)(p_lo - (const char*)_source);
                return (mmint_t)((p_lo < p_hi ? p_lo : p_hi) - (const char*)_source);
            }

            /* Non-ASCII letters -- and every non-letter byte such as digits
             * and punctuation -- only match the raw byte. */
            p_lo = strchr((const char*)_source, (char)_key);
            return p_lo ? (mmint_t)(p_lo - (const char*)_source) : -1;
        }

        p_lo = strchr((const char*)_source, (char)_key);
        return p_lo ? (mmint_t)(p_lo - (const char*)_source) : -1;
    }
    else {
        if ((_cs & MemeFlag_CaseSensitive) == 0)
        {
            /* ASCII-only case folding through the shared helper
             * (MemeImpl_foldAscii, meme/impl/casefold.h).  Locale-independent:
             * toupper/tolower would follow the CRT locale, and tr_TR folds
             * 'I' to U+0131, which is not a neighbouring byte here. */
            const unsigned folded = (unsigned)MemeImpl_foldAscii((uint8_t)_key);

            if (folded >= 0x61u && folded <= 0x7au) {
                return mmsimd_u8_find_dual_val(
                    _source, _source_len,
                    (uint8_t)folded, (uint8_t)(folded ^ 0x20u));
            }

            /* Non-ASCII letters -- and every non-letter byte such as digits
             * and punctuation -- only match the raw byte. */
            return mmsimd_u8_find(_source, _source_len, _key);
        }
        else {
            return mmsimd_u8_find(_source, _source_len, _key);
        }
    }
    return -1;
}

mmint_t MemeImpl_ReverseSearchByViolenceWithSensitivity(
    const uint8_t* _source, mmint_t _source_len, uint8_t _key, mmflag_case_sensit_t _cs)
{
    if (_source_len < 0) {
        /* NUL-terminated reverse search.  strrchr needs no length, so this
         * avoids the strlen pass the old code performed before its scalar
         * tolower loop.  MSVC strrchr is SIMD-vectorised; the loop was not.
         *
         * Reverse search takes the LARGEST matching offset (unlike the forward
         * counterpart, which takes the smallest).
         *
         * _key == 0 is rejected first because strrchr(s, 0) returns a pointer
         * to the terminator rather than NULL, which would report "found at end"
         * instead of "not found". */
        const char* p_lo;
        const char* p_hi;

        if (_key == 0)
            return -1;

        if ((_cs & MemeFlag_CaseSensitive) == 0)
        {
            /* ASCII-only case folding through the shared helper
             * (MemeImpl_foldAscii, meme/impl/casefold.h).  Locale-independent:
             * toupper/tolower would follow the CRT locale, and tr_TR folds
             * 'I' to U+0131. */
            const unsigned folded = (unsigned)MemeImpl_foldAscii((uint8_t)_key);

            if (folded >= 0x61u && folded <= 0x7au) {
                p_lo = strrchr((const char*)_source, (char)folded);
                p_hi = strrchr((const char*)_source, (char)(folded ^ 0x20u));

                if (p_lo == NULL)
                    return p_hi ? (mmint_t)(p_hi - (const char*)_source) : -1;
                if (p_hi == NULL)
                    return (mmint_t)(p_lo - (const char*)_source);
                return (mmint_t)((p_lo > p_hi ? p_lo : p_hi) - (const char*)_source);
            }

            /* Non-ASCII letters -- and every non-letter byte such as digits
             * and punctuation -- only match the raw byte. */
            p_lo = strrchr((const char*)_source, (char)_key);
            return p_lo ? (mmint_t)(p_lo - (const char*)_source) : -1;
        }

        p_lo = strrchr((const char*)_source, (char)_key);
        return p_lo ? (mmint_t)(p_lo - (const char*)_source) : -1;
    }

    /* Fixed-length buffer.  strrchr cannot be used here because the buffer
     * may have no terminator; the bounded SIMD primitive is the right tool.
     * */
    if ((_cs & MemeFlag_CaseSensitive) == 0)
    {
        /* ASCII-only case folding through the shared helper
         * (MemeImpl_foldAscii, meme/impl/casefold.h); locale-independent, so
         * tr_TR does not map 'I' to a different byte. */
        const unsigned folded = (unsigned)MemeImpl_foldAscii((uint8_t)_key);

        if (folded >= 0x61u && folded <= 0x7au) {
            /* Both cases of the key in one reverse SIMD pass. */
            return mmsimd_u8_rfind_dual_val(
                _source, _source_len,
                (uint8_t)folded, (uint8_t)(folded ^ 0x20u));
        }

        /* Non-ASCII letters -- and every non-letter byte such as digits
         * and punctuation -- only match the raw byte. */
        return mmsimd_u8_rfind(_source, _source_len, _key);
    }

    return mmsimd_u8_rfind(_source, _source_len, _key);
}
