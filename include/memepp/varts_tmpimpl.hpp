
#ifndef MEMEPP_VARTS_TMPIMPL_HPP_INCLUDED
#define MEMEPP_VARTS_TMPIMPL_HPP_INCLUDED

#include <memepp/dll.hpp>
#include <memepp/varts_def.hpp>

#include <cstring>

namespace memepp {

	namespace varts_details {

		/* A varts stack object has no per-object footprint field: the
		 * declared size is the only ABI information available.  Accept this
		 * build's own size and larger caller-owned buffers (only the local
		 * MMVTS__OBJ_SIZE prefix is read/written); reject smaller/unaligned
		 * declarations before touching the nested variant. */
		inline bool varts_struct_size_valid(mmint_t _struct_size) noexcept
		{
			if (_struct_size <= 0)
				return false;
			const size_t size = static_cast<size_t>(_struct_size);
			return size >= static_cast<size_t>(MMVTS__OBJ_SIZE) &&
			       (size % sizeof(void*)) == 0;
		}

		inline mmvtsstk_t make_empty_varts_stack() noexcept
		{
			mmvtsstk_t vts;
			std::memset(&vts, 0, sizeof(vts));
			vts.ts = MMVTS__TS_INVALID;
			vts.userdata = 0;
			MemeVariantStack_init(&vts.var, MMVAR__OBJ_SIZE);
			return vts;
		}

	} // namespace varts_details

	template<>
	inline memepp::varts import_from_dll(const mmvtsstk_t& _obj, mmint_t _struct_size)
	{
		if (!varts_details::varts_struct_size_valid(_struct_size))
			return memepp::varts{};
		if (MemeVariantStack_objSize(&_obj.var) != (int)MMVAR__OBJ_SIZE)
			return memepp::varts{};

		// DLL -> Host must never share storage with the caller: large/user
		// string storage is reference-counted, and a user-tier string keeps
		// the foreign module's data_fn_/destruct_fn_ inside its ref block.
		// A shallow copy would therefore leave the imported object reading
		// and releasing through a module that may already be unloaded.
		// Deep-copy the nested variant, exactly like string/buffer/variant.
		auto var = memepp::import_from_dll<memepp::variant>(_obj.var, MMVAR__OBJ_SIZE);

		return memepp::varts{ std::move(var),
			(mgu_timestamp_t)_obj.ts, (int8_t)_obj.userdata };
	}

	template<>
	inline memepp::varts import_from_dll(mmvtsstk_t&& _obj, mmint_t _struct_size)
	{
		if (!varts_details::varts_struct_size_valid(_struct_size))
			return memepp::varts{};
		if (MemeVariantStack_objSize(&_obj.var) != (int)MMVAR__OBJ_SIZE)
			return memepp::varts{};

		// The variant rvalue overload deep-copies _obj.var and already
		// uninit's the source variant.  Do NOT call mmvarstk_uninit() on
		// _obj.var afterwards: MemeVariantStack_unInit() does not clear the
		// type tag, so a second call would release the same storage twice.
		// This mirrors the string/buffer/variant && overloads, which also
		// leave the consumed source uninitialised.
		auto var = memepp::import_from_dll<memepp::variant>(std::move(_obj.var), MMVAR__OBJ_SIZE);

		return memepp::varts{ std::move(var),
			(mgu_timestamp_t)_obj.ts, (int8_t)_obj.userdata };
	}

	template<>
	inline mmvtsstk_t export_into_dll(const memepp::varts& _obj, mmint_t _struct_size)
	{
		if (!varts_details::varts_struct_size_valid(_struct_size))
			return varts_details::make_empty_varts_stack();

		mmvtsstk_t vts;
		vts.ts = (uint64_t)_obj.timestamp();
        vts.userdata = (uint8_t)_obj.userdata();
        vts.var = memepp::export_into_dll<mmvarstk_t>(_obj.var(), MMVAR__OBJ_SIZE);
		return vts;
	}

	template<>
	inline mmvtsstk_t export_into_dll(memepp::varts&& _obj, mmint_t _struct_size)
	{
		if (!varts_details::varts_struct_size_valid(_struct_size))
			return varts_details::make_empty_varts_stack();

		mmvtsstk_t vts;
        vts.ts = (uint64_t)_obj.timestamp();
        vts.userdata = (uint8_t)_obj.userdata();
        vts.var = memepp::export_into_dll<mmvarstk_t>(std::move(_obj.var()), MMVAR__OBJ_SIZE);
        // Move semantics: clear the source so it is in a consistent empty state,
        // matching the contract of other export_into_dll(&&) overloads.
        _obj.reset();
		return vts;
	}
    
}

#endif // !MEMEPP_VARTS_TMPIMPL_HPP_INCLUDED
