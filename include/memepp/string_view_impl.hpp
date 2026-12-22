
#ifndef MEMEPP_STRING_VIEW_IMPL_HPP_INCLUDED
#define MEMEPP_STRING_VIEW_IMPL_HPP_INCLUDED

#include "meme/string.h"
#include "meme/unsafe/string_view.h"

#include "memepp/string_def.hpp"
#include "memepp/string_view_def.hpp"
#include "memepp/string_builder_def.hpp"
#include <memepp/errc.hpp>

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
	MEMEPP__IMPL_INLINE string_view::string_view() noexcept
	{
		MemeStringStack_init(&data_, MEME_STRING__OBJECT_SIZE);
	}

	MEMEPP__IMPL_INLINE string_view::string_view(mmstr_const_t _other) noexcept
	{
		if (MemeString_isSharedStorageTypes(_other) == 1)
		{
			MemeStringStack_initByOther(&data_, MMSTR__OBJ_SIZE, _other);
		}
		else {
			MemeStringViewUnsafeStack_init(&data_, MMSTR__OBJ_SIZE,
				MemeString_byteData(_other), MemeString_byteSize(_other));
		}
	}

	MEMEPP__IMPL_INLINE string_view::string_view(const MemeStringStack_t& _stack) noexcept
	{
		auto other = to_pointer(_stack);
		if (MemeString_isSharedStorageTypes(other) == 1)
		{
			MemeStringStack_initByOther(&data_, MEME_STRING__OBJECT_SIZE, other);
		}
		else {
			MemeStringViewUnsafeStack_init(&data_, MEME_STRING__OBJECT_SIZE, 
				MemeString_byteData(other), MemeString_byteSize(other));
		}
	}

	MEMEPP__IMPL_INLINE string_view::string_view(const char* _utf8) noexcept
	{
		MemeStringViewUnsafeStack_init(&data_, MEME_STRING__OBJECT_SIZE,
			reinterpret_cast<const uint8_t*>(_utf8), -1);
	}

	MEMEPP__IMPL_INLINE string_view::string_view(const char* _utf8, size_type _size) noexcept
	{
		/* A null pointer is the empty view; a non-zero size would describe
		 * bytes that do not exist. */
		if (_utf8 == NULL) _size = 0;
		MemeStringViewUnsafeStack_init(&data_, MEME_STRING__OBJECT_SIZE, 
			reinterpret_cast<const uint8_t*>(_utf8), _size);
	}
	
	MEMEPP__IMPL_INLINE string_view::string_view(const_pointer _utf8) noexcept
	{
		MemeStringViewUnsafeStack_init(&data_, MEME_STRING__OBJECT_SIZE, _utf8, -1);
	}

	MEMEPP__IMPL_INLINE string_view::string_view(const_pointer _utf8, size_type _size) noexcept
	{
		if (_utf8 == NULL) _size = 0;
		MemeStringViewUnsafeStack_init(&data_, MEME_STRING__OBJECT_SIZE, _utf8, _size);
	}

#if defined(__cpp_char8_t)
	MEMEPP__IMPL_INLINE string_view::string_view(const char8_t* _utf8) noexcept
	{
		MemeStringViewUnsafeStack_init(&data_, MEME_STRING__OBJECT_SIZE,
			reinterpret_cast<const uint8_t*>(_utf8), -1);
	}

	MEMEPP__IMPL_INLINE string_view::string_view(const char8_t* _utf8, size_type _size) noexcept
	{
		MemeStringViewUnsafeStack_init(&data_, MEME_STRING__OBJECT_SIZE,
			reinterpret_cast<const uint8_t*>(_utf8), _size);
	}
#endif

	MEMEPP__IMPL_INLINE string_view::string_view(const string& _other) noexcept
	{
		auto other = to_pointer(_other.native_handle());
		if (MemeString_isSharedStorageTypes(other) == 1)
		{
			MemeStringStack_initByOther(&data_, MEME_STRING__OBJECT_SIZE, other);
		}
		else {
			MemeStringViewUnsafeStack_init(&data_, MEME_STRING__OBJECT_SIZE, _other.bytes(), _other.size());
		}
	}

	MEMEPP__IMPL_INLINE string_view::string_view(string&& _other)
	{
		auto other = to_pointer(_other.native_handle());
		if (MemeString_isSharedStorageTypes(other) == 1)
		{
			MemeStringStack_initByOther(&data_, MMS__OBJECT_SIZE, other);
		}
		else {
			MemeStringStack_init(&data_, MMS__OBJECT_SIZE);
            memepp::string s{ _other.data(), _other.size(), memepp::string_storage_t::large };
            *this = memepp::string_view{ s };
		}
	}

	MEMEPP__IMPL_INLINE string_view::string_view(const string_view& _other) noexcept
	{
		MemeStringViewUnsafeStack_initByOther(
			&data_, MEME_STRING__OBJECT_SIZE, &_other.data_);
	}

	MEMEPP__IMPL_INLINE string_view::string_view(string_view&& _other) noexcept
	{
		MemeStringStack_init(&data_, MEME_STRING__OBJECT_SIZE);
		MemeString_swap(to_pointer(data_), to_pointer(_other.data_));
	}

	MEMEPP__IMPL_INLINE memepp::string_view::~string_view()
	{
		MemeStringStack_unInit(&data_, MEME_STRING__OBJECT_SIZE);
	}
	
	MEMEPP__IMPL_INLINE string_storage_t string_view::storage_type() const noexcept
	{
		return static_cast<string_storage_t>(MemeString_storageType(to_pointer(data_)));
	}

	MEMEPP__IMPL_INLINE string_view string_view::__string_view_from_temp_result(
		const mmstrstk_t& _out) noexcept
	{
		const mmstr_cptr_t raw = to_pointer(_out);
		const MemeString_Storage_t tier = MemeString_storageType(raw);

		/*
		 * view_unsafe: the C layer returned a borrowed slice of the source
		 *              buffer; the new view aliases the same bytes.
		 * large / user: shared node; string_view{ _out } takes its own
		 *               reference count.
		 */
		if (tier != static_cast<MemeString_Storage_t>(MemeString_StorageType_small) &&
			tier != static_cast<MemeString_Storage_t>(MemeString_StorageType_medium))
		{
			return string_view{ _out };
		}

		/*
		 * small / medium: the C layer copied the trimmed bytes into `_out`,
		 * which the caller releases right after this call.  Promote the copy
		 * into a shared large node so the returned view owns its storage.
		 */
		if (MemeString_byteSize(raw) <= 0)
			return string_view{};

		mmstrstk_t shared;
		mgec_t ec = static_cast<mgec_t>(MemeStringStack_initByU8bytesAndType(
			&shared, sizeof(shared),
			MemeString_byteData(raw), MemeString_byteSize(raw),
			static_cast<MemeString_Storage_t>(MemeString_StorageType_large)));
		if (ec)
		{
			*errc() = ec;
			return string_view{};
		}

		string_view result{ shared };
		mmstrstk_uninit(&shared);
		return result;
	}

	MEMEPP__IMPL_INLINE string_view& string_view::operator=(const string& _other)
	{
		auto other = to_pointer(_other.native_handle());
		if (MemeString_isSharedStorageTypes(other) == 1)
		{
			MemeStringStack_assign(&data_, MEME_STRING__OBJECT_SIZE, to_pointer(const_cast<MemeStringStack_t&>(_other.native_handle())));
		}
		else {
			*this = memepp::string_view { _other.bytes(), _other.size() };
		}
		return *this;
	}

	MEMEPP__IMPL_INLINE string_view& string_view::operator=(const string_view& _other)
	{
		MemeStringViewUnsafeStack_assignByOther(&data_, MEME_STRING__OBJECT_SIZE, &_other.data_);
		return *this;
	}

	MEMEPP__IMPL_INLINE string_view& string_view::operator=(string_view&& _other) noexcept
	{
		MemeString_swap(to_pointer(data_), to_pointer(_other.data_));
		return *this;
	}

	MEMEPP__IMPL_INLINE string_builder string_view::operator+(const string& _other) const
	{
		string_builder sb;
		sb += *this;
		sb += _other;
		return sb;
	}

	MEMEPP__IMPL_INLINE string_builder string_view::operator+(const string_view& _other) const
	{
        string_builder sb;
        sb += *this;
        sb += _other;
        return sb;
	}

	MEMEPP__IMPL_INLINE string_builder string_view::operator+(const char* _other) const
	{
        string_builder sb;
        sb += *this;
        sb += _other;
        return sb;
	}

