
#ifndef MEMEPP_STRING_SPAN_IMPL_HPP_INCLUDED
#define MEMEPP_STRING_SPAN_IMPL_HPP_INCLUDED

#include <meme/string.h>
#include <meme/unsafe/string_view.h>

#include "memepp/string_span_def.hpp"
#include <memepp/string.hpp>
#include <memepp/string_view.hpp>
#include <memepp/errc.hpp>

#include <cstring>
#include <algorithm>

#ifndef MEMEPP__IMPL_INLINE
#	ifdef MEMEPP__IMPL_SEPARATE
#		define MEMEPP__IMPL_INLINE
#	else
#		define MEMEPP__IMPL_INLINE inline
#	endif
#endif

#if !MMOPT__EXCEPTION_DISABLED
#	include <stdexcept>
#endif

namespace memepp {
inline namespace MMPP_NAMESPACE {

// ============================================================
//  constructors
// ============================================================

MEMEPP__IMPL_INLINE string_span::string_span() MEGOPP__NOEXCEPT
	: data_(nullptr), size_(0)
{
}

MEMEPP__IMPL_INLINE string_span::string_span(const char* _utf8) MEGOPP__NOEXCEPT
	: data_(reinterpret_cast<const_pointer>(_utf8))
	, size_(_utf8 ? static_cast<size_type>(std::strlen(_utf8)) : 0)
{
}

MEMEPP__IMPL_INLINE string_span::string_span(const char* _utf8, size_type _count) MEGOPP__NOEXCEPT
	/* A null pointer is the empty string, whatever count says: keeping the
	 * count would leave data_ == NULL with size_ > 0, and later operations
	 * (memcmp, iteration) would read through the null pointer. */
	: data_(reinterpret_cast<const_pointer>(_utf8))
	, size_(_utf8 ? _count : 0)
{
}

MEMEPP__IMPL_INLINE string_span::string_span(const_pointer _utf8) MEGOPP__NOEXCEPT
	: data_(_utf8)
	, size_(_utf8 ? static_cast<size_type>(
		std::strlen(reinterpret_cast<const char*>(_utf8))) : 0)
{
}

MEMEPP__IMPL_INLINE string_span::string_span(const_pointer _utf8, size_type _count) MEGOPP__NOEXCEPT
	: data_(_utf8)
	, size_(_utf8 ? _count : 0)
{
}

#if defined(__cpp_char8_t)
MEMEPP__IMPL_INLINE string_span::string_span(const char8_t* _utf8) MEGOPP__NOEXCEPT
	: data_(reinterpret_cast<const_pointer>(_utf8))
	, size_(_utf8 ? static_cast<size_type>(std::strlen(reinterpret_cast<const char*>(_utf8))) : 0)
{
}

MEMEPP__IMPL_INLINE string_span::string_span(const char8_t* _utf8, size_type _count) MEGOPP__NOEXCEPT
	: data_(reinterpret_cast<const_pointer>(_utf8)), size_(_count)
{
}
#endif

MEMEPP__IMPL_INLINE string_span::string_span(const string& _other) MEGOPP__NOEXCEPT
	: data_(_other.bytes()), size_(_other.size())
{
}

// ============================================================
//  element access
// ============================================================

MEMEPP__IMPL_INLINE string_span::const_reference
string_span::operator[](size_type _pos) const MEGOPP__NOEXCEPT
{
	return data_[_pos];
}

MEMEPP__IMPL_INLINE string_span::const_reference
string_span::at(size_type _pos) const
{
	if (MEGO_SYMBOL__UNLIKELY(_pos < 0 || _pos >= size_)) {
		*errc() = MGEC__RANGE;
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(*errc());
#endif
		static const MemeByte_t s_out_of_range = 0;
		return s_out_of_range;
	}
	*errc() = MGEC__OK;
	return data_[_pos];
}

MEMEPP__IMPL_INLINE string_span::const_reference
string_span::front() const MEGOPP__NOEXCEPT
{
	return data_[0];
}

MEMEPP__IMPL_INLINE string_span::const_reference
string_span::back() const MEGOPP__NOEXCEPT
{
	return data_[size_ - 1];
}

MEMEPP__IMPL_INLINE const char*
string_span::data() const MEGOPP__NOEXCEPT
{
	return reinterpret_cast<const char*>(data_);
}

MEMEPP__IMPL_INLINE string_span::const_pointer
string_span::bytes() const MEGOPP__NOEXCEPT
{
	return data_;
}

// ============================================================
//  capacity
// ============================================================

MEMEPP__IMPL_INLINE string_span::size_type
string_span::size() const MEGOPP__NOEXCEPT
{
	return size_;
}

MEMEPP__IMPL_INLINE size_t
string_span::length() const MEGOPP__NOEXCEPT
{
	return static_cast<size_t>(size_);
}

MEMEPP__IMPL_INLINE bool
string_span::empty() const MEGOPP__NOEXCEPT
{
	return size_ == 0;
}

// ============================================================
//  modifiers
// ============================================================

MEMEPP__IMPL_INLINE void
string_span::remove_prefix(size_type _n) MEGOPP__NOEXCEPT
{
	data_ += _n;
	size_ -= _n;
}

MEMEPP__IMPL_INLINE void
string_span::remove_suffix(size_type _n) MEGOPP__NOEXCEPT
{
	size_ -= _n;
}

MEMEPP__IMPL_INLINE void
string_span::swap(string_span& _other) MEGOPP__NOEXCEPT
{
	std::swap(data_, _other.data_);
	std::swap(size_, _other.size_);
}

// ============================================================
//  private helper
// ============================================================

// ============================================================
//  iterators
// ============================================================

MEMEPP__IMPL_INLINE const_iterator
string_span::begin() const MEGOPP__NOEXCEPT
{
	return const_iterator{ data_ };
}

MEMEPP__IMPL_INLINE const_iterator
string_span::cbegin() const MEGOPP__NOEXCEPT
{
	return const_iterator{ data_ };
}

MEMEPP__IMPL_INLINE const_iterator
string_span::end() const MEGOPP__NOEXCEPT
{
	return const_iterator{ data_ + size_ };
}

MEMEPP__IMPL_INLINE const_iterator
string_span::cend() const MEGOPP__NOEXCEPT
{
	return const_iterator{ data_ + size_ };
}

MEMEPP__IMPL_INLINE const_reverse_iterator
string_span::rbegin() const MEGOPP__NOEXCEPT
{
	return const_reverse_iterator{ data_ + size_ - 1 };
}

MEMEPP__IMPL_INLINE const_reverse_iterator
string_span::crbegin() const MEGOPP__NOEXCEPT
{
	return const_reverse_iterator{ data_ + size_ - 1 };
}

MEMEPP__IMPL_INLINE const_reverse_iterator
string_span::rend() const MEGOPP__NOEXCEPT
{
	return const_reverse_iterator{ data_ - 1 };
}

MEMEPP__IMPL_INLINE const_reverse_iterator
string_span::crend() const MEGOPP__NOEXCEPT
{
	return const_reverse_iterator{ data_ - 1 };
}

MEMEPP__IMPL_INLINE const_rune_iterator
string_span::rune_begin() const MEGOPP__NOEXCEPT
{
	return const_rune_iterator{ bytes(), bytes() + size_ };
}

MEMEPP__IMPL_INLINE const_rune_iterator
string_span::rune_cbegin() const MEGOPP__NOEXCEPT
{
	return const_rune_iterator{ bytes(), bytes() + size_ };
}

MEMEPP__IMPL_INLINE const_rune_iterator
string_span::rune_end() const MEGOPP__NOEXCEPT
{
	return const_rune_iterator{ bytes() + size_, bytes(), bytes() + size_ };
}

MEMEPP__IMPL_INLINE const_rune_iterator
string_span::rune_cend() const MEGOPP__NOEXCEPT
{
	return const_rune_iterator{ bytes() + size_, bytes(), bytes() + size_ };
}

MEMEPP__IMPL_INLINE const_rune_iterator
string_span::to_rune_iterator(size_type _pos) const MEGOPP__NOEXCEPT
{
	if (_pos > size_)  return rune_end();
	if (_pos < 0)      return rune_end();
	return const_rune_iterator{ bytes() + _pos, bytes(), bytes() + size_ };
}

// ============================================================
//  string operations
// ============================================================

MEMEPP__IMPL_INLINE string_span::size_type
string_span::rune_size() const MEGOPP__NOEXCEPT
{
	auto sr = to_string_ref();
	return sr.rune_size();
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::u16char_size() const MEGOPP__NOEXCEPT
{
	auto sr = to_string_ref();
	return sr.u16char_size();
}

MEMEPP__IMPL_INLINE rune
string_span::rune_front() const MEGOPP__NOEXCEPT
{
	auto sr = to_string_ref();
	return sr.rune_front();
}

MEMEPP__IMPL_INLINE rune
string_span::rune_back() const MEGOPP__NOEXCEPT
{
	auto sr = to_string_ref();
	return sr.rune_back();
}

MEMEPP__IMPL_INLINE string_span
string_span::substr(size_type _pos, size_type _count) const MEGOPP__NOEXCEPT
{
	if (_pos > size_)
		_pos = size_;
	if (_count == npos || _count > size_ - _pos)
		_count = size_ - _pos;
	return string_span(data_ + _pos, _count);
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::copy(value_type* _dest, size_type _count, size_type _pos) const
{
	if (_pos < 0 || _pos > size_)
#if !MMOPT__EXCEPTION_DISABLED
		throw std::out_of_range("string_span::copy");
#else
		return 0;
#endif
	size_type rlen = (_count > size_ - _pos) ? size_ - _pos : _count;
	std::memcpy(_dest, data_ + _pos, rlen);
	return rlen;
}

// ============================================================
//  compare
// ============================================================

MEMEPP__IMPL_INLINE int
string_span::compare(string_span _v) const MEGOPP__NOEXCEPT
{
	auto lsr = to_string_ref();
	auto rsr = _v.to_string_ref();
	return MemeString_compare(to_pointer(lsr.native_handle()), to_pointer(rsr.native_handle())); 
}

MEMEPP__IMPL_INLINE int
string_span::compare(size_type _pos1, size_type _count1, string_span _v) const
{
	return substr(_pos1, _count1).compare(_v);
}

MEMEPP__IMPL_INLINE int
string_span::compare(size_type _pos1, size_type _count1, string_span _v,
                     size_type _pos2, size_type _count2) const
{
	return substr(_pos1, _count1).compare(_v.substr(_pos2, _count2));
}

MEMEPP__IMPL_INLINE int
string_span::compare(const char* _s) const
{
	if (_s == NULL) _s = "";
	auto sr = to_string_ref();
	return MemeString_compareByUtf8bytes(
		to_pointer(sr.native_handle()),
		reinterpret_cast<const mmbyte_t*>(_s), -1);
}

MEMEPP__IMPL_INLINE int
string_span::compare(size_type _pos1, size_type _count1, const char* _s) const
{
	if (_s == NULL) _s = "";
	return substr(_pos1, _count1).compare(_s);
}

MEMEPP__IMPL_INLINE int
string_span::compare(size_type _pos1, size_type _count1,
                     const char* _s, size_type _count2) const
{
	/* A null pointer is the empty needle, so its length must be 0.  Passing
	 * (_s == NULL, _count2 > 0) would build a span whose data_ is null but
	 * size_ is non-zero, and the comparison could then reach
	 * memcmp(nullptr, ...). */
	if (_s == NULL) _count2 = 0;
	return substr(_pos1, _count1).compare(string_span(_s, _count2));
}

// ============================================================
//  starts_with / ends_with / contains
// ============================================================

MEMEPP__IMPL_INLINE bool
string_span::starts_with(string_span _v) const MEGOPP__NOEXCEPT
{
	if (_v.size_ > size_) return false;
	auto lsr = to_string_ref();
	auto rsr = _v.to_string_ref();
	return lsr.starts_with(rsr);
}

MEMEPP__IMPL_INLINE bool
string_span::starts_with(char _c) const MEGOPP__NOEXCEPT
{
	return size_ > 0 && static_cast<char>(data_[0]) == _c;
}

MEMEPP__IMPL_INLINE bool
string_span::starts_with(const char* _s) const
{
	if (_s == NULL) return true;
	return to_string_ref().starts_with(_s);
}

MEMEPP__IMPL_INLINE bool
string_span::starts_with(const_pointer _s) const MEGOPP__NOEXCEPT
{
	if (_s == NULL) return true;
	return to_string_ref().starts_with(_s);
}

MEMEPP__IMPL_INLINE bool
string_span::ends_with(string_span _v) const MEGOPP__NOEXCEPT
{
	if (_v.size_ > size_) return false;
	auto lsr = to_string_ref();
	auto rsr = _v.to_string_ref();
	return lsr.ends_with(rsr);
}

MEMEPP__IMPL_INLINE bool
string_span::ends_with(char _c) const MEGOPP__NOEXCEPT
{
	return size_ > 0 && static_cast<char>(data_[size_ - 1]) == _c;
}

MEMEPP__IMPL_INLINE bool
string_span::ends_with(const char* _s) const
{
	if (_s == NULL) return true;
	return to_string_ref().ends_with(_s);
}

MEMEPP__IMPL_INLINE bool
string_span::ends_with(const_pointer _s) const MEGOPP__NOEXCEPT
{
	if (_s == NULL) return true;
	return to_string_ref().ends_with(_s);
}

MEMEPP__IMPL_INLINE bool
string_span::contains(string_span _v) const MEGOPP__NOEXCEPT
{
	return find(_v) != npos;
}

MEMEPP__IMPL_INLINE bool
string_span::contains(char _c) const MEGOPP__NOEXCEPT
{
	return find(_c) != npos;
}

MEMEPP__IMPL_INLINE bool
string_span::contains(const char* _s) const
{
	return find(_s) != npos;
}

MEMEPP__IMPL_INLINE bool
string_span::contains(const_pointer _s) const MEGOPP__NOEXCEPT
{
	return find(_s) != npos;
}

// ============================================================
//  find
// ============================================================

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find(string_span _v, size_type _pos) const MEGOPP__NOEXCEPT
{
	if (_pos < 0) _pos = 0;
	if (_pos > size_) return npos;
	if (_v.size_ == 0) return _pos;
	auto lsr = to_string_ref();
	auto rsr = _v.to_string_ref();
	return lsr.find(rsr, _pos);
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find(char _c, size_type _pos) const MEGOPP__NOEXCEPT
{
	if (_pos < 0) _pos = 0;
	for (size_type i = _pos; i < size_; ++i) {
		if (static_cast<char>(data_[i]) == _c)
			return i;
	}
	return npos;
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find(const char* _s, size_type _pos, size_type _count) const
{
	if (_s == NULL || _count == 0) return (_pos >= 0 && _pos <= size_) ? _pos : npos;
	return to_string_ref().find(_s, _pos, _count);
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find(const char* _s, size_type _pos) const
{
	if (_s == NULL || _s[0] == '\0') return (_pos >= 0 && _pos <= size_) ? _pos : npos;
	return to_string_ref().find(_s, _pos);
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find(const_pointer _s, size_type _pos, size_type _count) const MEGOPP__NOEXCEPT
{
	if (_s == NULL || _count == 0) return (_pos >= 0 && _pos <= size_) ? _pos : npos;
	return to_string_ref().find(_s, _pos, _count);
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find(const_pointer _s, size_type _pos) const MEGOPP__NOEXCEPT
{
	if (_s == NULL || _s[0] == 0) return (_pos >= 0 && _pos <= size_) ? _pos : npos;
	return to_string_ref().find(_s, _pos);
}

// ============================================================
//  rfind
// ============================================================

MEMEPP__IMPL_INLINE string_span::size_type
string_span::rfind(string_span _v, size_type _pos) const MEGOPP__NOEXCEPT
{
	return string_view(data(), size()).rfind(string_view(_v.data(), _v.size()), _pos);
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::rfind(char _c, size_type _pos) const MEGOPP__NOEXCEPT
{
	return string_view(data(), size()).rfind(_c, _pos);
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::rfind(const char* _s, size_type _pos, size_type _count) const
{
	if (_s == NULL || _count == 0) {
		size_type sz = size();
		return (_pos == npos || _pos >= sz) ? sz : _pos;
	}
	return string_view(data(), size()).rfind(_s, _pos, _count);
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::rfind(const char* _s, size_type _pos) const
{
	if (_s == NULL || _s[0] == '\0') {
		size_type sz = size();
		return (_pos == npos || _pos >= sz) ? sz : _pos;
	}
	return string_view(data(), size()).rfind(_s, _pos);
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::rfind(const_pointer _s, size_type _pos, size_type _count) const MEGOPP__NOEXCEPT
{
	if (_s == NULL || _count == 0) {
		size_type sz = size();
		return (_pos == npos || _pos >= sz) ? sz : _pos;
	}
	return string_view(data(), size()).rfind(_s, _pos, _count);
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::rfind(const_pointer _s, size_type _pos) const MEGOPP__NOEXCEPT
{
	if (_s == NULL || _s[0] == 0) {
		size_type sz = size();
		return (_pos == npos || _pos >= sz) ? sz : _pos;
	}
	return string_view(data(), size()).rfind(_s, _pos);
}

// ============================================================
//  find_first_of
// ============================================================

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find_first_of(string_span _v, size_type _pos) const MEGOPP__NOEXCEPT
{
	if (_pos < 0) _pos = 0;
	for (size_type i = _pos; i < size_; ++i) {
		if (_v.find(data_[i]) != npos)
			return i;
	}
	return npos;
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find_first_of(char _c, size_type _pos) const MEGOPP__NOEXCEPT
{
	return find(_c, _pos);
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find_first_of(const char* _s, size_type _pos, size_type _count) const
{
	if (_s == NULL || _count == 0) return npos;
	return find_first_of(string_span(_s, _count), _pos);
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find_first_of(const char* _s, size_type _pos) const
{
	if (_s == NULL || _s[0] == '\0') return npos;
	return find_first_of(string_span(_s), _pos);
}

// ============================================================
//  find_first_not_of
// ============================================================

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find_first_not_of(string_span _v, size_type _pos) const MEGOPP__NOEXCEPT
{
	if (_pos < 0) _pos = 0;
	for (size_type i = _pos; i < size_; ++i) {
		if (_v.find(data_[i]) == npos)
			return i;
	}
	return npos;
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find_first_not_of(char _c, size_type _pos) const MEGOPP__NOEXCEPT
{
	if (_pos < 0) _pos = 0;
	for (size_type i = _pos; i < size_; ++i) {
		if (static_cast<char>(data_[i]) != _c)
			return i;
	}
	return npos;
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find_first_not_of(const char* _s, size_type _pos, size_type _count) const
{
	/* An empty character set excludes nothing, so the first character not
	 * in the set is _pos -- but only while there is a character to inspect.
	 * At _pos == size() the string is exhausted, which is npos. */
	if (_s == NULL || _count == 0) {
		if (_pos < 0) _pos = 0;
		return (_pos < size_) ? _pos : npos;
	}
	return find_first_not_of(string_span(_s, _count), _pos);
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find_first_not_of(const char* _s, size_type _pos) const
{
	if (_s == NULL || _s[0] == '\0') {
		if (_pos < 0) _pos = 0;
		return (_pos < size_) ? _pos : npos;
	}
	return find_first_not_of(string_span(_s), _pos);
}

// ============================================================
//  find_last_of
// ============================================================

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find_last_of(string_span _v, size_type _pos) const MEGOPP__NOEXCEPT
{
	if (_pos == npos || _pos >= size_) _pos = size_ - 1;
	if (_pos < 0 || size_ == 0) return npos;
	for (size_type i = _pos; i >= 0; --i) {
		if (_v.find(data_[i]) != npos)
			return i;
	}
	return npos;
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find_last_of(char _c, size_type _pos) const MEGOPP__NOEXCEPT
{
	return rfind(_c, _pos);
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find_last_of(const char* _s, size_type _pos, size_type _count) const
{
	if (_s == NULL || _count == 0) return npos;
	return find_last_of(string_span(_s, _count), _pos);
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find_last_of(const char* _s, size_type _pos) const
{
	if (_s == NULL || _s[0] == '\0') return npos;
	return find_last_of(string_span(_s), _pos);
}

// ============================================================
//  find_last_not_of
// ============================================================

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find_last_not_of(string_span _v, size_type _pos) const MEGOPP__NOEXCEPT
{
	if (_pos == npos || _pos >= size_) _pos = size_ - 1;
	if (_pos < 0 || size_ == 0) return npos;
	for (size_type i = _pos; i >= 0; --i) {
		if (_v.find(data_[i]) == npos)
			return i;
	}
	return npos;
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find_last_not_of(char _c, size_type _pos) const MEGOPP__NOEXCEPT
{
	if (_pos == npos || _pos >= size_) _pos = size_ - 1;
	if (_pos < 0 || size_ == 0) return npos;
	for (size_type i = _pos; i >= 0; --i) {
		if (static_cast<char>(data_[i]) != _c)
			return i;
	}
	return npos;
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find_last_not_of(const char* _s, size_type _pos, size_type _count) const
{
	/* An empty character set excludes nothing: the last character not in
	 * the set is the last valid position (clamped by _pos). */
	if (_s == NULL || _count == 0) {
		if (_pos == npos || _pos >= size_) _pos = size_ - 1;
		if (_pos < 0 || size_ == 0) return npos;
		return _pos;
	}
	return find_last_not_of(string_span(_s, _count), _pos);
}

MEMEPP__IMPL_INLINE string_span::size_type
string_span::find_last_not_of(const char* _s, size_type _pos) const
{
	if (_s == NULL || _s[0] == '\0') {
		size_type sz = size();
		return (_pos == npos || _pos >= sz) ? sz - 1 : _pos;
	}
	return find_last_not_of(string_span(_s), _pos);
}

// ============================================================
//  conversion
// ============================================================

MEMEPP__IMPL_INLINE string
string_span::to_string() const
{
	return string(data(), size_);
}

MEMEPP__IMPL_INLINE string
string_span::to_shared_storage() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
{
	return string{ data(), size_, string_storage_t::large };
}

MEMEPP__IMPL_INLINE memepp::string_ref
string_span::to_string_ref() const MEGOPP__NOEXCEPT
{
	return memepp::string_ref{ data_, size_ };
}

// ============================================================
//  comparison — string_span vs string_span
// ============================================================

MEMEPP__IMPL_INLINE bool
operator==(const string_span& _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return _lhs.compare(_rhs) == 0;
}

MEMEPP__IMPL_INLINE bool
operator!=(const string_span& _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return _lhs.compare(_rhs) != 0;
}

MEMEPP__IMPL_INLINE bool
operator<(const string_span& _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return _lhs.compare(_rhs) < 0;
}

MEMEPP__IMPL_INLINE bool
operator>(const string_span& _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return _lhs.compare(_rhs) > 0;
}

MEMEPP__IMPL_INLINE bool
operator<=(const string_span& _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return _lhs.compare(_rhs) <= 0;
}

MEMEPP__IMPL_INLINE bool
operator>=(const string_span& _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return _lhs.compare(_rhs) >= 0;
}

// ============================================================
//  comparison — string vs string_span
// ============================================================

MEMEPP__IMPL_INLINE bool
operator==(const string& _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return string_span(_lhs).compare(_rhs) == 0;
}

MEMEPP__IMPL_INLINE bool
operator==(const string_span& _lhs, const string& _rhs) MEGOPP__NOEXCEPT
{
	return _lhs.compare(string_span(_rhs)) == 0;
}

MEMEPP__IMPL_INLINE bool
operator!=(const string& _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs == _rhs);
}

MEMEPP__IMPL_INLINE bool
operator!=(const string_span& _lhs, const string& _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs == _rhs);
}

MEMEPP__IMPL_INLINE bool
operator<(const string& _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return string_span(_lhs).compare(_rhs) < 0;
}

MEMEPP__IMPL_INLINE bool
operator<(const string_span& _lhs, const string& _rhs) MEGOPP__NOEXCEPT
{
	return _lhs.compare(string_span(_rhs)) < 0;
}

MEMEPP__IMPL_INLINE bool
operator>(const string& _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return string_span(_lhs).compare(_rhs) > 0;
}

MEMEPP__IMPL_INLINE bool
operator>(const string_span& _lhs, const string& _rhs) MEGOPP__NOEXCEPT
{
	return _lhs.compare(string_span(_rhs)) > 0;
}

MEMEPP__IMPL_INLINE bool
operator<=(const string& _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs > _rhs);
}

MEMEPP__IMPL_INLINE bool
operator<=(const string_span& _lhs, const string& _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs > _rhs);
}

MEMEPP__IMPL_INLINE bool
operator>=(const string& _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs < _rhs);
}

MEMEPP__IMPL_INLINE bool
operator>=(const string_span& _lhs, const string& _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs < _rhs);
}

// ============================================================
//  comparison — const char* vs string_span
// ============================================================

MEMEPP__IMPL_INLINE bool
operator==(const char* _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return string_span(_lhs).compare(_rhs) == 0;
}

MEMEPP__IMPL_INLINE bool
operator==(const string_span& _lhs, const char* _rhs) MEGOPP__NOEXCEPT
{
	return _lhs.compare(string_span(_rhs)) == 0;
}

MEMEPP__IMPL_INLINE bool
operator!=(const char* _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs == _rhs);
}

MEMEPP__IMPL_INLINE bool
operator!=(const string_span& _lhs, const char* _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs == _rhs);
}

MEMEPP__IMPL_INLINE bool
operator<(const char* _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return string_span(_lhs).compare(_rhs) < 0;
}

MEMEPP__IMPL_INLINE bool
operator<(const string_span& _lhs, const char* _rhs) MEGOPP__NOEXCEPT
{
	return _lhs.compare(string_span(_rhs)) < 0;
}

MEMEPP__IMPL_INLINE bool
operator>(const char* _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return string_span(_lhs).compare(_rhs) > 0;
}

MEMEPP__IMPL_INLINE bool
operator>(const string_span& _lhs, const char* _rhs) MEGOPP__NOEXCEPT
{
	return _lhs.compare(string_span(_rhs)) > 0;
}

MEMEPP__IMPL_INLINE bool
operator<=(const char* _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs > _rhs);
}

MEMEPP__IMPL_INLINE bool
operator<=(const string_span& _lhs, const char* _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs > _rhs);
}

MEMEPP__IMPL_INLINE bool
operator>=(const char* _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs < _rhs);
}

MEMEPP__IMPL_INLINE bool
operator>=(const string_span& _lhs, const char* _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs < _rhs);
}

// ============================================================
//  comparison — const char8_t* vs string_span (C++20 u8"")
// ============================================================

#if defined(__cpp_char8_t)
MEMEPP__IMPL_INLINE bool
operator==(const char8_t* _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return string_span(_lhs).compare(_rhs) == 0;
}

MEMEPP__IMPL_INLINE bool
operator==(const string_span& _lhs, const char8_t* _rhs) MEGOPP__NOEXCEPT
{
	return _lhs.compare(string_span(_rhs)) == 0;
}

MEMEPP__IMPL_INLINE bool
operator!=(const char8_t* _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs == _rhs);
}

MEMEPP__IMPL_INLINE bool
operator!=(const string_span& _lhs, const char8_t* _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs == _rhs);
}

MEMEPP__IMPL_INLINE bool
operator<(const char8_t* _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return string_span(_lhs).compare(_rhs) < 0;
}

MEMEPP__IMPL_INLINE bool
operator<(const string_span& _lhs, const char8_t* _rhs) MEGOPP__NOEXCEPT
{
	return _lhs.compare(string_span(_rhs)) < 0;
}

MEMEPP__IMPL_INLINE bool
operator>(const char8_t* _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return string_span(_lhs).compare(_rhs) > 0;
}

MEMEPP__IMPL_INLINE bool
operator>(const string_span& _lhs, const char8_t* _rhs) MEGOPP__NOEXCEPT
{
	return _lhs.compare(string_span(_rhs)) > 0;
}

MEMEPP__IMPL_INLINE bool
operator<=(const char8_t* _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs > _rhs);
}

MEMEPP__IMPL_INLINE bool
operator<=(const string_span& _lhs, const char8_t* _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs > _rhs);
}

MEMEPP__IMPL_INLINE bool
operator>=(const char8_t* _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs < _rhs);
}

MEMEPP__IMPL_INLINE bool
operator>=(const string_span& _lhs, const char8_t* _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs < _rhs);
}
#endif

// ============================================================
//  comparison — const_pointer vs string_span
// ============================================================

MEMEPP__IMPL_INLINE bool
operator==(string_span::const_pointer _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return string_span(_lhs).compare(_rhs) == 0;
}

MEMEPP__IMPL_INLINE bool
operator==(const string_span& _lhs, string_span::const_pointer _rhs) MEGOPP__NOEXCEPT
{
	return _lhs.compare(string_span(_rhs)) == 0;
}

MEMEPP__IMPL_INLINE bool
operator!=(string_span::const_pointer _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs == _rhs);
}

MEMEPP__IMPL_INLINE bool
operator!=(const string_span& _lhs, string_span::const_pointer _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs == _rhs);
}

MEMEPP__IMPL_INLINE bool
operator<(string_span::const_pointer _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return string_span(_lhs).compare(_rhs) < 0;
}

MEMEPP__IMPL_INLINE bool
operator<(const string_span& _lhs, string_span::const_pointer _rhs) MEGOPP__NOEXCEPT
{
	return _lhs.compare(string_span(_rhs)) < 0;
}

MEMEPP__IMPL_INLINE bool
operator>(string_span::const_pointer _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return string_span(_lhs).compare(_rhs) > 0;
}

MEMEPP__IMPL_INLINE bool
operator>(const string_span& _lhs, string_span::const_pointer _rhs) MEGOPP__NOEXCEPT
{
	return _lhs.compare(string_span(_rhs)) > 0;
}

MEMEPP__IMPL_INLINE bool
operator<=(string_span::const_pointer _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs > _rhs);
}

MEMEPP__IMPL_INLINE bool
operator<=(const string_span& _lhs, string_span::const_pointer _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs > _rhs);
}

MEMEPP__IMPL_INLINE bool
operator>=(string_span::const_pointer _lhs, const string_span& _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs < _rhs);
}

MEMEPP__IMPL_INLINE bool
operator>=(const string_span& _lhs, string_span::const_pointer _rhs) MEGOPP__NOEXCEPT
{
	return !(_lhs < _rhs);
}

} // namespace MMPP_NAMESPACE
};

// ============================================================
//  free functions
// ============================================================

MEMEPP__IMPL_INLINE memepp::string_span mm_span(const char* _str, size_t _len) MEGOPP__NOEXCEPT
{
	return memepp::string_span(_str, static_cast<MemeInteger_t>(_len));
}

MEMEPP__IMPL_INLINE memepp::string_span mm_span(const MemeByte_t* _str, size_t _len) MEGOPP__NOEXCEPT
{
	return memepp::string_span(_str, static_cast<MemeInteger_t>(_len));
}

MEMEPP__IMPL_INLINE memepp::string_span operator""_meme_span(const char* _str, size_t _len) MEGOPP__NOEXCEPT
{
	return memepp::string_span(_str, static_cast<MemeInteger_t>(_len));
}

#endif // !MEMEPP_STRING_SPAN_IMPL_HPP_INCLUDED
