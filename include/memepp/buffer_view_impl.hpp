
#ifndef MEMEPP_BUFFER_VIEW_IMPL_HPP_INCLUDED
#define MEMEPP_BUFFER_VIEW_IMPL_HPP_INCLUDED

#include "meme/unsafe/buffer_view.h"
#include "meme/buffer.h"

#include "memepp/buffer_view_def.hpp"
#include "memepp/buffer_def.hpp"
#include "memepp/string_def.hpp"
#include "memepp/variable_buffer_def.hpp"
#include <memepp/errc.hpp>

#include <utility>

namespace memepp {
inline namespace MMPP_NAMESPACE {
	
	MEMEPP__IMPL_INLINE buffer_view::buffer_view() MEGOPP__NOEXCEPT
	{
		MemeBufferStack_init(&data_, MMS__OBJECT_SIZE);
	}
	
	MEMEPP__IMPL_INLINE buffer_view::buffer_view(const buffer& _other) MEGOPP__NOEXCEPT
	{
        MemeBufferViewUnsafeStack_initByOther(&data_, MMS__OBJECT_SIZE, &_other.native_handle());
	}
	
	MEMEPP__IMPL_INLINE buffer_view::buffer_view(const string& _other) MEGOPP__NOEXCEPT
	{
        MemeBufferViewUnsafeStack_initByString(&data_, MMS__OBJECT_SIZE, &_other.native_handle());
	}
	
	MEMEPP__IMPL_INLINE buffer_view::buffer_view(const variable_buffer& _other) MEGOPP__NOEXCEPT
	{
        MemeBufferViewUnsafeStack_init(&data_, MMS__OBJECT_SIZE, _other.data(), _other.size());
	}

	MEMEPP__IMPL_INLINE buffer_view::buffer_view(const string_view& _other) MEGOPP__NOEXCEPT
	{
		MemeBufferViewUnsafeStack_initByString(&data_, MMS__OBJECT_SIZE, &_other.native_handle());
	}
	
	MEMEPP__IMPL_INLINE buffer_view::buffer_view(const buffer_view& _other) MEGOPP__NOEXCEPT
	{
        MemeBufferViewUnsafeStack_initByOther(&data_, MMS__OBJECT_SIZE, &_other.native_handle());
	}
	
	/*
	 * Promote a source payload into a shared large node and attach _out to it.
	 * On failure _out is reset to an initialized empty handle and the error is
	 * returned (callers set errc and, with exceptions enabled, throw).
	 */
	inline mgec_t __buffer_view_promote_large(
		mmbufstk_t* _out, const MemeByte_t* _data, MemeInteger_t _size)
	{
		mmbufstk_t large;
		mgec_t ec = static_cast<mgec_t>(MemeBufferStack_initByU8bytesAndType(
			&large, MMS__OBJECT_SIZE, _data, _size,
			static_cast<MemeBuffer_Storage_t>(MemeBuffer_StorageType_large)));
		if (ec)
		{
			MemeBufferStack_init(_out, MMS__OBJECT_SIZE);
			return ec;
		}

		ec = static_cast<mgec_t>(
			MemeBufferStack_initByOther(_out, MMS__OBJECT_SIZE, &large));
		MemeBufferStack_unInit(&large, MMS__OBJECT_SIZE);
		if (ec)
		{
			MemeBufferStack_init(_out, MMS__OBJECT_SIZE);
			return ec;
		}
		return 0;
	}

	MEMEPP__IMPL_INLINE buffer_view::buffer_view(buffer&& _other)
	{
		auto other = to_pointer(_other.native_handle());
		*errc() = 0;
		MemeBufferStack_init(&data_, MMS__OBJECT_SIZE);

		mgec_t ec = 0;
		if (MemeBuffer_isSharedStorageTypes(other) == 1)
		{
			ec = static_cast<mgec_t>(MemeBufferStack_initByOther(
				&data_, MMS__OBJECT_SIZE, &_other.native_handle()));
		}
		else {
			ec = __buffer_view_promote_large(
				&data_, MemeBuffer_data(other), MemeBuffer_size(other));
		}

		if (ec)
		{
			*errc() = ec;
			MemeBufferStack_init(&data_, MMS__OBJECT_SIZE);
#if !MMOPT__EXCEPTION_DISABLED
			throw_errc(ec);
#endif
		}
	}
	
	MEMEPP__IMPL_INLINE buffer_view::buffer_view(string&& _other)
	{
		auto other = to_pointer(_other.native_handle());
		*errc() = 0;
		MemeBufferStack_init(&data_, MMS__OBJECT_SIZE);

		mgec_t ec = 0;
		if (MemeString_isSharedStorageTypes(other) == 1)
		{
			ec = static_cast<mgec_t>(
				MemeBufferStack_initByString(&data_, MMS__OBJECT_SIZE, other));
		}
		else {
			ec = __buffer_view_promote_large(
				&data_, MemeString_byteData(other), MemeString_byteSize(other));
		}

		if (ec)
		{
			*errc() = ec;
			MemeBufferStack_init(&data_, MMS__OBJECT_SIZE);
#if !MMOPT__EXCEPTION_DISABLED
			throw_errc(ec);
#endif
		}
	}
	
	//MEMEPP__IMPL_INLINE buffer_view::buffer_view(variable_buffer&& _other) MEGOPP__NOEXCEPT
	MEMEPP__IMPL_INLINE buffer_view::buffer_view(string_view&& _other) MEGOPP__NOEXCEPT
	{
        MemeBufferViewUnsafeStack_initByString(
			&data_, MMS__OBJECT_SIZE, &_other.native_handle());
	}
	
	MEMEPP__IMPL_INLINE buffer_view::buffer_view(buffer_view&& _other) MEGOPP__NOEXCEPT
	{
		MemeBufferStack_init(&data_, MMS__OBJECT_SIZE);
        MemeBuffer_swap(
			memepp::to_pointer(data_),
			memepp::to_pointer(const_cast<mmbufstk_t&>(_other.native_handle()))
		);
	}
	
	MEMEPP__IMPL_INLINE buffer_view::buffer_view(const_pointer _data, size_type _size) MEGOPP__NOEXCEPT
	{
        MemeBufferViewUnsafeStack_init(&data_, MMS__OBJECT_SIZE, _data, _size);
	}

	MEMEPP__IMPL_INLINE buffer_view::~buffer_view()
	{
        MemeBufferStack_unInit(&data_, MMS__OBJECT_SIZE);
	}

	MEMEPP__IMPL_INLINE buffer_view& buffer_view::operator=(const buffer& _other) MEGOPP__NOEXCEPT
	{
        MemeBufferViewUnsafeStack_assignByOther(&data_, MMS__OBJECT_SIZE, &_other.native_handle());
        return *this;
	}

	MEMEPP__IMPL_INLINE buffer_view& buffer_view::operator=(buffer&& _other)
	{
		buffer_view tmp{ std::move(_other) };
#if MMOPT__EXCEPTION_DISABLED
		if (*errc() != 0)
			return *this;      /* promotion failed: keep the current value */
#endif
		*this = std::move(tmp);
		return *this;
	}
	
	MEMEPP__IMPL_INLINE buffer_view& buffer_view::operator=(const string& _other) MEGOPP__NOEXCEPT
	{
        MemeBufferViewUnsafeStack_assignByString(&data_, MMS__OBJECT_SIZE, &_other.native_handle());
        return *this;
	}

	MEMEPP__IMPL_INLINE buffer_view& buffer_view::operator=(string&& _other)
	{
		buffer_view tmp{ std::move(_other) };
#if MMOPT__EXCEPTION_DISABLED
		if (*errc() != 0)
			return *this;      /* promotion failed: keep the current value */
#endif
		*this = std::move(tmp);
		return *this;
	}
	
	MEMEPP__IMPL_INLINE buffer_view& buffer_view::operator=(const variable_buffer& _other) MEGOPP__NOEXCEPT
	{
		MemeBufferViewUnsafeStack_assignByVariableBuffer(&data_, MMS__OBJECT_SIZE, &_other.native_handle());
        return *this;
	}
	
	MEMEPP__IMPL_INLINE buffer_view& buffer_view::operator=(const string_view& _other) MEGOPP__NOEXCEPT
	{
        MemeBufferViewUnsafeStack_assignByString(&data_, MMS__OBJECT_SIZE, &_other.native_handle());
        return *this;
	}
	
	MEMEPP__IMPL_INLINE buffer_view& buffer_view::operator=(const buffer_view& _other) MEGOPP__NOEXCEPT
	{
        MemeBufferViewUnsafeStack_assignByOther(&data_, MMS__OBJECT_SIZE, &_other.native_handle());
        return *this;
	}
	
	MEMEPP__IMPL_INLINE buffer_view& buffer_view::operator=(buffer_view&& _other) MEGOPP__NOEXCEPT
	{
        MemeBuffer_swap(
			memepp::to_pointer(data_), 
            memepp::to_pointer(const_cast<mmbufstk_t&>(_other.native_handle()))
		);
        return *this;
	}

	MEMEPP__IMPL_INLINE buffer_storage_t buffer_view::storage_type() const MEGOPP__NOEXCEPT
	{
        return static_cast<buffer_storage_t>(MemeBuffer_storageType(memepp::to_pointer(data_)));
	}

	MEMEPP__IMPL_INLINE buffer_view::const_reference buffer_view::at(size_type _pos) const
	{
		auto p = MemeBuffer_at(memepp::to_pointer(data_), _pos);
		if (MEGO_SYMBOL__UNLIKELY(!p)) {
			*errc() = MGEC__RANGE;
#if !MMOPT__EXCEPTION_DISABLED
			throw_errc(*errc());
#endif
			static const mmbyte_t s_out_of_range = 0;
			return s_out_of_range;
		}
		*errc() = MGEC__OK;
		return *p;
	}

	MEMEPP__IMPL_INLINE buffer_view::const_reference buffer_view::operator[](size_type _pos) const
	{
		return at(_pos);
	}

	MEMEPP__IMPL_INLINE buffer_view::const_pointer buffer_view::data() const MEGOPP__NOEXCEPT
	{
        return MemeBuffer_data(memepp::to_pointer(data_));
	}

	MEMEPP__IMPL_INLINE buffer_view::size_type buffer_view::size() const MEGOPP__NOEXCEPT
	{
        return MemeBuffer_size(memepp::to_pointer(data_));
	}
	
	MEMEPP__IMPL_INLINE bool buffer_view::empty() const MEGOPP__NOEXCEPT
	{
        return MemeBuffer_isEmpty(memepp::to_pointer(data_));
	}
	
	//MEMEPP__IMPL_INLINE buffer_view::size_type buffer_view::capacity() const MEGOPP__NOEXCEPT

	MEMEPP__IMPL_INLINE const_iterator buffer_view::begin() const MEGOPP__NOEXCEPT
	{
		return const_iterator{ data() };
	}
	
	MEMEPP__IMPL_INLINE const_iterator buffer_view::cbegin() const MEGOPP__NOEXCEPT
	{
        return const_iterator{ data() };
	}

	MEMEPP__IMPL_INLINE const_iterator buffer_view::end() const MEGOPP__NOEXCEPT
	{
        return const_iterator{ data() + size() };
	}
	
	MEMEPP__IMPL_INLINE const_iterator buffer_view::cend() const MEGOPP__NOEXCEPT
	{
        return const_iterator{ data() + size() };
	}
	
	MEMEPP__IMPL_INLINE buffer buffer_view::to_buffer() const
	{
		mmbufstk_t stack;
		MemeBufferStack_initByOther(
            &stack, MMS__OBJECT_SIZE, &data_);
		return stack;
	}
	
	MEMEPP__IMPL_INLINE buffer buffer_view::to_shared_storage() const MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
{
	auto st = storage_type();
	if (st == buffer_storage_t::large || st == buffer_storage_t::user)
		return to_buffer();
	else
		return buffer{ data(), size(), buffer_storage_t::large };
}

MEMEPP__IMPL_INLINE string buffer_view::to_string(size_type _front_offset) const
{
	MemeStringStack_t stack;
	mgec_t ec = static_cast<mgec_t>(MemeStringStack_initByBuffer(
		&stack, MEME_STRING__OBJECT_SIZE, to_pointer(data_), _front_offset));
	if (ec) {
		*errc() = ec;
#if !MMOPT__EXCEPTION_DISABLED
		throw_errc(ec);
#endif
		return {};
	}
	return std::move(stack);
}

	MEMEPP__IMPL_INLINE buffer_view::size_type buffer_view::index_of(
		const buffer_view& _other) const MEGOPP__NOEXCEPT
	{
		return MemeBuffer_indexOfWithOther(
			to_pointer(native_handle()), 0, to_pointer(_other.native_handle()));
	}

	MEMEPP__IMPL_INLINE buffer_view::size_type buffer_view::index_of(
		const_pointer _utf8, size_type _utf8_len) const MEGOPP__NOEXCEPT
	{
		return MemeBuffer_indexOfWithBytes(
			to_pointer(native_handle()), 0, reinterpret_cast<const uint8_t*>(_utf8), _utf8_len);
	}

	MEMEPP__IMPL_INLINE buffer_view::size_type buffer_view::find(const buffer_view& _other, size_type _pos) const MEGOPP__NOEXCEPT
	{
		return MemeBuffer_indexOfWithOther(
            to_pointer(native_handle()), _pos, to_pointer(_other.native_handle()));
	}

	MEMEPP__IMPL_INLINE bool buffer_view::contains(const buffer_view& _other) const MEGOPP__NOEXCEPT
	{
        return index_of(_other) != npos;
	}

	MEMEPP__IMPL_INLINE bool buffer_view::contains(const_pointer _utf8, size_type _count) const MEGOPP__NOEXCEPT
	{
        return index_of(_utf8, _count) != npos;
	}

	MEMEPP__IMPL_INLINE bool buffer_view::starts_with(const buffer_view& _other) const MEGOPP__NOEXCEPT
	{
		return MemeBuffer_startsMatchWithOther(
			to_pointer(native_handle()), to_pointer(_other.native_handle()));
	}

	MEMEPP__IMPL_INLINE bool buffer_view::starts_with(const_pointer _utf8, size_type _count) const MEGOPP__NOEXCEPT
	{
		return MemeBuffer_startsMatchWithBytes(
			to_pointer(native_handle()),
			reinterpret_cast<const uint8_t*>(_utf8), _count);
	}

	MEMEPP__IMPL_INLINE bool buffer_view::ends_with(const buffer_view& _other) const MEGOPP__NOEXCEPT
	{
		return MemeBuffer_endsMatchWithOther(
			to_pointer(native_handle()), to_pointer(_other.native_handle()));
	}

	MEMEPP__IMPL_INLINE bool buffer_view::ends_with(const_pointer _utf8, size_type _count) const MEGOPP__NOEXCEPT
	{
		return MemeBuffer_endsMatchWithBytes(
			to_pointer(native_handle()),
			reinterpret_cast<const uint8_t*>(_utf8), _count);
	}

	MEMEPP__IMPL_INLINE buffer_view buffer_view::slice(size_type _pos, size_type _count) const MEGOPP__NOEXCEPT
	{
		buffer_view result;
		MemeBufferStack_slice(
			&result.data_, MMS__OBJECT_SIZE,
			&data_, _pos, _count);
		return result;
	}

	MEMEPP__IMPL_INLINE int buffer_view::compare(const buffer_view& _other) const MEGOPP__NOEXCEPT
	{
		return MemeBuffer_compare(
			to_pointer(data_), to_pointer(_other.data_));
	}

	MEMEPP__IMPL_INLINE const buffer_view::native_handle_type& buffer_view::native_handle() const MEGOPP__NOEXCEPT
	{
        return data_;
	}

	MEMEPP__IMPL_INLINE bool operator==(const buffer_view& _lhs, const buffer_view& _rhs) MEGOPP__NOEXCEPT
	{
		int result = 0;
		MemeBuffer_isEqualWithOther(
			to_pointer(_lhs.native_handle()),
			to_pointer(_rhs.native_handle()), &result);
		return result;
	}
	
	MEMEPP__IMPL_INLINE bool operator!=(const buffer_view& _lhs, const buffer_view& _rhs) MEGOPP__NOEXCEPT
	{
		return !(_lhs == _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator<(const buffer_view& _lhs, const buffer_view& _rhs) MEGOPP__NOEXCEPT
	{
		return MemeBuffer_compare(
			to_pointer(_lhs.native_handle()),
			to_pointer(_rhs.native_handle())) < 0;
	}

	MEMEPP__IMPL_INLINE bool operator>(const buffer_view& _lhs, const buffer_view& _rhs) MEGOPP__NOEXCEPT
	{
		return MemeBuffer_compare(
			to_pointer(_lhs.native_handle()),
			to_pointer(_rhs.native_handle())) > 0;
	}

	MEMEPP__IMPL_INLINE bool operator<=(const buffer_view& _lhs, const buffer_view& _rhs) MEGOPP__NOEXCEPT
	{
		return !(_lhs > _rhs);
	}

	MEMEPP__IMPL_INLINE bool operator>=(const buffer_view& _lhs, const buffer_view& _rhs) MEGOPP__NOEXCEPT
	{
		return !(_lhs < _rhs);
	}

}; // namespace MMPP_NAMESPACE
};

#endif // !MEMEPP_BUFFER_VIEW_IMPL_HPP_INCLUDED
