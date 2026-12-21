
#ifndef MEMEPP_PREDEF_MACRO_OPTION_HPP_INCLUDED
#define MEMEPP_PREDEF_MACRO_OPTION_HPP_INCLUDED

#ifndef MMOPT__EXCEPTION_DISABLED 
#define MMOPT__EXCEPTION_DISABLED (0)
#endif 

/*
 * Exception specification for memepp interfaces that can fail with a non-zero
 * mgec_t and report it via throw_errc().  When exceptions are enabled the
 * function must be allowed to throw (otherwise throw_errc() would cross a
 * noexcept boundary and call std::terminate()).  When exceptions are disabled
 * throw_errc() is not compiled and the function keeps noexcept.
 */
#ifndef MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
#	if MMOPT__EXCEPTION_DISABLED
#		define MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS noexcept
#	else
#		define MEMEPP_NOEXCEPT_IF_NO_EXCEPTIONS
#	endif
#endif

#endif // !MEMEPP_PREDEF_MACRO_OPTION_HPP_INCLUDED
