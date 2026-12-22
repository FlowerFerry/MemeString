
#ifndef MEMEPP_STRING_DEF_HPP_INCLUDED
#define MEMEPP_STRING_DEF_HPP_INCLUDED

#include <mego/predef/lang/version.h>
#include "meme/string.h"
#include "meme/unsafe/string_view.h"
#include "memepp/rune_fwd.hpp"
#include "memepp/string_fwd.hpp"
#include "memepp/predef/macro_option.hpp"
#include "memepp/buffer_fwd.hpp"
#include "memepp/string_view_fwd.hpp"
#include "memepp/string_builder_fwd.hpp"
#include "megopp/predef/keyword/noexcept.h"

#include "memepp/iterator.hpp"
#include "memepp/rune_iterator.hpp"

#include <tuple>
#include <type_traits>

namespace memepp {
inline namespace MMPP_NAMESPACE {

    //! \brief A string class.
    //! \details This class is a wrapper of mmstrstk_t.
	//! \note This class is not Thread-safe.
	class string
	{
	public:
		using value_type = mmbyte_t;
		using size_type = mmint_t;
		using difference_type = ptrdiff_t;
		using reference = value_type & ;
		using const_reference = const value_type&;
		using pointer = value_type * ;
		using const_pointer = const value_type*;

		using native_handle_type = mmstrstk_t;

#if MG_LANG__CXX17_AVAIL
		inline static constexpr size_type npos = static_cast<size_type>(-1);
#else
		enum : size_type { npos = static_cast<size_type>(-1) };
#endif
        
		string() noexcept;
		string(mmstr_cptr_t _other);
		string(native_handle_type&& _other);
		string(const native_handle_type& _other);

		string(string&& _other) noexcept;
		string(const string& _other);
		//string(const string& _other, size_type _pos);
		//string(const string& _other, size_type _pos, size_type _count);

		string(const char* _utf8);
		string(const char* _utf8, size_type _size);
		string(const char* _utf8, size_type _size, string_storage_t _suggest);
		string(const_pointer _utf8);
		string(const_pointer _utf8, size_type _size);
		string(const_pointer _utf8, size_type _size, string_storage_t _suggest);
		string(const uint16_t* _utf16, size_type _size);
		string(const uint16_t* _utf16, size_type _size, string_storage_t _suggest);

#if defined(__cpp_char8_t)
		//! \brief C++20 u8"" literals are char8_t based. Accepted as UTF-8 bytes.
		string(const char8_t* _utf8);
		string(const char8_t* _utf8, size_type _size);
		string(const char8_t* _utf8, size_type _size, string_storage_t _suggest);
#endif
		string(const rune& _ch) MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;
        string(const string_builder& _builder);
		//string(size_type _count, char _ch);

		//template< class InputIt >
		//string(InputIt _first, InputIt _last);

		string(std::nullptr_t) = delete;

		~string();

		string& operator=(string && _other) noexcept;
		string& operator=(const string& _other);
        string& operator=(const string_builder& _builder);

        string operator+(const char* _utf8) const;
#if defined(__cpp_char8_t)
        string operator+(const char8_t* _utf8) const;
#endif
        string operator+(const string& _other) const;
        string operator+(const string_view& _other) const;

		string_storage_t storage_type() const noexcept;

		const_reference at(size_type _pos) const;
		const_reference operator[](size_type _pos) const;

		const char* data() const noexcept;
		const char* c_str() const noexcept;
		const_pointer bytes() const noexcept;

		inline size_t length() const noexcept { return static_cast<size_t>(size()); }
		inline size_t char_size() const noexcept { return static_cast<size_t>(size()); }
		size_type size() const noexcept;
		bool empty() const noexcept;
		size_type capacity() const noexcept;
		size_type max_size() const noexcept;
		size_type rune_size() const noexcept;
        size_type u16char_size() const noexcept;

        rune rune_front() const noexcept;
        rune rune_back() const noexcept;

        const_reference front() const;
        const_reference back() const;

		const_iterator begin() const noexcept;
		const_iterator cbegin() const noexcept;

		const_iterator end() const noexcept;
		const_iterator cend() const noexcept;

		const_reverse_iterator rbegin() const noexcept;
		const_reverse_iterator crbegin() const noexcept;

		const_reverse_iterator rend() const noexcept;
		const_reverse_iterator crend() const noexcept;

		const_rune_iterator rune_begin() const noexcept;
		const_rune_iterator rune_cbegin() const noexcept;

		const_rune_iterator rune_end() const noexcept;
		const_rune_iterator rune_cend() const noexcept;
		
        const_rune_iterator to_rune_iterator(size_type _pos) const noexcept;
        const_rune_iterator to_rune_iterator(const const_iterator& _it) const noexcept;

        string to_large() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;
		string to_large_or_user() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;
		string to_shared_storage() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;

		string cheap_copy() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;

		void swap(string& _other) noexcept;

		void reset();

		size_type count(const string_view& _str,
			case_sensit_t _cs = case_sensit_t::all_sensitive) const noexcept;
		size_type count(const char* _str,
			case_sensit_t _cs = case_sensit_t::all_sensitive) const noexcept;
        size_type count(const char* _str, size_type _size,
			case_sensit_t _cs = case_sensit_t::all_sensitive) const noexcept;
		size_type count(const_pointer _str,
			case_sensit_t _cs = case_sensit_t::all_sensitive) const noexcept;
        size_type count(const_pointer _str, size_type _size,
			case_sensit_t _cs = case_sensit_t::all_sensitive) const noexcept;
        size_type count(const rune& _rune,
			case_sensit_t _cs = case_sensit_t::all_sensitive) const noexcept;

		//! \brief Find the first occurrence of a string in this string.
		//! \param _other The string to find.
		//! \param _pos The position to start searching from.
		//! \return The position of the first occurrence, or npos if not found.
		//! \note An empty needle matches at the first valid position. A non-sentinel
		//!       position is clamped to size(), while npos remains npos.
        size_type find(const string& _other, size_type _pos = 0) const noexcept;
        size_type find(const char* _utf8, size_type _pos = 0) const noexcept;
        size_type find(const char* _utf8, size_type _pos, size_type _substr_count) const noexcept;
        size_type find(const_pointer _utf8, size_type _pos = 0) const noexcept;
        size_type find(const_pointer _utf8, size_type _pos, size_type _substr_count) const noexcept;
		size_type find(char _ch, size_type _pos = 0) const noexcept;
        size_type find(const rune& _ch, size_type _pos = 0) const noexcept;

		//! \brief Find the last occurrence of a string in this string.
		//! \param _other The string to find.
		//! \param _pos The greatest allowed match start position.
		//! \return The position of the last occurrence, or npos if not found.
		//! \note An empty needle matches at size() by default, or at _pos when
		//!       _pos is a valid position before size().
        size_type rfind(const string& _other, size_type _pos = npos) const noexcept;
        size_type rfind(const char* _utf8, size_type _pos = npos) const noexcept;
        size_type rfind(const char* _utf8, size_type _pos, size_type _substr_count) const noexcept;
        size_type rfind(const_pointer _utf8, size_type _pos = npos) const noexcept;
        size_type rfind(const_pointer _utf8, size_type _pos, size_type _substr_count) const noexcept;
        size_type rfind(char _ch, size_type _pos = npos) const noexcept;
        size_type rfind(const rune& _ch, size_type _pos = npos) const noexcept;
        
		size_type index_of(const string& _other,
			case_sensitivity_t _cs = case_sensitivity_t::all_sensitive) const noexcept;

		size_type index_of(const string_view& _other,
			case_sensitivity_t _cs = case_sensitivity_t::all_sensitive) const noexcept;

		size_type index_of(const string_view& _other, bool _full_match,
			case_sensitivity_t _cs = case_sensitivity_t::all_sensitive) const noexcept;

		size_type index_of(const string_view& _other,
			size_type _offset, size_type _limit, bool _full_match,
			case_sensitivity_t _cs = case_sensitivity_t::all_sensitive) const noexcept;

		size_type index_of(const char* _utf8,
			case_sensitivity_t _cs = case_sensitivity_t::all_sensitive) const noexcept;
		
		size_type index_of(const char* _utf8, bool _full_match,
			case_sensitivity_t _cs = case_sensitivity_t::all_sensitive) const noexcept;
		
		size_type index_of(const char* _utf8, size_type _u8len, 
			size_type _offset, bool _full_match,
			case_sensitivity_t _cs = case_sensitivity_t::all_sensitive) const noexcept;

		size_type last_index_of(const string& _other,
			case_sensitivity_t _cs = case_sensitivity_t::all_sensitive) const noexcept;
		
		size_type last_index_of(const string& _other,
			size_type _offset, size_type _limit, bool _full_match,
			case_sensitivity_t _cs = case_sensitivity_t::all_sensitive) const noexcept;

		size_type last_index_of(const string_view& _other,
			case_sensitivity_t _cs = case_sensitivity_t::all_sensitive) const noexcept;
		
		size_type last_index_of(const string_view& _other, bool _full_match,
			case_sensitivity_t _cs = case_sensitivity_t::all_sensitive) const noexcept;
		
		size_type last_index_of(const string_view& _other,
			size_type _offset, size_type _limit, bool _full_match,
			case_sensitivity_t _cs = case_sensitivity_t::all_sensitive) const noexcept;
		
		size_type last_index_of(const char* _utf8, 
			case_sensitivity_t _cs = case_sensitivity_t::all_sensitive) const noexcept;
		
		size_type last_index_of(const char* _utf8, bool _full_match,
			case_sensitivity_t _cs = case_sensitivity_t::all_sensitive) const noexcept;
		
		size_type last_index_of(const char* _utf8, size_type _u8len, 
			size_type _offset, size_type _limit, bool _full_match,
			case_sensitivity_t _cs = case_sensitivity_t::all_sensitive) const noexcept;
		
		//! @brief Returns true if this string contains the given string.
		//! @param _sv The string to search for.
		//! @returns True if this string contains the given string.
		//! @note This function is case sensitive.
        bool contains(const string_view& _sv) const noexcept;
        bool contains(const char* _utf8) const noexcept;
        bool contains(const char* _utf8, size_type _count) const noexcept;
        bool contains(const_pointer _utf8) const noexcept;
        bool contains(const_pointer _utf8, size_type _count) const noexcept;
        bool contains(char _ch) const noexcept;
        bool contains(const rune& _ch) const noexcept;

        bool is_only_ascii() const noexcept;

		//! @brief Returns true if this string starts with the given string.
		//! @param _sv The string to search for.
		//! @returns True if this string starts with the given string.
		//! @note This function is case sensitive.
        bool starts_with(const string_view& _sv) const noexcept;
        bool starts_with(const char* _utf8) const noexcept;
        bool starts_with(const char* _utf8, size_type _count) const noexcept;
        bool starts_with(const_pointer _utf8) const noexcept;
        bool starts_with(const_pointer _utf8, size_type _count) const noexcept;
        //bool starts_with(char _ch) const noexcept;
        bool starts_with(const rune& _ch) const noexcept;

		//! @brief Returns true if this string ends with the given string.
		//! @param _sv The string to search for.
		//! @returns True if this string ends with the given string.
		//! @note This function is case sensitive.
        bool ends_with(const string_view& _sv) const noexcept;
        bool ends_with(const char* _utf8) const noexcept;
        bool ends_with(const char* _utf8, size_type _count) const noexcept;
        bool ends_with(const_pointer _utf8) const noexcept;
        bool ends_with(const_pointer _utf8, size_type _count) const noexcept;
        //bool ends_with(char _ch) const noexcept;
        bool ends_with(const rune& _ch) const noexcept;

		std::tuple<string_view, string_view, bool> cut(const string_view& _sep) const noexcept;
		std::tuple<string_view, string_view, bool> cut(const char* _sep) const noexcept;

		std::tuple<string_view, bool> cut_prefix(const string_view& _prefix) const noexcept;
		std::tuple<string_view, bool> cut_prefix(const char* _prefix) const noexcept;

		std::tuple<string_view, bool> cut_suffix(const string_view& _suffix) const noexcept;
		std::tuple<string_view, bool> cut_suffix(const char* _suffix) const noexcept;

		int compare(const string& _other) const noexcept;

		template<typename _Func>
        size_type rune_foreach(_Func&& _func) const noexcept;

		string to_en_upper() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;
		string to_en_lower() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;

		string to_valid_utf8() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;

		//! Reverse the string by UTF-8 rune order.  Empty string on invalid UTF-8.
		string reverse() const;

        template<typename _Func>
        string trim_if(_Func&& _func) const;

        template<typename _Func>
        string trim_if_rune(_Func&& _func) const;
        
        string trim_space() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;
        string trim_left_space() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;
        string trim_right_space() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;

        string trim_prefix(const string_view& _prefix) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;
        string trim_suffix(const string_view& _suffix) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;

        string left (size_type _count) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;
        string right(size_type _count) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;
        
		//! @brief Returns a substring of this string.
		//! @param _pos The position of the first character to copy.
		//! @param _count The number of characters to copy.
		//! @returns A substring of this string.
        string substr(size_type _pos = 0, size_type _count = npos) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;

        string concat(const string& _other) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;
        string concat(const string_view& _other) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;

        string replace(const string_view& _from, const string_view& _to) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;
        string replace(const string_view& _from, const string_view& _to, size_type _count) const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS;
		
		string repeat(size_type _count) const;

		template<typename _Func>
		inline string mapping_convert(_Func&& _func) const;

		template<class _Container>
		inline mmint_t split(string_view _key, split_behavior_t _behavior,
			std::back_insert_iterator<_Container> _inserter) const;

		//template<class _Container>
		//inline mmint_t split(string_view _key, 
		//	std::back_insert_iterator<_Container> _inserter) const;

		//template<template<class, class...> class _Container, typename _Ty, class... _Arg>
		//inline mmint_t split(
		//	string_view _key, split_behavior_t _behavior,
		//	std::back_insert_iterator<_Container<_Ty, _Arg...>> _inserter) const;

		//! \brief Split string with key.
		//! \param _key The key to split.
		//! \param _behavior The behavior of split.
		//! \param _inserter The inserter to insert the result.
		//! \return The error code.
		template<template<class> class _Container,
            typename = typename std::enable_if<std::is_same<string, typename _Container<string>::value_type>::value>::type>
		inline mmint_t split(string_view _key, split_behavior_t _behavior,
			std::back_insert_iterator<_Container<string>> _inserter) const;

		//template<template<class> class _Container>
		//inline mmint_t split(string_view _key, 
		//	std::back_insert_iterator<_Container<string>> _inserter) const;

		//! \brief Split string with key.
		//! \param _key The key to split.
		//! \param _behavior The behavior of split.
		//! \param _inserter The inserter to insert the result.
		//! \return The error code.
		template<template<class> class _Container,
            typename = typename std::enable_if<std::is_same<string_view, typename _Container<string_view>::value_type>::value>::type>
		inline mmint_t split(string_view _key, split_behavior_t _behavior,
			std::back_insert_iterator<_Container<string_view>> _inserter) const MEGOPP__NOEXCEPT;

		//template<template<class> class _Container>
		//inline mmint_t split(string_view _key, 
		//	std::back_insert_iterator<_Container<string_view>> _inserter) const;

		//! \brief Split string with key.
		//! \param _key The key to split.
		//! \param _behavior The behavior of split.
		//! \param _inserter The inserter to insert the result.
		//! \return The error code.
		template<template<class, class...> class _Container, class... _Arg,
            typename = typename std::enable_if<std::is_same<string, typename _Container<string, _Arg...>::value_type>::value>::type>
		inline mmint_t split(
			string_view _key, split_behavior_t _behavior,
			std::back_insert_iterator<_Container<string, _Arg...>> _inserter) const;

		template<template<class, class...> class _Container, class... _Arg,
			typename = typename std::enable_if<std::is_same<string, typename _Container<string, _Arg...>::value_type>::value>::type>
		inline mmint_t split(
			string_view _key, 
			std::back_insert_iterator<_Container<string, _Arg...>> _inserter) const;

		//! \brief Split string with key.
		//! \param _key The key to split.
		//! \param _behavior The behavior of split.
		//! \param _inserter The inserter to insert the result.
		//! \return The error code.
		template<template<class, class...> class _Container, class... _Arg,
            typename = typename std::enable_if<std::is_same<string_view, typename _Container<string_view, _Arg...>::value_type>::value>::type>
		inline mmint_t split(
			string_view _key, split_behavior_t _behavior,
			std::back_insert_iterator<_Container<string_view, _Arg...>> _inserter) const MEGOPP__NOEXCEPT;
		
		template<template<class, class...> class _Container, class... _Arg,
            typename = typename std::enable_if<std::is_same<string_view, typename _Container<string_view, _Arg...>::value_type>::value>::type>
		inline mmint_t split(
			string_view _key, 
			std::back_insert_iterator<_Container<string_view, _Arg...>> _inserter) const MEGOPP__NOEXCEPT;

		//template<typename _Function, template<class> class _Container>
		//inline mmint_t split(
		//	split_behavior_t _behavior,
		//	std::back_insert_iterator<_Container<string_view>> _inserter, 
		//	const _Function& _fn) const;

		//! \brief Join items with this string as separator.
		template<template<class> class _Container,
			typename = typename std::enable_if<std::is_same<string, typename _Container<string>::value_type>::value>::type>
		inline string join(const _Container<string>& _items) const;

		template<template<class, class...> class _Container, class... _Arg,
			typename = typename std::enable_if<std::is_same<string, typename _Container<string, _Arg...>::value_type>::value>::type>
		inline string join(const _Container<string, _Arg...>& _items) const;

		template<template<class> class _Container,
			typename = typename std::enable_if<std::is_same<string_view, typename _Container<string_view>::value_type>::value>::type>
		inline string join(const _Container<string_view>& _items) const;

		template<template<class, class...> class _Container, class... _Arg,
			typename = typename std::enable_if<std::is_same<string_view, typename _Container<string_view, _Arg...>::value_type>::value>::type>
		inline string join(const _Container<string_view, _Arg...>& _items) const;
		
		const native_handle_type& native_handle() const noexcept;

		static string repeat(const string_view& _str, size_type _count);
	private:
		native_handle_type data_;
	};

#if !MG_LANG__CXX17_AVAIL
#endif

	bool operator==(const string& _lhs, const string& _rhs) noexcept;
	bool operator==(const char* _lhs, const string& _rhs) noexcept;
	bool operator==(const string& _lhs, const char* _rhs) noexcept;
	bool operator==(string::const_pointer _lhs, const string& _rhs) noexcept;
    bool operator==(const string& _lhs, string::const_pointer _rhs) noexcept;
	bool operator==(const rune& _lhs, const string& _rhs) noexcept;
	bool operator==(const string& _lhs, const rune& _rhs) noexcept;

#if defined(__cpp_char8_t)
	bool operator==(const string& _lhs, const char8_t* _rhs) noexcept;
	bool operator==(const char8_t* _lhs, const string& _rhs) noexcept;
	bool operator!=(const string& _lhs, const char8_t* _rhs) noexcept;
	bool operator!=(const char8_t* _lhs, const string& _rhs) noexcept;
	bool operator<(const string& _lhs, const char8_t* _rhs) noexcept;
	bool operator<(const char8_t* _lhs, const string& _rhs) noexcept;
	bool operator>(const string& _lhs, const char8_t* _rhs) noexcept;
	bool operator>(const char8_t* _lhs, const string& _rhs) noexcept;
	bool operator<=(const string& _lhs, const char8_t* _rhs) noexcept;
	bool operator<=(const char8_t* _lhs, const string& _rhs) noexcept;
	bool operator>=(const string& _lhs, const char8_t* _rhs) noexcept;
	bool operator>=(const char8_t* _lhs, const string& _rhs) noexcept;
#endif

	bool operator!=(const string& _lhs, const string& _rhs) noexcept;
	bool operator!=(const char* _lhs, const string& _rhs) noexcept;
	bool operator!=(const string& _lhs, const char* _rhs) noexcept;
	bool operator!=(string::const_pointer _lhs, const string& _rhs) noexcept;
    bool operator!=(const string& _lhs, string::const_pointer _rhs) noexcept;
	bool operator!=(const rune& _lhs, const string& _rhs) noexcept;
    bool operator!=(const string& _lhs, const rune& _rhs) noexcept;
	
	bool operator<(const string& _lhs, const string& _rhs) noexcept;
	bool operator>(const string& _lhs, const string& _rhs) noexcept;
	bool operator<=(const string& _lhs, const string& _rhs) noexcept;
	bool operator>=(const string& _lhs, const string& _rhs) noexcept;

	bool operator<(const string& _lhs, const char* _rhs) noexcept;
    bool operator<(const char* _lhs, const string& _rhs) noexcept;
	bool operator>(const string& _lhs, const char* _rhs) noexcept;
    bool operator>(const char* _lhs, const string& _rhs) noexcept;
	bool operator<=(const string& _lhs, const char* _rhs) noexcept;
    bool operator<=(const char* _lhs, const string& _rhs) noexcept;
	bool operator>=(const string& _lhs, const char* _rhs) noexcept;
    bool operator>=(const char* _lhs, const string& _rhs) noexcept;

	bool operator<(const string& _lhs, string::const_pointer _rhs) noexcept;
    bool operator<(string::const_pointer _lhs, const string& _rhs) noexcept;
	bool operator>(const string& _lhs, string::const_pointer _rhs) noexcept;
    bool operator>(string::const_pointer _lhs, const string& _rhs) noexcept;
	bool operator<=(const string& _lhs, string::const_pointer _rhs) noexcept;
    bool operator<=(string::const_pointer _lhs, const string& _rhs) noexcept;
	bool operator>=(const string& _lhs, string::const_pointer _rhs) noexcept;
    bool operator>=(string::const_pointer _lhs, const string& _rhs) noexcept;

	bool operator<(const string& _lhs, const rune& _rhs) noexcept;
    bool operator<(const rune& _lhs, const string& _rhs) noexcept;
	bool operator>(const string& _lhs, const rune& _rhs) noexcept;
    bool operator>(const rune& _lhs, const string& _rhs) noexcept;
	bool operator<=(const string& _lhs, const rune& _rhs) noexcept;
    bool operator<=(const rune& _lhs, const string& _rhs) noexcept;
	bool operator>=(const string& _lhs, const rune& _rhs) noexcept;
    bool operator>=(const rune& _lhs, const string& _rhs) noexcept;

} // namespace MMPP_NAMESPACE

