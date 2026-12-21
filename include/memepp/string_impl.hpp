

#ifndef MEMEPP_STRING_IMPL_HPP_INCLUDED
#define MEMEPP_STRING_IMPL_HPP_INCLUDED

#include "meme/string.h"
#include <memepp/predef/macro_option.hpp>
//#include "memepp/rune_def.hpp"
#include "memepp/string_def.hpp"
#include "memepp/string_view.hpp"
#include "memepp/string_builder.hpp"
#include <memepp/errc.hpp>

#include <string.h>

#include <algorithm>

#include <mego/predef/undef_small_macro.h>

namespace memepp {
inline namespace MMPP_NAMESPACE {

	MEMEPP__IMPL_INLINE string::string() noexcept
	{
		MemeStringStack_init(&data_, MMSTR__OBJ_SIZE);
	}

	MEMEPP__IMPL_INLINE string::string(mmstr_cptr_t _other)
	{
        *errc() = MemeStringStack_initByOther(&data_, MMSTR__OBJ_SIZE, _other);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(*errc());
#endif
	}

	MEMEPP__IMPL_INLINE string::string(native_handle_type&& _other)
	{
		auto other = to_pointer(_other);
		if (MemeString_storageType(other) == MemeString_UnsafeStorageType_view)
		{
			*errc() = MemeStringStack_initByU8bytes(&data_, MMSTR__OBJ_SIZE,
				MemeString_byteData(other), MemeString_byteSize(other));
			MemeStringStack_unInit(&_other, MMSTR__OBJ_SIZE);
#if !MMOPT__EXCEPTION_DISABLED
            throw_errc(*errc());
#endif
		}
		else {
			MemeStringStack_init(&data_, MMSTR__OBJ_SIZE);
			MemeString_swap(to_pointer(data_), other);
			MemeStringStack_unInit(&_other, MMSTR__OBJ_SIZE);
		}
	}

	MEMEPP__IMPL_INLINE string::string(const native_handle_type& _other)
	{
		auto other = to_pointer(_other);
		if (MemeString_storageType(other) == MemeString_UnsafeStorageType_view)
		{
			*errc() = MemeStringStack_initByU8bytes(&data_, MMSTR__OBJ_SIZE,
				MemeString_byteData(other), MemeString_byteSize(other));
		}
		else {
			*errc() = MemeStringStack_initByOther(&data_, MMSTR__OBJ_SIZE, other);
		}
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(*errc());
#endif
	}

	//inline string::string(const string& _other, string_storage_type _suggest)
	//{
	//	MemeStringStack_init_with_type(
	//		&data_, MEME_STRING__OBJECT_SIZE, static_cast<MemeString_Storage_t>(_suggest));
	//}

	MEMEPP__IMPL_INLINE string::string(string && _other) noexcept
	{
		MemeStringStack_init(&data_, MMSTR__OBJ_SIZE);
		MemeString_swap(to_pointer(data_), to_pointer(_other.data_));
	}

	MEMEPP__IMPL_INLINE string::string(const string & _other)
	{
		*errc() = MemeStringStack_initByOther(
			&data_, MMSTR__OBJ_SIZE, to_pointer(_other.data_));
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(*errc());
#endif
	}
    
	MEMEPP__IMPL_INLINE string::string(const char* _utf8)
	{
		*errc() = MemeStringStack_initByU8bytes(&data_, MMSTR__OBJ_SIZE,
			reinterpret_cast<const uint8_t*>(_utf8), -1);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(*errc());
#endif
	}

	MEMEPP__IMPL_INLINE string::string(const char* _utf8, size_type _size)
	{
		*errc() = MemeStringStack_initByU8bytes(&data_, MMSTR__OBJ_SIZE,
			reinterpret_cast<const uint8_t*>(_utf8), _size);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(*errc());
#endif
	}

	MEMEPP__IMPL_INLINE string::string(
		const char* _utf8, size_type _size, string_storage_t _suggest)
	{
		*errc() = MemeStringStack_initByU8bytesAndType(&data_, MMSTR__OBJ_SIZE,
            reinterpret_cast<const uint8_t*>(_utf8), _size, static_cast<mmstr_strg_t>(_suggest));
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(*errc());
#endif
	}

	MEMEPP__IMPL_INLINE string::string(const_pointer _utf8)
	{
		*errc() = MemeStringStack_initByU8bytes(&data_, MMSTR__OBJ_SIZE, _utf8, -1);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(*errc());
#endif
	}

	MEMEPP__IMPL_INLINE string::string(const_pointer _utf8, size_type _size)
	{
		*errc() = MemeStringStack_initByU8bytes(&data_, MMSTR__OBJ_SIZE, _utf8, _size);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(*errc());
#endif
	}

	MEMEPP__IMPL_INLINE string::string(
		const_pointer _utf8, size_type _size, string_storage_t _suggest)
	{
		*errc() = MemeStringStack_initByU8bytesAndType(&data_, MMSTR__OBJ_SIZE,
            _utf8, _size, static_cast<MemeString_Storage_t>(_suggest));
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(*errc());
#endif
	}

#if defined(__cpp_char8_t)
	MEMEPP__IMPL_INLINE string::string(const char8_t* _utf8)
	{
		*errc() = MemeStringStack_initByU8bytes(&data_, MMSTR__OBJ_SIZE,
			reinterpret_cast<const uint8_t*>(_utf8), -1);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(*errc());
#endif
	}

	MEMEPP__IMPL_INLINE string::string(const char8_t* _utf8, size_type _size)
	{
		*errc() = MemeStringStack_initByU8bytes(&data_, MMSTR__OBJ_SIZE,
			reinterpret_cast<const uint8_t*>(_utf8), _size);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(*errc());
#endif
	}

	MEMEPP__IMPL_INLINE string::string(
		const char8_t* _utf8, size_type _size, string_storage_t _suggest)
	{
		*errc() = MemeStringStack_initByU8bytesAndType(&data_, MMSTR__OBJ_SIZE,
			reinterpret_cast<const uint8_t*>(_utf8), _size, static_cast<MemeString_Storage_t>(_suggest));
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(*errc());
#endif
	}
#endif

	MEMEPP__IMPL_INLINE string::string(const uint16_t* _utf16, size_type _size)
	{
        *errc() = MemeStringStack_initByU16bytes(&data_, MMSTR__OBJ_SIZE, _utf16, _size);
#if !MMOPT__EXCEPTION_DISABLED
        throw_errc(*errc());
#endif
	}
	
	MEMEPP__IMPL_INLINE string::string(const uint16_t* _utf16, size_type _size, string_storage_t _suggest)
	{
        *errc() = MemeStringStack_initByU16bytesAndType(&data_, MMSTR__OBJ_SIZE,
            _utf16, _size, static_cast<MemeString_Storage_t>(_suggest));
#if !MMOPT__EXCEPTION_DISABLED
        throw_errc(*errc());
#endif
	}
	
	MEMEPP__IMPL_INLINE string::string(const rune& _ch) MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
	{
		*errc() = MemeStringStack_initByU8bytes(&data_, MMSTR__OBJ_SIZE, _ch.data(), _ch.size());
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(*errc());
#endif
	}


	MEMEPP__IMPL_INLINE string::string(const string_builder& _builder)
	{
		MemeStringStack_init(&data_, MMSTR__OBJ_SIZE);
		*this = _builder.generate();
	}
    
	MEMEPP__IMPL_INLINE string::~string()
	{
		MemeStringStack_unInit(&data_, MMSTR__OBJ_SIZE);
	}

	MEMEPP__IMPL_INLINE string & string::operator=(string && _other) noexcept
	{
		MemeString_swap(to_pointer(data_), to_pointer(_other.data_));
		return *this;
	}

	MEMEPP__IMPL_INLINE string & string::operator=(const string & _other)
	{
		*errc() = MemeStringStack_assign(&data_, MMSTR__OBJ_SIZE, to_pointer(_other.data_));
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(*errc());
#endif
		return *this;
	}

	MEMEPP__IMPL_INLINE string& string::operator=(const string_builder& _builder)
	{
        *this = _builder.generate();
        return *this;
	}

	MEMEPP__IMPL_INLINE string string::operator+(const char* _utf8) const
	{
		if (!_utf8)
			return *this;
		
		return concat(memepp::string_view{ _utf8 });
	}

	MEMEPP__IMPL_INLINE string string::operator+(const string& _other) const
	{
        return concat(_other);
	}

	MEMEPP__IMPL_INLINE string string::operator+(const string_view& _other) const
	{
        return concat(_other);
	}
	
	MEMEPP__IMPL_INLINE string_storage_t string::storage_type() const noexcept
	{
		return static_cast<string_storage_t>(MemeString_storageType(to_pointer(data_)));
	}

	MEMEPP__IMPL_INLINE string::const_reference string::at(size_type _pos) const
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

	MEMEPP__IMPL_INLINE string::const_reference string::operator[](size_type _pos) const
	{
		return at(_pos);
	}

	MEMEPP__IMPL_INLINE const char * string::data() const noexcept
	{
		return MemeString_cStr(to_pointer(data_));
	}

	MEMEPP__IMPL_INLINE const char * string::c_str() const noexcept
	{
		return MemeString_cStr(to_pointer(data_));
	}

	MEMEPP__IMPL_INLINE string::const_pointer string::bytes() const noexcept
	{
		return MemeString_byteData(to_pointer(data_));
	}

	MEMEPP__IMPL_INLINE string::size_type string::size() const noexcept
	{
		return MemeString_byteSize(to_pointer(data_));
	}

	MEMEPP__IMPL_INLINE bool string::empty() const noexcept
	{
		return MemeString_isNonempty(to_pointer(data_)) == 0;
	}

	MEMEPP__IMPL_INLINE string::size_type string::capacity() const noexcept
	{
		return MemeString_availableByteCapacity(to_pointer(data_));
	}

	MEMEPP__IMPL_INLINE string::size_type string::max_size() const noexcept
	{
		return MemeString_maxByteSize(to_pointer(data_));
	}

	MEMEPP__IMPL_INLINE string::size_type string::rune_size() const noexcept
	{
        return MemeString_runeSize(to_pointer(data_));
	}
	
	MEMEPP__IMPL_INLINE string::size_type string::u16char_size() const noexcept
	{
        return MemeString_u16CharSize(to_pointer(data_));
	}

	MEMEPP__IMPL_INLINE rune string::rune_front() const noexcept
	{
        return MemeString_runeFront(to_pointer(data_));
	}
	
	MEMEPP__IMPL_INLINE rune string::rune_back() const noexcept
	{
        return MemeString_runeBack(to_pointer(data_));
	}

	MEMEPP__IMPL_INLINE string::const_reference string::front() const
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

	MEMEPP__IMPL_INLINE string::const_reference string::back() const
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

	MEMEPP__IMPL_INLINE const_iterator string::begin() const noexcept
	{
		return const_iterator(bytes());
	}
	
	MEMEPP__IMPL_INLINE const_iterator string::cbegin() const noexcept
	{
		return const_iterator(bytes());
	}

	MEMEPP__IMPL_INLINE const_iterator string::end() const noexcept
	{
        return const_iterator(bytes() + size());
	}

    MEMEPP__IMPL_INLINE const_iterator string::cend() const noexcept
    {
        return const_iterator(bytes() + size());
    }

	MEMEPP__IMPL_INLINE const_reverse_iterator string::rbegin() const noexcept
	{
        return const_reverse_iterator(bytes() + size() - 1);
	}
	
	MEMEPP__IMPL_INLINE const_reverse_iterator string::crbegin() const noexcept
	{
        return const_reverse_iterator(bytes() + size() - 1);
	}

	MEMEPP__IMPL_INLINE const_reverse_iterator string::rend() const noexcept
	{
        return const_reverse_iterator(bytes() - 1);
	}
	
	MEMEPP__IMPL_INLINE const_reverse_iterator string::crend() const noexcept
	{
        return const_reverse_iterator(bytes() - 1);
	}

	MEMEPP__IMPL_INLINE const_rune_iterator string::rune_begin() const noexcept
	{
		return const_rune_iterator{ bytes(), bytes() + size() };
	}
	
	MEMEPP__IMPL_INLINE const_rune_iterator string::rune_cbegin() const noexcept
	{
		return const_rune_iterator{ bytes(), bytes() + size() };
	}

	MEMEPP__IMPL_INLINE const_rune_iterator string::rune_end() const noexcept
	{
		return const_rune_iterator{ bytes() + size(), bytes(), bytes() + size() };
	}
	
	MEMEPP__IMPL_INLINE const_rune_iterator string::rune_cend() const noexcept
	{
		return const_rune_iterator{ bytes() + size(), bytes(), bytes() + size() };
	}
	
	MEMEPP__IMPL_INLINE const_rune_iterator string::to_rune_iterator(size_type _pos) const noexcept
	{
        if (_pos > size())
            return rune_end();
		
        if (_pos < 0)
            return rune_end();
		
        return const_rune_iterator{ bytes() + _pos, bytes(), bytes() + size() };
	}

	MEMEPP__IMPL_INLINE const_rune_iterator string::to_rune_iterator(const const_iterator& _it) const noexcept
	{
        return const_rune_iterator{ _it.operator->(), bytes(), bytes() + size()};
	}

	MEMEPP__IMPL_INLINE string string::to_large() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
	{
        return storage_type() == string_storage_t::large ?
            *this : string{ data(), size(), string_storage_t::large };
	}

	MEMEPP__IMPL_INLINE string string::to_large_or_user() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
	{
		auto st = storage_type();
		if (st == string_storage_t::large || st == string_storage_t::user)
			return *this;
		else
			return string{ data(), size(), string_storage_t::large };
	}

	MEMEPP__IMPL_INLINE string string::to_shared_storage() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
	{
		auto st = storage_type();
		if (st == string_storage_t::large || st == string_storage_t::user)
			return *this;
		else
			return string{ data(), size(), string_storage_t::large };
	}

	MEMEPP__IMPL_INLINE string string::cheap_copy() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
	{
		return storage_type() == string_storage_t::small ? *this : to_shared_storage();
	}
    
	MEMEPP__IMPL_INLINE void string::swap(string& _other) noexcept
	{
		MemeString_swap(to_pointer(data_), to_pointer(_other.data_));
	}

	MEMEPP__IMPL_INLINE void string::reset()
	{
		*errc() = MemeStringStack_reset(&data_, MMSTR__OBJ_SIZE);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(*errc());
#endif
	}


	MEMEPP__IMPL_INLINE string::size_type string::count(const string_view& _str, case_sensit_t _cs) const noexcept
	{
        return MemeString_matchCountWithUtf8bytes(
            to_pointer(data_), 0, _str.bytes(), _str.size(), static_cast<mmflag_case_sensit_t>(_cs));
	}
	
	MEMEPP__IMPL_INLINE string::size_type string::count(const char* _str, case_sensit_t _cs) const noexcept
	{
        /* A null needle is the empty needle, which occurs zero times. */
        if (_str == NULL)
            return 0;
        return MemeString_matchCountWithUtf8bytes(
            to_pointer(data_), 0, reinterpret_cast<const uint8_t*>(_str), -1, static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string::size_type string::count(const char* _str, size_type _size, case_sensit_t _cs) const noexcept
	{
        if (_str == NULL || _size == 0)
            return 0;
        return MemeString_matchCountWithUtf8bytes(
            to_pointer(data_), 0, reinterpret_cast<const uint8_t*>(_str), _size, static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string::size_type string::count(const_pointer _str, case_sensit_t _cs) const noexcept
	{
        if (_str == NULL)
            return 0;
        return MemeString_matchCountWithUtf8bytes(
            to_pointer(data_), 0, _str, -1, static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string::size_type string::count(const_pointer _str, size_type _size, case_sensit_t _cs) const noexcept
	{
        if (_str == NULL || _size == 0)
            return 0;
        return MemeString_matchCountWithUtf8bytes(
            to_pointer(data_), 0, _str, _size, static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string::size_type string::count(const rune& _rune, case_sensit_t _cs) const noexcept
	{
        return MemeString_matchCountWithUtf8bytes(
            to_pointer(data_), 0, _rune.data(), _rune.size(), static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string::size_type string::find(const string& _other, size_type _pos) const noexcept
	{
		if (_other.empty()) {
			if (_pos < 0)
				return _pos == npos ? npos : 0;
			return (std::min)(_pos, size());
		}
		return MemeString_indexOfWithOther(
			to_pointer(native_handle()), _pos, to_pointer(_other.native_handle()), 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
	}

    MEMEPP__IMPL_INLINE string::size_type string::find(const char* _utf8, size_type _pos) const noexcept
    {
        if (_utf8 == nullptr)
            return npos;
		if (_utf8[0] == 0) {
			if (_pos < 0)
				return _pos == npos ? npos : 0;
			return (std::min)(_pos, size());
		}
        return MemeString_indexOfWithUtf8bytes(
            to_pointer(native_handle()), _pos, reinterpret_cast<const uint8_t*>(_utf8), -1, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    MEMEPP__IMPL_INLINE string::size_type string::find(const char* _utf8, size_type _pos, size_type _count) const noexcept
    {
		if (_count == 0) {
			if (_pos < 0)
				return _pos == npos ? npos : 0;
			return (std::min)(_pos, size());
		}
        return MemeString_indexOfWithUtf8bytes(
            to_pointer(native_handle()), _pos, reinterpret_cast<const uint8_t*>(_utf8), _count, 
			static_cast<mmflag_case_sensit_t>(case_sensitivity_t::all_sensitive));
    }
    
    MEMEPP__IMPL_INLINE string::size_type string::find(const_pointer _utf8, size_type _pos) const noexcept
    {
        if (_utf8 == nullptr)
            return npos;
		if (_utf8[0] == 0) {
			if (_pos < 0)
				return _pos == npos ? npos : 0;
			return (std::min)(_pos, size());
		}
        return MemeString_indexOfWithUtf8bytes(
            to_pointer(native_handle()), _pos, _utf8, -1, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    MEMEPP__IMPL_INLINE string::size_type string::find(const_pointer _utf8, size_type _pos, size_type _count) const noexcept
    {
		if (_count == 0) {
			if (_pos < 0)
				return _pos == npos ? npos : 0;
			return (std::min)(_pos, size());
		}
        return MemeString_indexOfWithUtf8bytes(
            to_pointer(native_handle()), _pos, _utf8, _count, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }
    
	MEMEPP__IMPL_INLINE string::size_type string::find(char _ch, size_type _pos) const noexcept
	{
        return MemeString_indexOfWithByte(
            to_pointer(native_handle()), _pos, _ch, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
	}

    MEMEPP__IMPL_INLINE string::size_type string::find(const rune& _ch, size_type _pos) const noexcept
    {
		if (_ch.empty()) {
			if (_pos < 0)
				return _pos == npos ? npos : 0;
			return (std::min)(_pos, size());
		}
        return MemeString_indexOfWithUtf8bytes(
            to_pointer(native_handle()), _pos, _ch.data(), _ch.size(), 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

	MEMEPP__IMPL_INLINE string::size_type string::rfind(const string& _other, size_type _pos) const noexcept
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
        return MemeString_lastIndexOfOther(
            to_pointer(native_handle()), 
			0, static_cast<mmint_t>(limit),
			to_pointer(_other.native_handle()), -1,
			1,
            static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
	}

	MEMEPP__IMPL_INLINE string::size_type string::rfind(const char* _utf8, size_type _pos) const noexcept
	{
        if (_utf8 == nullptr)
            return npos;
		size_type sz = size();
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

    MEMEPP__IMPL_INLINE string::size_type string::rfind(const char* _utf8, size_type _pos, size_type _count) const noexcept
    {
		size_type sz = size();
		if (_count > sz) return npos;
		if (_count == 0) return (_pos == npos || _pos >= sz) ? sz : _pos;
		size_type limit = (_pos == npos || _pos >= sz)
			? sz
			: (std::min)(_pos + _count, sz);
        return MemeString_lastIndexOfWithUtf8bytes(
            to_pointer(native_handle()), static_cast<mmint_t>(limit),
			reinterpret_cast<const uint8_t*>(_utf8), static_cast<mmint_t>(_count), 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    MEMEPP__IMPL_INLINE string::size_type string::rfind(const_pointer _utf8, size_type _pos) const noexcept
    {
        if (_utf8 == nullptr)
            return npos;
		size_type sz = size();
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

    MEMEPP__IMPL_INLINE string::size_type string::rfind(const_pointer _utf8, size_type _pos, size_type _count) const noexcept
    {
		size_type sz = size();
		if (_count > sz) return npos;
		if (_count == 0) return (_pos == npos || _pos >= sz) ? sz : _pos;
		size_type limit = (_pos == npos || _pos >= sz)
			? sz
			: (std::min)(_pos + _count, sz);
        return MemeString_lastIndexOfWithUtf8bytes(
            to_pointer(native_handle()), static_cast<mmint_t>(limit),
			_utf8, static_cast<mmint_t>(_count), 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

	MEMEPP__IMPL_INLINE string::size_type string::rfind(char _ch, size_type _pos) const noexcept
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
	
    MEMEPP__IMPL_INLINE string::size_type string::rfind(const rune& _ch, size_type _pos) const noexcept
    {
		size_type sz = size();
		size_type nlen = _ch.size();
		if (nlen > sz) return npos;
		if (nlen == 0) return (_pos == npos || _pos >= sz) ? sz : _pos;
		size_type limit = (_pos == npos || _pos >= sz)
			? sz
			: (std::min)(_pos + nlen, sz);
        return MemeString_lastIndexOfWithUtf8bytes(
            to_pointer(native_handle()), static_cast<mmint_t>(limit),
			_ch.data(), static_cast<mmint_t>(nlen), 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

	MEMEPP__IMPL_INLINE string::size_type string::index_of(
		const string& _other, case_sensitivity_t _cs) const noexcept
	{
		return MemeString_indexOfWithOther(
			to_pointer(native_handle()), 0, to_pointer(_other.native_handle()), 
			static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string::size_type string::index_of(
		const string_view& _other, case_sensitivity_t _cs) const noexcept
	{
		return MemeString_indexOfWithOther(
			to_pointer(native_handle()), 0, to_pointer(_other.native_handle()), 
			static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string::size_type string::index_of(
		const string_view& _other, bool _full_match, case_sensitivity_t _cs) const noexcept
	{
		return MemeString_indexOfOther(
			to_pointer(native_handle()), 0, -1,
			to_pointer(_other.native_handle()), -1, (_full_match ? 1 : 0),
			static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string::size_type string::index_of(const string_view& _other,
		size_type _offset, size_type _limit, bool _full_match, case_sensitivity_t _cs) const noexcept
	{
		return MemeString_indexOfOther(
			to_pointer(native_handle()), _offset, _limit,
			to_pointer(_other.native_handle()), -1, (_full_match ? 1 : 0),
			static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string::size_type string::index_of(
		const char* _utf8, case_sensitivity_t _cs) const noexcept
	{
		/* A null needle is the empty needle, which matches at offset 0. */
		if (_utf8 == NULL) return 0;
		return MemeString_indexOfWithUtf8bytes(
			to_pointer(native_handle()), 0, reinterpret_cast<const uint8_t*>(_utf8), -1, 
			static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string::size_type string::index_of(const char* _utf8, bool _full_match,
		case_sensitivity_t _cs) const noexcept
	{
		if (_utf8 == NULL) return 0;
		return MemeString_indexOfUtf8bytes(
			to_pointer(native_handle()), 0, -1,
			reinterpret_cast<const uint8_t*>(_utf8), -1, (_full_match ? 1 : 0),
			static_cast<mmflag_case_sensit_t>(_cs));
	}
	
	MEMEPP__IMPL_INLINE string::size_type string::index_of(
		const char* _utf8, size_type _u8len, size_type _offset, bool _full_match, case_sensitivity_t _cs) const noexcept
	{
		/* A null pointer or a zero length is the empty needle, which
		 * matches at the requested offset. */
		if (_utf8 == NULL || _u8len == 0)
			return (_offset < size()) ? _offset : npos;
		return MemeString_indexOfUtf8bytes(
			to_pointer(native_handle()), _offset, -1,
			reinterpret_cast<const uint8_t*>(_utf8), _u8len, (_full_match ? 1 : 0),
			static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string::size_type string::last_index_of(const string& _other,
		case_sensitivity_t _cs) const noexcept
	{
		return MemeString_lastIndexOfOther(
			to_pointer(native_handle()), 0, -1,
			to_pointer(_other.native_handle()), -1, 0,
			static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string::size_type string::last_index_of(const string& _other,
		size_type _offset, size_type _limit, bool _full_match,
		case_sensitivity_t _cs) const noexcept
	{
        return MemeString_lastIndexOfOther(
            to_pointer(native_handle()), _offset, _limit,
            to_pointer(_other.native_handle()), -1, (_full_match ? 1 : 0),
            static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string::size_type string::last_index_of(const string_view& _other,
		case_sensitivity_t _cs) const noexcept
	{
		return MemeString_lastIndexOfOther(
			to_pointer(native_handle()), 0, -1,
			to_pointer(_other.native_handle()), -1, 0,
			static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string::size_type string::last_index_of(const string_view& _other,
		bool _full_match, case_sensitivity_t _cs) const noexcept
	{
		return MemeString_lastIndexOfOther(
			to_pointer(native_handle()), 0, -1,
			to_pointer(_other.native_handle()), -1, (_full_match ? 1 : 0),
			static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string::size_type string::last_index_of(const string_view& _other,
		size_type _offset, size_type _limit, bool _full_match,
		case_sensitivity_t _cs) const noexcept
	{
		return MemeString_lastIndexOfOther(
			to_pointer(native_handle()), _offset, _limit,
			to_pointer(_other.native_handle()), -1, (_full_match ? 1 : 0),
			static_cast<mmflag_case_sensit_t>(_cs));
	}
	
	MEMEPP__IMPL_INLINE string::size_type string::last_index_of(const char* _utf8, 
		case_sensitivity_t _cs) const noexcept
	{
        /* A null needle is the empty needle: it matches at size(). */
        if (_utf8 == NULL) return size();
        return MemeString_lastIndexOfUtf8bytes(
            to_pointer(native_handle()), 0, -1,
            reinterpret_cast<const uint8_t*>(_utf8), -1, 0,
            static_cast<mmflag_case_sensit_t>(_cs));
	}
	
	MEMEPP__IMPL_INLINE string::size_type string::last_index_of(const char* _utf8, bool _full_match,
		case_sensitivity_t _cs) const noexcept
	{
        if (_utf8 == NULL) return size();
        return MemeString_lastIndexOfUtf8bytes(
            to_pointer(native_handle()), 0, -1,
            reinterpret_cast<const uint8_t*>(_utf8), -1, (_full_match ? 1 : 0),
            static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE string::size_type string::last_index_of(const char* _utf8, size_type _u8len,
		size_type _offset, size_type _limit, bool _full_match,
		case_sensitivity_t _cs) const noexcept
	{
        /* A null pointer or a zero length is the empty needle, which
         * matches at the requested limit. */
        if (_utf8 == NULL || _u8len == 0)
            return (_limit == npos || _limit > size()) ? size() : _limit;
        return MemeString_lastIndexOfUtf8bytes(
            to_pointer(native_handle()), _offset, _limit,
            reinterpret_cast<const uint8_t*>(_utf8), _u8len, (_full_match ? 1 : 0),
            static_cast<mmflag_case_sensit_t>(_cs));
	}

	MEMEPP__IMPL_INLINE bool string::contains(const string_view& _sv) const noexcept
	{
		return find(_sv.data(), 0, _sv.size()) != npos;
	}
    
    MEMEPP__IMPL_INLINE bool string::contains(const char* _utf8) const noexcept
    {
        return find(_utf8) != npos;
    }
    
	MEMEPP__IMPL_INLINE bool string::contains(const char* _utf8, size_type _count) const noexcept
	{
         return find(_utf8, 0, _count) != npos;
	}

    MEMEPP__IMPL_INLINE bool string::contains(const_pointer _utf8) const noexcept
    {
        return find(_utf8) != npos;
    }

	MEMEPP__IMPL_INLINE bool string::contains(const_pointer _utf8, size_type _count) const noexcept
	{
        return find(_utf8, 0, _count) != npos;
	}
    
	MEMEPP__IMPL_INLINE bool string::contains(char _ch) const noexcept
	{
        return find(_ch) != npos;
	}

    MEMEPP__IMPL_INLINE bool string::contains(const rune& _ch) const noexcept
    {
        return find(_ch) != npos;
    }

	MEMEPP__IMPL_INLINE bool string::is_only_ascii() const noexcept
	{
        int result = 0;
		MemeString_isOnlyAscii(to_pointer(native_handle()), &result);
        return result != 0;
	}

	MEMEPP__IMPL_INLINE bool string::starts_with(const string_view& _sv) const noexcept
	{
        return MemeString_startsMatchWithOther(
            to_pointer(native_handle()), to_pointer(_sv.native_handle()), 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
	}

    MEMEPP__IMPL_INLINE bool string::starts_with(const char* _utf8) const noexcept
    {
        return starts_with(_utf8, -1);
    }

    MEMEPP__IMPL_INLINE bool string::starts_with(const char* _utf8, size_type _count) const noexcept
    {
        return MemeString_startsMatchWithUtf8bytes(
            to_pointer(native_handle()), reinterpret_cast<const uint8_t*>(_utf8), _count, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    MEMEPP__IMPL_INLINE bool string::starts_with(const_pointer _utf8) const noexcept
    {
        return starts_with(_utf8, -1);
    }

    MEMEPP__IMPL_INLINE bool string::starts_with(const_pointer _utf8, size_type _count) const noexcept
    {
        return MemeString_startsMatchWithUtf8bytes(
            to_pointer(native_handle()), _utf8, _count, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    //MEMEPP__IMPL_INLINE bool string::starts_with(char _ch) const noexcept
    //{
    //    return MemeString_startsMatchWithByte(
    //        to_pointer(native_handle()), _ch, case_sensitivity_t::all_sensitive);
    //}

    MEMEPP__IMPL_INLINE bool string::starts_with(const rune& _ch) const noexcept
    {
        return MemeString_startsMatchWithUtf8bytes(
            to_pointer(native_handle()), _ch.data(), _ch.size(), 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

	MEMEPP__IMPL_INLINE bool string::ends_with(const string_view& _sv) const noexcept
	{
        return MemeString_endsMatchWithOther(
            to_pointer(native_handle()), to_pointer(_sv.native_handle()), 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    MEMEPP__IMPL_INLINE bool string::ends_with(const char* _utf8) const noexcept
    {
        return ends_with(_utf8, -1);
    }

    MEMEPP__IMPL_INLINE bool string::ends_with(const char* _utf8, size_type _count) const noexcept
    {
        return MemeString_endsMatchWithUtf8bytes(
            to_pointer(native_handle()), reinterpret_cast<const uint8_t*>(_utf8), _count, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    MEMEPP__IMPL_INLINE bool string::ends_with(const_pointer _utf8) const noexcept
    {
        return ends_with(_utf8, -1);
    }

    MEMEPP__IMPL_INLINE bool string::ends_with(const_pointer _utf8, size_type _count) const noexcept
    {
        return MemeString_endsMatchWithUtf8bytes(
            to_pointer(native_handle()), _utf8, _count, 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }

    //MEMEPP__IMPL_INLINE bool string::ends_with(char _ch) const noexcept
    //{
    //    return MemeString_endsMatchWithByte(
    //        to_pointer(native_handle()), _ch, case_sensitivity_t::all_sensitive);
    //}

    MEMEPP__IMPL_INLINE bool string::ends_with(const rune& _ch) const noexcept
    {
        return MemeString_endsMatchWithUtf8bytes(
            to_pointer(native_handle()), _ch.data(), _ch.size(), 
			static_cast<mmflag_case_sensit_t>(case_sensit_t::all_sensitive));
    }
    
	MEMEPP__IMPL_INLINE std::tuple<string_view, string_view, bool> string::cut(const string_view& _sep) const noexcept
	{
		return string_view{ *this }.cut(_sep);
	}

	MEMEPP__IMPL_INLINE std::tuple<string_view, string_view, bool> string::cut(const char* _sep) const noexcept
	{
		return string_view{ *this }.cut(string_view{ _sep });
	}

	MEMEPP__IMPL_INLINE std::tuple<string_view, bool> string::cut_prefix(const string_view& _prefix) const noexcept
	{
		return string_view{ *this }.cut_prefix(_prefix);
	}

	MEMEPP__IMPL_INLINE std::tuple<string_view, bool> string::cut_prefix(const char* _prefix) const noexcept
	{
		return string_view{ *this }.cut_prefix(string_view{ _prefix });
	}

	MEMEPP__IMPL_INLINE std::tuple<string_view, bool> string::cut_suffix(const string_view& _suffix) const noexcept
	{
		return string_view{ *this }.cut_suffix(_suffix);
	}

	MEMEPP__IMPL_INLINE std::tuple<string_view, bool> string::cut_suffix(const char* _suffix) const noexcept
	{
		return string_view{ *this }.cut_suffix(string_view{ _suffix });
	}

	MEMEPP__IMPL_INLINE int string::compare(const string& _other) const noexcept
	{
		return MemeString_compare(to_pointer(data_), to_pointer(_other.data_));
	}

    MEMEPP__IMPL_INLINE string string::left (size_type _count) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
    {
        return substr(0, _count);
    }

    MEMEPP__IMPL_INLINE string string::right(size_type _count) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
    {
		if (MG_SYM__UNLIKELY(_count < 0))
			return *this;

        return substr(size() - _count, _count);
    }
    
    MEMEPP__IMPL_INLINE string string::trim_space() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
    {
		mmstrstk_t out;
		mgec_t ec = *errc() = MemeStringStack_trimSpace_v2(&native_handle(), &out, sizeof(out));
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(out) };
    }

    MEMEPP__IMPL_INLINE string string::trim_left_space() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
    {
		mmstrstk_t out;
		mgec_t ec = *errc() = MemeStringStack_trimLeftSpace_v2(&native_handle(), &out, sizeof(out));
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(out) };
    }

    MEMEPP__IMPL_INLINE string string::trim_right_space() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
    {
		mmstrstk_t out;
		mgec_t ec = *errc() = MemeStringStack_trimRightSpace_v2(&native_handle(), &out, sizeof(out));
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(out) };
    }

    MEMEPP__IMPL_INLINE string string::trim_prefix(const string_view& _prefix) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
    {
		mmstrstk_t out;
		mgec_t ec = *errc() = MemeStringStack_trimPrefix(
			&native_handle(), _prefix.data(), _prefix.size(), &out, sizeof(out));
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(out) };
    }

    MEMEPP__IMPL_INLINE string string::trim_suffix(const string_view& _suffix) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
    {
		mmstrstk_t out;
		mgec_t ec = *errc() = MemeStringStack_trimSuffix(
			&native_handle(), _suffix.data(), _suffix.size(), &out, sizeof(out));
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(out) };
    }

	MEMEPP__IMPL_INLINE string string::substr(size_type _pos, size_type _count) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
	{
		mmstrstk_t out;
		mgec_t ec = *errc() = MemeStringStack_mid_v2(
			&native_handle(), _pos, _count, &out, sizeof(out));
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(out) };
	}

	MEMEPP__IMPL_INLINE string string::concat(const string& _other) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
	{
		mmstrstk_t out;
		mgec_t ec = *errc() = MemeStringStack_concat_v2(
			&native_handle(), &(_other.native_handle()), &out, sizeof(out));
		if (ec)
			mmstrstk_uninit(&out);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(out) };
	}

	MEMEPP__IMPL_INLINE string string::concat(const string_view& _other) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
	{
		mmstrstk_t out;
		mgec_t ec = *errc() = MemeStringStack_concat_v2(
			&native_handle(), &(_other.native_handle()), &out, sizeof(out));
		if (ec)
			mmstrstk_uninit(&out);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(out) };
	}

	MEMEPP__IMPL_INLINE string string::replace(const string_view& _from, const string_view& _to) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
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

	MEMEPP__IMPL_INLINE string string::replace(const string_view& _from, const string_view& _to, size_type _count) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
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

	MEMEPP__IMPL_INLINE string string::repeat(size_type _count) const
	{
		return repeat(*this, _count);
	}

	MEMEPP__IMPL_INLINE string string::to_en_upper() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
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

	MEMEPP__IMPL_INLINE string string::to_en_lower() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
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

	MEMEPP__IMPL_INLINE string string::to_valid_utf8() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
	{
		mmstrstk_t out;
		mgec_t ec = *errc() = MemeStringStack_toValidUtf8_v2(&native_handle(), &out, sizeof(out));
		// if (ec)
		// 	mmstrstk_uninit(&out);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(out) };
	}

	MEMEPP__IMPL_INLINE string string::reverse() const
	{
		mmstrstk_t out;
		mgec_t ec = *errc() = MemeStringStack_reverse(&native_handle(), &out, sizeof(out));
		if (ec)
			mmstrstk_uninit(&out);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(out) };
	}

	MEMEPP__IMPL_INLINE const string::native_handle_type & string::native_handle() const noexcept
	{
		return data_;
	}

	MEMEPP__IMPL_INLINE string string::repeat(const string_view& _str, size_type _count)
	{
		mmstrstk_t stk;
		mgec_t ec = *errc() = MemeStringStack_getRepeat_v2(
			&stk, MMSTR__OBJ_SIZE, _count, _str.data(), _str.size());
		if (ec)
			mmstrstk_uninit(&stk);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(stk) };
	}

	MEMEPP__IMPL_INLINE bool operator==(const string& _lhs, const string& _rhs) noexcept
	{
		int result = 0;
		MemeString_isEqualWithOther(
			to_pointer(_lhs.native_handle()),
			to_pointer(_rhs.native_handle()), &result);
		return result;
	}

	MEMEPP__IMPL_INLINE bool operator==(const char* _lhs, const string& _rhs) noexcept
	{
		int result = 0;
		MemeString_isEqual(
			to_pointer(_rhs.native_handle()), _lhs, -1, &result);
		return result;
	}

	MEMEPP__IMPL_INLINE bool operator==(const string& _lhs, const char* _rhs) noexcept
	{
		int result = 0;
		MemeString_isEqual(
			to_pointer(_lhs.native_handle()), _rhs, -1, &result);
		return result;
	}
	
	MEMEPP__IMPL_INLINE bool operator==(const string& _lhs, string::const_pointer _rhs) noexcept
	{
        int result = 0;
        MemeString_isEqual(
            to_pointer(_lhs.native_handle()), reinterpret_cast<const char*>(_rhs), -1, &result);
        return result;
	}

	MEMEPP__IMPL_INLINE bool operator==(string::const_pointer _lhs, const string& _rhs) noexcept
	{
        int result = 0;
        MemeString_isEqual(
            to_pointer(_rhs.native_handle()), reinterpret_cast<const char*>(_lhs), -1, &result);
        return result;
	}

	MEMEPP__IMPL_INLINE bool operator==(const string& _lhs, const rune& _rhs) noexcept
	{
		int result = 0;
		MemeString_isEqual(to_pointer(_lhs.native_handle()), 
			reinterpret_cast<const char*>(_rhs.data()), _rhs.size(), &result);
        return result;
	}
	
	MEMEPP__IMPL_INLINE bool operator==(const rune& _lhs, const string& _rhs) noexcept
	{
		int result = 0;
		MemeString_isEqual(to_pointer(_rhs.native_handle()),
            reinterpret_cast<const char*>(_lhs.data()), _lhs.size(), &result);
        return result;
	}

	MEMEPP__IMPL_INLINE bool operator!=(const string& _lhs, const string& _rhs) noexcept
	{
		return !(_lhs == _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator!=(const char* _lhs, const string& _rhs) noexcept
	{
		return !(_lhs == _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator!=(const string& _lhs, const char* _rhs) noexcept
	{
		return !(_lhs == _rhs);
	}
    
    MEMEPP__IMPL_INLINE bool operator!=(const string& _lhs, string::const_pointer _rhs) noexcept
    {
        return !(_lhs == _rhs);
    }

    MEMEPP__IMPL_INLINE bool operator!=(string::const_pointer _lhs, const string& _rhs) noexcept
    {
        return !(_lhs == _rhs);
    }

    MEMEPP__IMPL_INLINE bool operator!=(const string& _lhs, const rune& _rhs) noexcept
    {
        return !(_lhs == _rhs);
    }

    MEMEPP__IMPL_INLINE bool operator!=(const rune& _lhs, const string& _rhs) noexcept
    {
        return !(_lhs == _rhs);
    }
	
	MEMEPP__IMPL_INLINE bool operator<(const string& _lhs, const string& _rhs) noexcept
	{
		return MemeString_compare(
            to_pointer(_lhs.native_handle()), to_pointer(_rhs.native_handle())) < 0;
	}
	
	MEMEPP__IMPL_INLINE bool operator>(const string& _lhs, const string& _rhs) noexcept
	{
        return MemeString_compare(
            to_pointer(_lhs.native_handle()), to_pointer(_rhs.native_handle())) > 0;
	}
	
	MEMEPP__IMPL_INLINE bool operator<=(const string& _lhs, const string& _rhs) noexcept
	{
        return !(_lhs > _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator>=(const string& _lhs, const string& _rhs) noexcept
	{
        return !(_lhs < _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator<(const string& _lhs, const char* _rhs) noexcept
	{
        /* A null pointer is the empty string, so it compares as "". */
        if (_rhs == NULL) _rhs = "";
        return MemeString_compareByUtf8bytes(
            to_pointer(_lhs.native_handle()), 
			reinterpret_cast<string::const_pointer>(_rhs), -1) < 0;
	}
	
	MEMEPP__IMPL_INLINE bool operator<(const char* _lhs, const string& _rhs) noexcept
	{
        if (_lhs == NULL) _lhs = "";
        return MemeString_compareByUtf8bytes(
			to_pointer(_rhs.native_handle()), 
			reinterpret_cast<string::const_pointer>(_lhs), -1) > 0;
	}
	
	MEMEPP__IMPL_INLINE bool operator>(const string& _lhs, const char* _rhs) noexcept
	{
        if (_rhs == NULL) _rhs = "";
        return MemeString_compareByUtf8bytes(
            to_pointer(_lhs.native_handle()),
            reinterpret_cast<string::const_pointer>(_rhs), -1) > 0;
	}
	
	MEMEPP__IMPL_INLINE bool operator>(const char* _lhs, const string& _rhs) noexcept
	{
        if (_lhs == NULL) _lhs = "";
        return MemeString_compareByUtf8bytes(
            to_pointer(_rhs.native_handle()),
            reinterpret_cast<string::const_pointer>(_lhs), -1) < 0;
	}
	
	MEMEPP__IMPL_INLINE bool operator<=(const string& _lhs, const char* _rhs) noexcept
	{
        return !(_lhs > _rhs);
	}
	
	MEMEPP__IMPL_INLINE bool operator<=(const char* _lhs, const string& _rhs) noexcept
	{
		return !(_lhs > _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator>=(const string& _lhs, const char* _rhs) noexcept
	{
        return !(_lhs < _rhs);
	}
	
	MEMEPP__IMPL_INLINE bool operator>=(const char* _lhs, const string& _rhs) noexcept
	{
        return !(_lhs < _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator<(const string& _lhs, string::const_pointer _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(
            to_pointer(_lhs.native_handle()), _rhs, -1) < 0;
	}

	MEMEPP__IMPL_INLINE bool operator<(string::const_pointer _lhs, const string& _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(
            to_pointer(_rhs.native_handle()), _lhs, -1) > 0;
	}

	MEMEPP__IMPL_INLINE bool operator>(const string& _lhs, string::const_pointer _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(
            to_pointer(_lhs.native_handle()), _rhs, -1) > 0;
	}
	
	MEMEPP__IMPL_INLINE bool operator>(string::const_pointer _lhs, const string& _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(
            to_pointer(_rhs.native_handle()), _lhs, -1) < 0;
	}

	MEMEPP__IMPL_INLINE bool operator<=(const string& _lhs, string::const_pointer _rhs) noexcept
	{
        return !(_lhs > _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator<=(string::const_pointer _lhs, const string& _rhs) noexcept
	{
        return !(_lhs > _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator>=(const string& _lhs, string::const_pointer _rhs) noexcept
	{
        return !(_lhs < _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator>=(string::const_pointer _lhs, const string& _rhs) noexcept
	{
        return !(_lhs < _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator<(const string& _lhs, const rune& _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(to_pointer(_lhs.native_handle()), 
            reinterpret_cast<string::const_pointer>(_rhs.data()), _rhs.size()) < 0;
	}
	
	MEMEPP__IMPL_INLINE bool operator<(const rune& _lhs, const string& _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(to_pointer(_rhs.native_handle()),
            reinterpret_cast<string::const_pointer>(_lhs.data()), _lhs.size()) > 0;
	}
	
	MEMEPP__IMPL_INLINE bool operator>(const string& _lhs, const rune& _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(to_pointer(_lhs.native_handle()),
            reinterpret_cast<string::const_pointer>(_rhs.data()), _rhs.size()) > 0;
	}

	MEMEPP__IMPL_INLINE bool operator>(const rune& _lhs, const string& _rhs) noexcept
	{
        return MemeString_compareByUtf8bytes(to_pointer(_rhs.native_handle()),
            reinterpret_cast<string::const_pointer>(_lhs.data()), _lhs.size()) < 0;
	}

	MEMEPP__IMPL_INLINE bool operator<=(const string& _lhs, const rune& _rhs) noexcept
	{
        return !(_lhs > _rhs);
	}
	
	MEMEPP__IMPL_INLINE bool operator<=(const rune& _lhs, const string& _rhs) noexcept
	{
        return !(_lhs > _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator>=(const string& _lhs, const rune& _rhs) noexcept
	{
        return !(_lhs < _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator>=(const rune& _lhs, const string& _rhs) noexcept
	{
        return !(_lhs < _rhs);
	}

#if defined(__cpp_char8_t)
	MEMEPP__IMPL_INLINE bool operator==(const string& _lhs, const char8_t* _rhs) noexcept
	{
		return _lhs == reinterpret_cast<const char*>(_rhs);
	}

	MEMEPP__IMPL_INLINE bool operator==(const char8_t* _lhs, const string& _rhs) noexcept
	{
		return reinterpret_cast<const char*>(_lhs) == _rhs;
	}

	MEMEPP__IMPL_INLINE bool operator!=(const string& _lhs, const char8_t* _rhs) noexcept
	{
		return !(_lhs == reinterpret_cast<const char*>(_rhs));
	}

	MEMEPP__IMPL_INLINE bool operator!=(const char8_t* _lhs, const string& _rhs) noexcept
	{
		return !(reinterpret_cast<const char*>(_lhs) == _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator<(const string& _lhs, const char8_t* _rhs) noexcept
	{
		return _lhs < reinterpret_cast<const char*>(_rhs);
	}

	MEMEPP__IMPL_INLINE bool operator<(const char8_t* _lhs, const string& _rhs) noexcept
	{
		return reinterpret_cast<const char*>(_lhs) < _rhs;
	}

	MEMEPP__IMPL_INLINE bool operator>(const string& _lhs, const char8_t* _rhs) noexcept
	{
		return _lhs > reinterpret_cast<const char*>(_rhs);
	}

	MEMEPP__IMPL_INLINE bool operator>(const char8_t* _lhs, const string& _rhs) noexcept
	{
		return reinterpret_cast<const char*>(_lhs) > _rhs;
	}

	MEMEPP__IMPL_INLINE bool operator<=(const string& _lhs, const char8_t* _rhs) noexcept
	{
		return _lhs <= reinterpret_cast<const char*>(_rhs);
	}

	MEMEPP__IMPL_INLINE bool operator<=(const char8_t* _lhs, const string& _rhs) noexcept
	{
		return reinterpret_cast<const char*>(_lhs) <= _rhs;
	}

	MEMEPP__IMPL_INLINE bool operator>=(const string& _lhs, const char8_t* _rhs) noexcept
	{
		return _lhs >= reinterpret_cast<const char*>(_rhs);
	}

	MEMEPP__IMPL_INLINE bool operator>=(const char8_t* _lhs, const string& _rhs) noexcept
	{
		return reinterpret_cast<const char*>(_lhs) >= _rhs;
	}

	MEMEPP__IMPL_INLINE string string::operator+(const char8_t* _utf8) const
	{
		return (*this) + reinterpret_cast<const char*>(_utf8);
	}
#endif

} // namespace MMPP_NAMESPACE

	MEMEPP__IMPL_INLINE string from_hexadecimals(const uint8_t* _buf, size_t _len)
	{
		mmstrstk_t stack;
		mgec_t ec = *errc() =
			MemeStringStack_initWithHexadecimals(&stack, sizeof(stack), NULL, 0, _buf, _len);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(stack) };
	}

	MEMEPP__IMPL_INLINE string from_hexadecimals(
		const memepp::string_view& _interval, const uint8_t* _buf, size_t _len)
	{
		mmstrstk_t stack;
		mgec_t ec = *errc() = MemeStringStack_initWithHexadecimals(
			&stack, sizeof(stack), _interval.bytes(), _interval.size(), _buf, _len);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(stack) };
	}

	MEMEPP__IMPL_INLINE string c_format(size_t _size_limit, MEGO_SYMBOL__MSVC_FORMAT_STRING(const char* _fmt),  ...)
	{
		if (!_fmt)
			return string{};
		
        va_list args;
        va_start(args, _fmt);
		mmstrstk_t out;
		mgec_t ec = *errc() = 
			MemeStringStack_vformatWithLimitInCstyle_v2(
				&out, sizeof(out), _size_limit, -1, _fmt, args);
        va_end(args);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(out) };
	}

	MEMEPP__IMPL_INLINE string c_format(
		mmint_t _size_limit,
		mmint_t _predict,
		MEGO_SYMBOL__MSVC_FORMAT_STRING(const char* _fmt),
		...)
	{
		if (!_fmt)
			return string{};

		va_list args;
		va_start(args, _fmt);
		mmstrstk_t out;
		mgec_t ec = *errc() =
			MemeStringStack_vformatWithLimitInCstyle_v2(
				&out, sizeof(out), _size_limit, _predict, _fmt, args);
		va_end(args);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(out) };
	}

#if defined(__cpp_char8_t)
	MEMEPP__IMPL_INLINE string c_format(size_t _size_limit, const char8_t* _fmt, ...)
	{
		if (!_fmt)
			return string{};

		va_list args;
		va_start(args, _fmt);
		mmstrstk_t out;
		mgec_t ec = *errc() =
			MemeStringStack_vformatWithLimitInCstyle_v2(
				&out, sizeof(out), _size_limit, -1,
				reinterpret_cast<const char*>(_fmt), args);
		va_end(args);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(out) };
	}

	MEMEPP__IMPL_INLINE string c_format(
		mmint_t _size_limit,
		mmint_t _predict,
		const char8_t* _fmt,
		...)
	{
		if (!_fmt)
			return string{};

		va_list args;
		va_start(args, _fmt);
		mmstrstk_t out;
		mgec_t ec = *errc() =
			MemeStringStack_vformatWithLimitInCstyle_v2(
				&out, sizeof(out), _size_limit, _predict,
				reinterpret_cast<const char*>(_fmt), args);
		va_end(args);
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return ec ? string{} : string{ std::move(out) };
	}
#endif

}; // namespace memepp

	MEMEPP__IMPL_INLINE memepp::string mm_from(const char* _str, size_t _len)
	{
		return memepp::string{ _str, static_cast<mmint_t>(_len) };
	}

	MEMEPP__IMPL_INLINE memepp::string mm_from(const MemeByte_t* _str, size_t _len)
	{
		return memepp::string{ _str, static_cast<mmint_t>(_len) };
	}

	MEMEPP__IMPL_INLINE memepp::string_builder operator+(const char* _lhs, const memepp::string& _rhs)
	{
		memepp::string_builder builder;
        (builder += _lhs) += _rhs;
        return builder;
	}

#if defined(__cpp_char8_t)
	MEMEPP__IMPL_INLINE memepp::string_builder operator+(const char8_t* _lhs, const memepp::string& _rhs)
	{
		return reinterpret_cast<const char*>(_lhs) + _rhs;
	}
#endif

	MEMEPP__IMPL_INLINE memepp::string operator""_meme(const char* _str, size_t _len)
	{
		return memepp::string{ _str, static_cast<mmint_t>(_len) };
	}

#include <mego/predef/restore_small_macro.h>

#endif // !MEMEPP_STRING_IMPL_HPP_INCLUDED