#if defined(__cpp_char8_t)
	MEMEPP__IMPL_INLINE string_builder string_view::operator+(const char8_t* _other) const
	{
        return *this + reinterpret_cast<const char*>(_other);
	}

	MEMEPP__IMPL_INLINE bool operator==(const string_view& _lhs, const char8_t* _rhs)
	{
		return _lhs == reinterpret_cast<const char*>(_rhs);
	}

	MEMEPP__IMPL_INLINE bool operator==(const char8_t* _lhs, const string_view& _rhs)
	{
		return reinterpret_cast<const char*>(_lhs) == _rhs;
	}

	MEMEPP__IMPL_INLINE bool operator!=(const string_view& _lhs, const char8_t* _rhs)
	{
		return !(_lhs == reinterpret_cast<const char*>(_rhs));
	}

	MEMEPP__IMPL_INLINE bool operator!=(const char8_t* _lhs, const string_view& _rhs)
	{
		return !(reinterpret_cast<const char*>(_lhs) == _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator<(const string_view& _lhs, const char8_t* _rhs) noexcept
	{
		return _lhs < reinterpret_cast<const char*>(_rhs);
	}

	MEMEPP__IMPL_INLINE bool operator<(const char8_t* _lhs, const string_view& _rhs) noexcept
	{
		return reinterpret_cast<const char*>(_lhs) < _rhs;
	}

	MEMEPP__IMPL_INLINE bool operator>(const string_view& _lhs, const char8_t* _rhs) noexcept
	{
		return _lhs > reinterpret_cast<const char*>(_rhs);
	}

	MEMEPP__IMPL_INLINE bool operator>(const char8_t* _lhs, const string_view& _rhs) noexcept
	{
		return reinterpret_cast<const char*>(_lhs) > _rhs;
	}

	MEMEPP__IMPL_INLINE bool operator<=(const string_view& _lhs, const char8_t* _rhs) noexcept
	{
		return _lhs <= reinterpret_cast<const char*>(_rhs);
	}

	MEMEPP__IMPL_INLINE bool operator<=(const char8_t* _lhs, const string_view& _rhs) noexcept
	{
		return reinterpret_cast<const char*>(_lhs) <= _rhs;
	}

	MEMEPP__IMPL_INLINE bool operator>=(const string_view& _lhs, const char8_t* _rhs) noexcept
	{
		return _lhs >= reinterpret_cast<const char*>(_rhs);
	}

	MEMEPP__IMPL_INLINE bool operator>=(const char8_t* _lhs, const string_view& _rhs) noexcept
	{
		return reinterpret_cast<const char*>(_lhs) >= _rhs;
	}
#endif

	MEMEPP__IMPL_INLINE string_view::const_reference string_view::at(size_type _pos) const
	{
		auto p = MemeString_at(memepp::to_pointer(data_), _pos);
		if (MEGO_SYMBOL__UNLIKELY(!p)) {
			*errc() = MGEC__RANGE;
#if !MMOPT__EXCEPTION_DISABLED
			throw_errc(*errc());
#endif
			static const MemeByte_t s_out_of_range = 0;
			return s_out_of_range;
		}
		*errc() = MGEC__OK;
		return *p;
	}

	MEMEPP__IMPL_INLINE string_view::const_reference string_view::operator[](size_type _pos) const
	{
		return at(_pos);
	}

	MEMEPP__IMPL_INLINE const char* string_view::data() const noexcept
	{
		return MemeString_cStr(to_pointer(data_));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::size() const noexcept
	{
		return static_cast<size_t>(MemeString_byteSize(to_pointer(data_)));
	}

	MEMEPP__IMPL_INLINE bool string_view::empty() const noexcept
	{
		return MemeString_isNonempty(to_pointer(data_)) == 0;
	}

    MEMEPP__IMPL_INLINE string_view::const_pointer string_view::bytes() const noexcept
    {
        return MemeString_byteData(to_pointer(data_));
    }

	MEMEPP__IMPL_INLINE string_view::size_type string_view::rune_size() const noexcept
	{
        return MemeString_runeSize(to_pointer(data_));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::u16char_size() const noexcept
	{
		return MemeString_u16CharSize(to_pointer(data_));
	}

	MEMEPP__IMPL_INLINE rune string_view::rune_front() const noexcept
	{
        return MemeString_runeFront(to_pointer(data_));
	}
	
	MEMEPP__IMPL_INLINE rune string_view::rune_back() const noexcept
	{
        return MemeString_runeBack(to_pointer(data_));
	}

	MEMEPP__IMPL_INLINE string_view::const_reference string_view::front() const
	{
		auto p = MemeString_front(to_pointer(data_));
		if (MEGO_SYMBOL__UNLIKELY(!p)) {
			*errc() = MGEC__RANGE;
#if !MMOPT__EXCEPTION_DISABLED
			throw_errc(*errc());
#endif
			static const MemeByte_t s_out_of_range = 0;
			return s_out_of_range;
		}
		*errc() = MGEC__OK;
		return *p;
	}

	MEMEPP__IMPL_INLINE string_view::const_reference string_view::back() const
	{
		auto p = MemeString_back(to_pointer(data_));
		if (MEGO_SYMBOL__UNLIKELY(!p)) {
			*errc() = MGEC__RANGE;
#if !MMOPT__EXCEPTION_DISABLED
			throw_errc(*errc());
#endif
			static const MemeByte_t s_out_of_range = 0;
			return s_out_of_range;
		}
		*errc() = MGEC__OK;
		return *p;
	}

	MEMEPP__IMPL_INLINE const_iterator string_view::begin() const noexcept
	{
		return const_iterator{ bytes() };
	}

    MEMEPP__IMPL_INLINE const_iterator string_view::end() const noexcept
    {
        return const_iterator{ bytes() + size() };
    }

    MEMEPP__IMPL_INLINE const_iterator string_view::cbegin() const noexcept
    {
        return const_iterator{ bytes() };
    }

    MEMEPP__IMPL_INLINE const_iterator string_view::cend() const noexcept
    {
        return const_iterator{ bytes() + size() };
    }

	MEMEPP__IMPL_INLINE const_reverse_iterator string_view::rbegin() const noexcept
	{
		return const_reverse_iterator{ bytes() + size() - 1 };
	}

	MEMEPP__IMPL_INLINE const_reverse_iterator string_view::rend() const noexcept
	{
		return const_reverse_iterator{ bytes() - 1 };
	}

	MEMEPP__IMPL_INLINE const_reverse_iterator string_view::crbegin() const noexcept
	{
		return const_reverse_iterator{ bytes() + size() - 1 };
	}

	MEMEPP__IMPL_INLINE const_reverse_iterator string_view::crend() const noexcept
	{
		return const_reverse_iterator{ bytes() - 1 };
	}

	MEMEPP__IMPL_INLINE const_rune_iterator string_view::rune_begin() const noexcept
	{
		return const_rune_iterator{ bytes(), bytes() + size() };
	}

	MEMEPP__IMPL_INLINE const_rune_iterator string_view::rune_cbegin() const noexcept
	{
		return const_rune_iterator{ bytes(), bytes() + size() };
	}

	MEMEPP__IMPL_INLINE const_rune_iterator string_view::rune_end() const noexcept
	{
		return const_rune_iterator{ bytes() + size(), bytes(), bytes() + size() };
	}

	MEMEPP__IMPL_INLINE const_rune_iterator string_view::rune_cend() const noexcept
	{
		return const_rune_iterator{ bytes() + size(), bytes(), bytes() + size() };
	}
	
	MEMEPP__IMPL_INLINE const_rune_iterator string_view::to_rune_iterator(size_type _pos) const noexcept
	{
		if (_pos > size())
			return rune_end();

		if (_pos < 0)
			return rune_end();

		return const_rune_iterator{ bytes() + _pos, bytes(), bytes() + size() };
	}

	MEMEPP__IMPL_INLINE const_rune_iterator string_view::to_rune_iterator(const const_iterator& _it) const noexcept
	{
		return const_rune_iterator{ _it.operator->(), bytes(), bytes() + size() };
	}

	MEMEPP__IMPL_INLINE string string_view::to_string() const
	{
		if (MemeString_storageType(to_pointer(data_)) == MemeString_UnsafeStorageType_view)
			return string { data(), size() };

		mmstrstk_t stack;
		MemeStringStack_initByOther(
			&stack, MMS__OBJECT_SIZE, to_pointer(data_));
		// TO_DO
		return string { reinterpret_cast<MemeStringStack_t&&>(stack) };
	}

	MEMEPP__IMPL_INLINE string string_view::to_large() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
	{
        return storage_type() == string_storage_t::large ?
            to_string() : string{ data(), size(), string_storage_t::large };
	}

	MEMEPP__IMPL_INLINE string string_view::to_large_or_user() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
	{
		auto st = storage_type();
		if (st == string_storage_t::large || st == string_storage_t::user)
			return to_string();
		else
			return string{ data(), size(), string_storage_t::large };
	}

	MEMEPP__IMPL_INLINE string string_view::to_shared_storage() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
	{
		auto st = storage_type();
		if (st == string_storage_t::large || st == string_storage_t::user)
			return to_string();
		else
			return string{ data(), size(), string_storage_t::large };
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::count(const string_view& _str, case_sensit_t _cs) const noexcept
	{
		return MemeString_matchCountWithUtf8bytes(
			to_pointer(data_), 0, _str.bytes(), _str.size(), static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::count(const char* _str, case_sensit_t _cs) const noexcept
	{
		/* A null needle is the empty needle, which occurs zero times. */
		if (_str == NULL)
			return 0;
		return MemeString_matchCountWithUtf8bytes(
			to_pointer(data_), 0, reinterpret_cast<const uint8_t*>(_str), -1, static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::count(const char* _str, size_type _size, case_sensit_t _cs) const noexcept
	{
		if (_str == NULL || _size == 0)
			return 0;
		return MemeString_matchCountWithUtf8bytes(
			to_pointer(data_), 0, reinterpret_cast<const uint8_t*>(_str), _size, static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::count(const_pointer _str, case_sensit_t _cs) const noexcept
	{
		if (_str == NULL)
			return 0;
		return MemeString_matchCountWithUtf8bytes(
			to_pointer(data_), 0, _str, -1, static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::count(const_pointer _str, size_type _size, case_sensit_t _cs) const noexcept
	{
		if (_str == NULL || _size == 0)
			return 0;
		return MemeString_matchCountWithUtf8bytes(
			to_pointer(data_), 0, _str, _size, static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::count(const rune& _rune, case_sensit_t _cs) const noexcept
	{
		return MemeString_matchCountWithUtf8bytes(
			to_pointer(data_), 0, _rune.data(), _rune.size(), static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::find(
		const string_view& _other, size_type _pos) const noexcept
	{
		if (_other.empty())
			return (_pos < 0 || _pos > size()) ? npos : _pos;
		return MemeString_indexOfWithOther(
			to_pointer(native_handle()), _pos, to_pointer(_other.native_handle()), 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
	}

    MEMEPP__IMPL_INLINE string_view::size_type string_view::find(const char* _utf8, size_type _pos) const noexcept
    {
        if (_utf8 == nullptr)
            return npos;
        if (_utf8[0] == '\0')
            return (_pos < 0 || _pos > size()) ? npos : _pos;
        return MemeString_indexOfWithUtf8bytes(
            to_pointer(native_handle()), _pos, reinterpret_cast<const uint8_t*>(_utf8), -1, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    MEMEPP__IMPL_INLINE string_view::size_type string_view::find(
		const char* _utf8, size_type _pos, size_type _size) const noexcept
    {
        if (_utf8 == nullptr)
            return npos;
        if (_size == 0)
            return (_pos < 0 || _pos > size()) ? npos : _pos;
        return MemeString_indexOfWithUtf8bytes(
            to_pointer(native_handle()), _pos, reinterpret_cast<const uint8_t*>(_utf8), _size, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    MEMEPP__IMPL_INLINE string_view::size_type string_view::find(const_pointer _utf8, size_type _pos) const noexcept
    {
        if (_utf8 == nullptr)
            return npos;
        if (_utf8[0] == 0)
            return (_pos < 0 || _pos > size()) ? npos : _pos;
        return MemeString_indexOfWithUtf8bytes(
            to_pointer(native_handle()), _pos, _utf8, -1, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    MEMEPP__IMPL_INLINE string_view::size_type string_view::find(
		const_pointer _utf8, size_type _pos, size_type _size) const noexcept
    {
        if (_utf8 == nullptr)
            return npos;
        if (_size == 0)
            return (_pos < 0 || _pos > size()) ? npos : _pos;
        return MemeString_indexOfWithUtf8bytes(
            to_pointer(native_handle()), _pos, _utf8, _size,
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

	MEMEPP__IMPL_INLINE string_view::size_type string_view::find(char _ch, size_type _pos) const noexcept
	{
        return MemeString_indexOfWithByte(
            to_pointer(native_handle()), _pos, _ch, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
	}
    
	MEMEPP__IMPL_INLINE string_view::size_type string_view::find(const rune& _ch, size_type _pos) const noexcept
	{
        return MemeString_indexOfWithUtf8bytes(
            to_pointer(native_handle()), _pos, _ch.data(), _ch.size(), 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::rfind(const string_view& _other, size_type _pos) const noexcept
	{
		// std::rfind: last match whose START <= pos.
		// limit = min(pos + needle_len, size) ensures the entire needle fits.
		size_type sz = size();
		size_type nlen = _other.size();
		if (nlen > sz) return npos;
		if (nlen == 0) return (_pos == npos || _pos >= sz) ? sz : _pos;
		size_type limit = (_pos == npos || _pos >= sz)
			? sz
			: (std::min)(_pos + nlen, sz);
		return MemeString_lastIndexOfWithUtf8bytes(
			to_pointer(native_handle()), static_cast<mmint_t>(limit),
			reinterpret_cast<const uint8_t*>(_other.data()), static_cast<mmint_t>(nlen),
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::rfind(const char* _utf8, size_type _pos) const noexcept
	{
		size_type sz = size();
		/* A null pointer is the empty needle. */
		if (_utf8 == NULL) return (_pos == npos || _pos >= sz) ? sz : _pos;
		size_type nlen = std::char_traits<char>::length(_utf8);
		if (nlen > sz) return npos;
		if (nlen == 0) return (_pos == npos || _pos >= sz) ? sz : _pos;
		size_type limit = (_pos == npos || _pos >= sz)
			? sz
			: (std::min)(_pos + nlen, sz);
        return MemeString_lastIndexOfWithUtf8bytes(
            to_pointer(native_handle()), static_cast<mmint_t>(limit),
			reinterpret_cast<const uint8_t*>(_utf8), static_cast<mmint_t>(nlen), 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::rfind(const char* _utf8, size_type _pos, size_type _substr_count) const noexcept
	{
		size_type sz = size();
		if (_utf8 == NULL) _substr_count = 0;
		if (_substr_count == 0) return (_pos == npos || _pos >= sz) ? sz : _pos;
		if (_substr_count > sz) return npos;
		size_type limit = (_pos == npos || _pos >= sz)
			? sz
			: (std::min)(_pos + _substr_count, sz);
        return MemeString_lastIndexOfWithUtf8bytes(
            to_pointer(native_handle()), static_cast<mmint_t>(limit),
			reinterpret_cast<const uint8_t*>(_utf8), static_cast<mmint_t>(_substr_count), 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::rfind(const_pointer _utf8, size_type _pos) const noexcept
	{
		size_type sz = size();
		if (_utf8 == NULL) return (_pos == npos || _pos >= sz) ? sz : _pos;
		size_type nlen = std::char_traits<char>::length(reinterpret_cast<const char*>(_utf8));
		if (nlen > sz) return npos;
		if (nlen == 0) return (_pos == npos || _pos >= sz) ? sz : _pos;
		size_type limit = (_pos == npos || _pos >= sz)
			? sz
			: (std::min)(_pos + nlen, sz);
        return MemeString_lastIndexOfWithUtf8bytes(
            to_pointer(native_handle()), static_cast<mmint_t>(limit),
			_utf8, static_cast<mmint_t>(nlen), 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
	}
	
	MEMEPP__IMPL_INLINE string_view::size_type
	string_view::rfind(const_pointer _utf8, size_type _pos, size_type _substr_count) const noexcept
	{
		size_type sz = size();
		/* A null pointer is the empty needle. */
		if (_utf8 == NULL) _substr_count = 0;
		if (_substr_count == 0) return (_pos == npos || _pos >= sz) ? sz : _pos;
		if (_substr_count > sz) return npos;
		size_type limit = (_pos == npos || _pos >= sz)
			? sz
			: (std::min)(_pos + _substr_count, sz);
        return MemeString_lastIndexOfWithUtf8bytes(
            to_pointer(native_handle()), static_cast<mmint_t>(limit),
			_utf8, static_cast<mmint_t>(_substr_count), 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::rfind(char _ch, size_type _pos) const noexcept
	{
		size_type sz = size();
		size_type limit = (_pos == npos || _pos >= sz)
			? sz
			: _pos + 1;
		return MemeString_lastIndexOfWithUtf8bytes(
			to_pointer(native_handle()), static_cast<mmint_t>(limit),
			reinterpret_cast<const uint8_t*>(&_ch), 1,
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::rfind(const rune& _ch, size_type _pos) const noexcept
	{
		size_type sz = size();
		size_type nlen = _ch.size();
		if (nlen > sz) return npos;
		size_type limit = (_pos == npos || _pos >= sz)
			? sz
			: (std::min)(_pos + nlen, sz);
        return MemeString_lastIndexOfWithUtf8bytes(
            to_pointer(native_handle()), static_cast<mmint_t>(limit),
			_ch.data(), static_cast<mmint_t>(nlen), 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::index_of(const string_view& _other, case_sensitivity_t _cs) const noexcept
	{
        return MemeString_indexOfWithOther(
            to_pointer(native_handle()), 0, to_pointer(_other.native_handle()), 
			static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::index_of(
		const string_view& _other, bool _full_match, case_sensitivity_t _cs) const noexcept
	{
        return MemeString_indexOfOther(
            to_pointer(native_handle()), 0, -1, 
			to_pointer(_other.native_handle()), -1, (_full_match ? 1 : 0),
            static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::index_of(const string_view& _other,
		size_type _offset, size_type _limit, bool _full_match, case_sensitivity_t _cs) const noexcept
	{
        return MemeString_indexOfOther(
            to_pointer(native_handle()), _offset, _limit,
            to_pointer(_other.native_handle()), -1, (_full_match ? 1 : 0),
            static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::index_of(
		const char* _utf8, case_sensitivity_t _cs) const noexcept
	{
		/* A null needle is the empty needle, which matches at offset 0. */
		if (_utf8 == NULL) return 0;
		return MemeString_indexOfWithUtf8bytes(
			to_pointer(native_handle()), 0, reinterpret_cast<const uint8_t*>(_utf8), -1, 
			static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::index_of(
		const char* _utf8, bool _full_match, case_sensitivity_t _cs) const noexcept
	{
        if (_utf8 == NULL) return 0;
        return MemeString_indexOfUtf8bytes(
            to_pointer(native_handle()), 0, -1,
            reinterpret_cast<const uint8_t*>(_utf8), -1, (_full_match ? 1 : 0),
            static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::index_of(
		const char* _utf8, size_type _u8len, size_type _offset, bool _full_match, case_sensitivity_t _cs) const noexcept
	{
		/* A null pointer or a zero length is the empty needle. */
		if (_utf8 == NULL || _u8len == 0)
			return (_offset < size()) ? _offset : npos;
		return MemeString_indexOfUtf8bytes(
			to_pointer(native_handle()), _offset, -1,
			reinterpret_cast<const uint8_t*>(_utf8), _u8len, (_full_match ? 1 : 0),
			static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::last_index_of(const string_view& _other,
		case_sensitivity_t _cs) const noexcept
	{
        return MemeString_lastIndexOfOther(
            to_pointer(native_handle()), 0, -1,
            to_pointer(_other.native_handle()), -1, 0,
            static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::last_index_of(const string_view& _other,
		bool _full_match, case_sensitivity_t _cs) const noexcept
	{
		return MemeString_lastIndexOfOther(
			to_pointer(native_handle()), 0, -1,
			to_pointer(_other.native_handle()), -1, (_full_match ? 1 : 0),
			static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::last_index_of(const string_view& _other,
		size_type _offset, size_type _limit, bool _full_match,
		case_sensitivity_t _cs) const noexcept
	{
        return MemeString_lastIndexOfOther(
            to_pointer(native_handle()), _offset, _limit,
            to_pointer(_other.native_handle()), -1, (_full_match ? 1 : 0),
            static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::last_index_of(const char* _utf8, 
		case_sensitivity_t _cs) const noexcept
	{
        /* A null needle is the empty needle: it matches at size(). */
        if (_utf8 == NULL) return size();
        return MemeString_lastIndexOfUtf8bytes(
            to_pointer(native_handle()), 0, -1,
            reinterpret_cast<const uint8_t*>(_utf8), -1, 0,
            static_cast<mmflag_case_sensit_t>(_cs));
	}
	
	MEMEPP__IMPL_INLINE string_view::size_type string_view::last_index_of(const char* _utf8, bool _full_match,
		case_sensitivity_t _cs) const noexcept
	{
        if (_utf8 == NULL) return size();
        return MemeString_lastIndexOfUtf8bytes(
            to_pointer(native_handle()), 0, -1,
            reinterpret_cast<const uint8_t*>(_utf8), -1, (_full_match ? 1 : 0),
            static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string_view::size_type string_view::last_index_of(const char* _utf8, size_type _u8len,
		size_type _offset, size_type _limit, bool _full_match,
		case_sensitivity_t _cs) const noexcept
	{
        /* A null pointer or a zero length is the empty needle. */
        if (_utf8 == NULL || _u8len == 0)
            return (_limit == npos || _limit > size()) ? size() : _limit;
        return MemeString_lastIndexOfUtf8bytes(
            to_pointer(native_handle()), _offset, _limit,
            reinterpret_cast<const uint8_t*>(_utf8), _u8len, (_full_match ? 1 : 0),
            static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE bool string_view::contains(const string_view& _sv) const noexcept
	{
		return find(_sv) != npos;
	}

    MEMEPP__IMPL_INLINE bool string_view::contains(const char* _utf8) const noexcept
    {
        return find(_utf8) != npos;
    }

    MEMEPP__IMPL_INLINE bool string_view::contains(const char* _utf8, size_type _size) const noexcept
    {
        return find(_utf8, 0, _size) != npos;
    }

    MEMEPP__IMPL_INLINE bool string_view::contains(const_pointer _utf8) const noexcept
    {
        return find(_utf8) != npos;
    }

    MEMEPP__IMPL_INLINE bool string_view::contains(const_pointer _utf8, size_type _size) const noexcept
    {
        return find(_utf8, 0, _size) != npos;
    }

	MEMEPP__IMPL_INLINE bool string_view::contains(char _ch) const noexcept
	{
        return find(_ch) != npos;
	}

    MEMEPP__IMPL_INLINE bool string_view::contains(const rune& _ch) const noexcept
    {
        return find(_ch) != npos;
    }

	MEMEPP__IMPL_INLINE bool string_view::starts_with(const string_view& _sv) const noexcept
	{
        return MemeString_startsMatchWithOther(
            to_pointer(native_handle()), to_pointer(_sv.native_handle()), 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    MEMEPP__IMPL_INLINE bool string_view::starts_with(const char* _utf8) const noexcept
    {
        return MemeString_startsMatchWithUtf8bytes(
            to_pointer(native_handle()), 
			reinterpret_cast<const uint8_t*>(_utf8), -1, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    MEMEPP__IMPL_INLINE bool string_view::starts_with(const char* _utf8, size_type _size) const noexcept
    {
        return MemeString_startsMatchWithUtf8bytes(
            to_pointer(native_handle()), 
			reinterpret_cast<const uint8_t*>(_utf8), _size, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    MEMEPP__IMPL_INLINE bool string_view::starts_with(const_pointer _utf8) const noexcept
    {
        return MemeString_startsMatchWithUtf8bytes(
            to_pointer(native_handle()), _utf8, -1, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    MEMEPP__IMPL_INLINE bool string_view::starts_with(const_pointer _utf8, size_type _size) const noexcept
    {
        return MemeString_startsMatchWithUtf8bytes(
            to_pointer(native_handle()), _utf8, _size, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

	MEMEPP__IMPL_INLINE bool string_view::starts_with(const rune& _ch) const noexcept
	{
        return MemeString_startsMatchWithUtf8bytes(
            to_pointer(native_handle()),
            _ch.data(), _ch.size(),
            static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
	}
	
	MEMEPP__IMPL_INLINE bool string_view::ends_with(const string_view& _sv) const noexcept
	{
        return MemeString_endsMatchWithOther(
            to_pointer(native_handle()), to_pointer(_sv.native_handle()), 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    MEMEPP__IMPL_INLINE bool string_view::ends_with(const char* _utf8) const noexcept
    {
        return MemeString_endsMatchWithUtf8bytes(
            to_pointer(native_handle()),
            reinterpret_cast<const uint8_t*>(_utf8), -1, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    MEMEPP__IMPL_INLINE bool string_view::ends_with(const char* _utf8, size_type _size) const noexcept
    {
        return MemeString_endsMatchWithUtf8bytes(
            to_pointer(native_handle()),
            reinterpret_cast<const uint8_t*>(_utf8), _size, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    MEMEPP__IMPL_INLINE bool string_view::ends_with(const_pointer _utf8) const noexcept
    {
        return MemeString_endsMatchWithUtf8bytes(
            to_pointer(native_handle()), _utf8, -1, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    MEMEPP__IMPL_INLINE bool string_view::ends_with(const_pointer _utf8, size_type _size) const noexcept
    {
        return MemeString_endsMatchWithUtf8bytes(
            to_pointer(native_handle()), _utf8, _size, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

	MEMEPP__IMPL_INLINE bool string_view::ends_with(const rune& _ch) const noexcept
	{
        return MemeString_endsMatchWithUtf8bytes(
            to_pointer(native_handle()),
            _ch.data(), _ch.size(),
            static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
	}
	
	MEMEPP__IMPL_INLINE std::tuple<string_view, string_view, bool> string_view::cut(const string_view& _sep) const noexcept
	{
		auto pos = find(_sep);
		if (pos == npos)
			return { *this, string_view{}, false };
		return { substr(0, pos), substr(pos + _sep.size()), true };
	}

	MEMEPP__IMPL_INLINE std::tuple<string_view, string_view, bool> string_view::cut(const char* _sep) const noexcept
	{
		return cut(string_view{ _sep });
	}

	MEMEPP__IMPL_INLINE std::tuple<string_view, bool> string_view::cut_prefix(const string_view& _prefix) const noexcept
	{
		if (starts_with(_prefix))
			return { substr(_prefix.size()), true };
		return { *this, false };
	}

	MEMEPP__IMPL_INLINE std::tuple<string_view, bool> string_view::cut_prefix(const char* _prefix) const noexcept
	{
		return cut_prefix(string_view{ _prefix });
	}

	MEMEPP__IMPL_INLINE std::tuple<string_view, bool> string_view::cut_suffix(const string_view& _suffix) const noexcept
	{
		if (ends_with(_suffix))
			return { substr(0, size() - _suffix.size()), true };
		return { *this, false };
	}

	MEMEPP__IMPL_INLINE std::tuple<string_view, bool> string_view::cut_suffix(const char* _suffix) const noexcept
	{
		return cut_suffix(string_view{ _suffix });
	}

	MEMEPP__IMPL_INLINE string string_view::to_en_upper() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
	{
		mmstrstk_t out;
		mgec_t ec = *errc() = MemeStringStack_toEnUpper_v2(&native_handle(), &out, sizeof(out));
		if (ec)
			mmstrstk_uninit(&out);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(out) };
	}

	MEMEPP__IMPL_INLINE string string_view::to_en_lower() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
	{
		mmstrstk_t out;
		mgec_t ec = *errc() = MemeStringStack_toEnLower_v2(&native_handle(), &out, sizeof(out));
		if (ec)
			mmstrstk_uninit(&out);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(out) };
	}

	/*
	 * The trim_*_space(), trim_if*() and to_valid_utf8() helpers below share
	 * one shape:
	 *
	 *     mmstrstk_t out;
	 *     <C API>(&native_handle(), &out, sizeof(out));
	 *     string_view result = __string_view_from_temp_result(out);
	 *     mmstrstk_uninit(&out);
	 *     return result;
	 *
	 * MemeStringStack_mid_v2() decides what `out` holds:
	 *   1. shared source AND whole range kept -> shared node (refcount);
	 *   2. source impl-type is view            -> borrowed slice of the source;
	 *   3. anything else                       -> fresh copy in small/medium/large.
	 * __string_view_from_temp_result() keeps case 1/2 as-is and promotes a
	 * case-3 small/medium copy into shared large storage, so the returned view
	 * never points into the temporary `out` after it is released.
	 */
	MEMEPP__IMPL_INLINE string_view string_view::to_valid_utf8() const noexcept
	{
		mmstrstk_t out;
		mgec_t ec = *errc() = MemeStringStack_toValidUtf8_v2(&native_handle(), &out, sizeof(out));
		if (ec) {
			return string_view{};
		}

		string_view result = __string_view_from_temp_result(out);
		mmstrstk_uninit(&out);
		return result;
	}

	MEMEPP__IMPL_INLINE bool string_view::is_only_ascii() const noexcept
	{
		int result = 0;
		MemeString_isOnlyAscii(to_pointer(native_handle()), &result);
		return result != 0;
	}

	MEMEPP__IMPL_INLINE string_view string_view::trim_space() const noexcept
	{
		mmstrstk_t out;
		mgec_t ec = *errc() = MemeStringStack_trimSpace_v2(&native_handle(), &out, sizeof(out));
		if (ec) { return string_view{}; }
		string_view result = __string_view_from_temp_result(out);
		mmstrstk_uninit(&out);
		return result;
	}

	MEMEPP__IMPL_INLINE string_view string_view::trim_left_space() const noexcept
	{
		mmstrstk_t out;
		mgec_t ec = *errc() = MemeStringStack_trimLeftSpace_v2(&native_handle(), &out, sizeof(out));
		if (ec) { return string_view{}; }
		string_view result = __string_view_from_temp_result(out);
		mmstrstk_uninit(&out);
		return result;
	}

	MEMEPP__IMPL_INLINE string_view string_view::trim_right_space() const noexcept
	{
		mmstrstk_t out;
		mgec_t ec = *errc() = MemeStringStack_trimRightSpace_v2(&native_handle(), &out, sizeof(out));
		if (ec) { return string_view{}; }
		string_view result = __string_view_from_temp_result(out);
		mmstrstk_uninit(&out);
		return result;
	}

	MEMEPP__IMPL_INLINE string_view string_view::trim_prefix(const string_view& _prefix) const noexcept
	{
		if (starts_with(_prefix))
			return substr(_prefix.size());
		return *this;
	}

	MEMEPP__IMPL_INLINE string_view string_view::trim_suffix(const string_view& _suffix) const noexcept
	{
		if (ends_with(_suffix))
			return substr(0, size() - _suffix.size());
		return *this;
	}

	MEMEPP__IMPL_INLINE string_view string_view::substr(size_type _pos, size_type _count) const noexcept
	{
		// Clamp pos to [0, size()] to avoid OOB pointer arithmetic.
		if (_pos < 0)
			_pos = 0;
		if (_pos > size())
			_pos = size();

		// npos or negative count means "rest of string".
		if (_count < 0)
			_count = size() - _pos;
		else if (_count > size() - _pos)
			_count = size() - _pos;

        return string_view(data() + _pos, _count);
	}

	MEMEPP__IMPL_INLINE string string_view::replace(const string_view& _from, const string_view& _to) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
	{
		mmstrstk_t out;
		mgec_t ec = *errc() = MemeStringStack_replace_v2(&native_handle(), 
			_from.data(), _from.size(), _to.data(), _to.size(), -1, &out, sizeof(out));
		if (ec)
			mmstrstk_uninit(&out);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(out) };
	}

	MEMEPP__IMPL_INLINE string string_view::replace(const string_view& _from, const string_view& _to, size_type _count) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
	{
		mmstrstk_t out;
		mgec_t ec = *errc() = MemeStringStack_replace_v2(&native_handle(), 
			_from.data(), _from.size(), _to.data(), _to.size(), _count, &out, sizeof(out));
		if (ec)
			mmstrstk_uninit(&out);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(out) };
	}

	MEMEPP__IMPL_INLINE string string_view::repeat(size_type _count) const
	{
		return string::repeat(*this, _count);
	}

	MEMEPP__IMPL_INLINE const string_view::native_handle_type& 
		string_view::native_handle() const noexcept
	{
		return data_;
	}

	MEMEPP__IMPL_INLINE bool operator==(const string_view& _lhs, const string_view& _rhs)
	{
		int result = 0;
		MemeString_isEqualWithOther(
			to_pointer(_lhs.native_handle()),
			to_pointer(_rhs.native_handle()), &result);
		return result;
	}

	MEMEPP__IMPL_INLINE bool operator!=(const string_view& _lhs, const string_view& _rhs)
	{
		return !(_lhs == _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator==(const string& _lhs, const string_view& _rhs)
	{
		int result = 0;
		MemeString_isEqualWithOther(
			to_pointer(_lhs.native_handle()),
			to_pointer(_rhs.native_handle()), &result);
		return result;
	}

	MEMEPP__IMPL_INLINE bool operator!=(const string& _lhs, const string_view& _rhs)
	{
		return !(_lhs == _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator==(const string_view& _lhs, const string& _rhs)
	{
		int result = 0;
		MemeString_isEqualWithOther(
			to_pointer(_lhs.native_handle()),
			to_pointer(_rhs.native_handle()), &result);
		return result;
	}

	MEMEPP__IMPL_INLINE bool operator!=(const string_view& _lhs, const string& _rhs)
	{
		return !(_lhs == _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator==(const char* _lhs, const string_view& _rhs)
	{
		int result = 0;
		MemeString_isEqual(
			to_pointer(_rhs.native_handle()), _lhs, -1, &result);
		return result;
	}

	MEMEPP__IMPL_INLINE bool operator!=(const char* _lhs, const string_view& _rhs)
	{
		return !(_lhs == _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator==(const string_view& _lhs, const char* _rhs)
	{
		int result = 0;
		MemeString_isEqual(
			to_pointer(_lhs.native_handle()), _rhs, -1, &result);
		return result;
	}

	MEMEPP__IMPL_INLINE bool operator!=(const string_view& _lhs, const char* _rhs)
	{
		return !(_lhs == _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator==(const rune& _lhs, const string_view& _rhs)
	{
        int result = 0;
		MemeString_isEqual(to_pointer(_rhs.native_handle()),
            reinterpret_cast<const char*>(_lhs.data()), _lhs.size(), &result);
        return result;
	}
	
	MEMEPP__IMPL_INLINE bool operator!=(const rune& _lhs, const string_view& _rhs)
	{
        return !(_lhs == _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator==(const string_view& _lhs, const rune& _rhs)
	{
        int result = 0;
        MemeString_isEqual(to_pointer(_lhs.native_handle()),
            reinterpret_cast<const char*>(_rhs.data()), _rhs.size(), &result);
        return result;
	}
	
	MEMEPP__IMPL_INLINE bool operator!=(const string_view& _lhs, const rune& _rhs)
	{
        return !(_lhs == _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator<(const string_view& _lhs, const string_view& _rhs) noexcept
	{
		return MemeString_compare(
            to_pointer(_lhs.native_handle()),
            to_pointer(_rhs.native_handle())) < 0;
	}
	
	MEMEPP__IMPL_INLINE bool operator>(const string_view& _lhs, const string_view& _rhs) noexcept
	{
        return MemeString_compare(
            to_pointer(_lhs.native_handle()),
            to_pointer(_rhs.native_handle())) > 0;
	}
	
	MEMEPP__IMPL_INLINE bool operator<=(const string_view& _lhs, const string_view& _rhs) noexcept
	{
        return !(_lhs > _rhs);
	}
	
	MEMEPP__IMPL_INLINE bool operator>=(const string_view& _lhs, const string_view& _rhs) noexcept
	{
        return !(_lhs < _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator<(const string_view& _lhs, const string& _rhs) noexcept
	{
        return MemeString_compare(
            to_pointer(_lhs.native_handle()),
            to_pointer(_rhs.native_handle())) < 0;
	}
	
	MEMEPP__IMPL_INLINE bool operator<(const string& _lhs, const string_view& _rhs) noexcept
	{
        return MemeString_compare(
            to_pointer(_lhs.native_handle()),
            to_pointer(_rhs.native_handle())) < 0;
	}

	MEMEPP__IMPL_INLINE bool operator>(const string_view& _lhs, const string& _rhs) noexcept
	{
        return MemeString_compare(
            to_pointer(_lhs.native_handle()),
            to_pointer(_rhs.native_handle())) > 0;
	}

	MEMEPP__IMPL_INLINE bool operator>(const string& _lhs, const string_view& _rhs) noexcept
	{
        return MemeString_compare(
            to_pointer(_lhs.native_handle()),
            to_pointer(_rhs.native_handle())) > 0;
	}

	MEMEPP__IMPL_INLINE bool operator<=(const string_view& _lhs, const string& _rhs) noexcept
	{
        return !(_lhs > _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator<=(const string& _lhs, const string_view& _rhs) noexcept
	{
        return !(_lhs > _rhs);
	}
	
	MEMEPP__IMPL_INLINE bool operator>=(const string_view& _lhs, const string& _rhs) noexcept
	{
        return !(_lhs < _rhs);
	}
	
	MEMEPP__IMPL_INLINE bool operator>=(const string& _lhs, const string_view& _rhs) noexcept
	{
        return !(_lhs < _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator<(const string_view& _lhs, const char* _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(
            to_pointer(_lhs.native_handle()), 
			reinterpret_cast<string_view::const_pointer>(_rhs), -1) < 0;
	}

	MEMEPP__IMPL_INLINE bool operator<(const char* _lhs, const string_view& _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(
            to_pointer(_rhs.native_handle()),
            reinterpret_cast<string_view::const_pointer>(_lhs), -1) > 0;
	}
	
	MEMEPP__IMPL_INLINE bool operator>(const string_view& _lhs, const char* _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(
            to_pointer(_lhs.native_handle()),
            reinterpret_cast<string_view::const_pointer>(_rhs), -1) > 0;
	}

	MEMEPP__IMPL_INLINE bool operator>(const char* _lhs, const string_view& _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(
            to_pointer(_rhs.native_handle()),
            reinterpret_cast<string_view::const_pointer>(_lhs), -1) < 0;
	}
	
	MEMEPP__IMPL_INLINE bool operator<=(const string_view& _lhs, const char* _rhs) noexcept
	{
        return !(_lhs > _rhs);
	}
	
	MEMEPP__IMPL_INLINE bool operator<=(const char* _lhs, const string_view& _rhs) noexcept
	{
        return !(_lhs > _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator>=(const string_view& _lhs, const char* _rhs) noexcept
	{
        return !(_lhs < _rhs);
	}
	
	MEMEPP__IMPL_INLINE bool operator>=(const char* _lhs, const string_view& _rhs) noexcept
	{
        return !(_lhs < _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator<(const string_view& _lhs, string_view::const_pointer _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(to_pointer(_lhs.native_handle()), _rhs, -1) < 0;
	}

	MEMEPP__IMPL_INLINE bool operator<(string_view::const_pointer _lhs, const string_view& _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(to_pointer(_rhs.native_handle()), _lhs, -1) > 0;
	}
	
	MEMEPP__IMPL_INLINE bool operator>(const string_view& _lhs, string_view::const_pointer _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(to_pointer(_lhs.native_handle()), _rhs, -1) > 0;
	}

	MEMEPP__IMPL_INLINE bool operator>(string_view::const_pointer _lhs, const string_view& _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(to_pointer(_rhs.native_handle()), _lhs, -1) < 0;
	}

	MEMEPP__IMPL_INLINE bool operator<=(const string_view& _lhs, string_view::const_pointer _rhs) noexcept
	{
        return !(_lhs > _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator<=(string_view::const_pointer _lhs, const string_view& _rhs) noexcept
	{
        return !(_lhs > _rhs);
	}
	
	MEMEPP__IMPL_INLINE bool operator>=(const string_view& _lhs, string_view::const_pointer _rhs) noexcept
	{
        return !(_lhs < _rhs);
	}
		
	MEMEPP__IMPL_INLINE bool operator>=(string_view::const_pointer _lhs, const string_view& _rhs) noexcept
	{
        return !(_lhs < _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator<(const string_view& _lhs, const rune& _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(
            to_pointer(_lhs.native_handle()),
            reinterpret_cast<string_view::const_pointer>(_rhs.data()), _rhs.size()) < 0;
	}

	MEMEPP__IMPL_INLINE bool operator<(const rune& _lhs, const string_view& _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(
            to_pointer(_rhs.native_handle()),
            reinterpret_cast<string_view::const_pointer>(_lhs.data()), _lhs.size()) > 0;
	}
		
	MEMEPP__IMPL_INLINE bool operator>(const string_view& _lhs, const rune& _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(
            to_pointer(_lhs.native_handle()),
            reinterpret_cast<string_view::const_pointer>(_rhs.data()), _rhs.size()) > 0;
	}

	MEMEPP__IMPL_INLINE bool operator>(const rune& _lhs, const string_view& _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(
            to_pointer(_rhs.native_handle()),
            reinterpret_cast<string_view::const_pointer>(_lhs.data()), _lhs.size()) < 0;
	}
	
	MEMEPP__IMPL_INLINE bool operator<=(const string_view& _lhs, const rune& _rhs) noexcept
	{
        return !(_lhs > _rhs);
	}
	
	MEMEPP__IMPL_INLINE bool operator<=(const rune& _lhs, const string_view& _rhs) noexcept
	{
        return !(_lhs > _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator>=(const string_view& _lhs, const rune& _rhs) noexcept
	{
        return !(_lhs < _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator>=(const rune& _lhs, const string_view& _rhs) noexcept
	{
        return !(_lhs < _rhs);
	}
} // namespace MMPP_NAMESPACE
};

MEMEPP__IMPL_INLINE memepp::string_view mm_view(const char* _str, size_t _len)
{
	return memepp::string_view{ _str, static_cast<MemeInteger_t>(_len) };
}

MEMEPP__IMPL_INLINE memepp::string_view mm_view(const MemeByte_t* _str, size_t _len)
{
	return memepp::string_view{ _str, static_cast<MemeInteger_t>(_len) };
}

MEMEPP__IMPL_INLINE memepp::string_view operator""_meme_sv(const char* _str, size_t _len)
{
	return memepp::string_view{ _str, static_cast<MemeInteger_t>(_len) };
}

#endif // !MEMEPP_STRING_VIEW_IMPL_HPP_INCLUDED