	memepp::string from_hexadecimals(const uint8_t* _buf, size_t _len);
	memepp::string from_hexadecimals(const memepp::string_view& _interval, const uint8_t* _buf, size_t _len);

	//! \brief Format the string in C style with the specified formatting string
    //! \param _fmt The formatting string
    //! \param _size_limit The formatted string length limit
    //! \param ... The arguments
    //! \return The formatted string
	string c_format(
		size_t _size_limit,
		MEGO_SYMBOL__MSVC_FORMAT_STRING(const char* _fmt),
		...)
		MEGO_SYMBOL__GCC_ATTRIBUTE_FORMAT(printf, 2, 3);
    
	string c_format(
		mmint_t _size_limit,
		mmint_t _predict,
		MEGO_SYMBOL__MSVC_FORMAT_STRING(const char* _fmt),
		...)
		MEGO_SYMBOL__GCC_ATTRIBUTE_FORMAT(printf, 3, 4);

#if defined(__cpp_char8_t)
	// Note: GCC's printf format attribute requires a const char* parameter, so it
	// cannot be applied to these char8_t overloads; the MSVC SAL annotation is kept.
	string c_format(
		size_t _size_limit,
		MEGO_SYMBOL__MSVC_FORMAT_STRING(const char8_t* _fmt),
		...);

	string c_format(
		mmint_t _size_limit,
		mmint_t _predict,
		MEGO_SYMBOL__MSVC_FORMAT_STRING(const char8_t* _fmt),
		...);
#endif
}; // namespace memepp


	memepp::string mm_from(const char* _str, size_t _len);
	memepp::string mm_from(const MemeByte_t* _str, size_t _len);

    memepp::string_builder operator+(const char* _lhs, const memepp::string& _rhs);
#if defined(__cpp_char8_t)
    memepp::string_builder operator+(const char8_t* _lhs, const memepp::string& _rhs);
#endif

	memepp::string operator""_meme(const char* _str, size_t _len);


#endif // !MEMEPP_STRING_DEF_HPP_INCLUDED

#include <memepp/string_tmpimpl.hpp>
	