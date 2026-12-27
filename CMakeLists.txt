
cmake_minimum_required(VERSION 3.14)

if (WIN32)
  set (MMSTR_PROJECT_NAME libmeme_string)
else()
  set (MMSTR_PROJECT_NAME    meme_string)
endif()

if (NOT CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
  set (MEMESTRING_PROJECT_NAME ${MMSTR_PROJECT_NAME} PARENT_SCOPE)
endif()

# --- Version: single source of truth ---------------------------------------
# include/meme/version.h is what mmver_str() reports at runtime, so the build
# system derives its version from that header instead of keeping a second copy.
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/include/meme/version.h" MMSTR__VERSION_LINES
     REGEX "#define[ \t]+MMVER_(MAJOR|MINOR|PATCH)[ \t]+[0-9]+")
foreach(_mmstr_line IN LISTS MMSTR__VERSION_LINES)
  if    (_mmstr_line MATCHES "#define[ \t]+MMVER_MAJOR[ \t]+([0-9]+)")
    set(MMSTR__VERSION_MAJOR ${CMAKE_MATCH_1})
  elseif(_mmstr_line MATCHES "#define[ \t]+MMVER_MINOR[ \t]+([0-9]+)")
    set(MMSTR__VERSION_MINOR ${CMAKE_MATCH_1})
  elseif(_mmstr_line MATCHES "#define[ \t]+MMVER_PATCH[ \t]+([0-9]+)")
    set(MMSTR__VERSION_PATCH ${CMAKE_MATCH_1})
  endif()
endforeach()
if (NOT MMSTR__VERSION_MAJOR MATCHES "^[0-9]+$"
    OR NOT MMSTR__VERSION_MINOR MATCHES "^[0-9]+$"
    OR NOT MMSTR__VERSION_PATCH MATCHES "^[0-9]+$")
  message(FATAL_ERROR
    "Could not parse MMVER_MAJOR/MMVER_MINOR/MMVER_PATCH from include/meme/version.h")
endif()

project(${MMSTR_PROJECT_NAME} VERSION ${MMSTR__VERSION_MAJOR}.${MMSTR__VERSION_MINOR}.${MMSTR__VERSION_PATCH} LANGUAGES C)

# A version bump in the header only reaches the artifact names if CMake is told
# to watch that file; otherwise it takes a manual reconfigure to notice.
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
             "${CMAKE_CURRENT_SOURCE_DIR}/include/meme/version.h")

# enable_testing() must run unconditionally: the guard at the bottom of this
# file registers a placeholder when no test was configured, and that placeholder
# would be invisible to ctest without it.
if (NOT ANDROID)
  enable_testing()
endif()

option(MEMESTRING_SONAME_SUFFIX_ENABLE "Enable soname suffix of meme library" ON)
option(MEMESTRING_BENCHMARK_ENABLE "Enable benchmark of meme library" OFF)
option(MEMESTRING_UNITTEST_ENABLE  "Enable unit test of meme library" OFF)
option(MEMESTRING_TEST_ENABLE "Enable test of meme library" OFF)
option(MEMESTRING_DISABLE_EXCEPTIONS "Build memepp with exceptions disabled (errc code path)" OFF)

if (ANDROID)
  set(MEMESTRING_BENCHMARK_ENABLE OFF)
  set(MEMESTRING_TEST_ENABLE OFF)
  set(MEMESTRING_UNITTEST_ENABLE OFF)
endif()

if (MEMESTRING_DISABLE_EXCEPTIONS)
  add_compile_definitions(MMOPT__EXCEPTION_DISABLED=1)
endif()

set(MMSTR_GIT_HOST "github.com" CACHE STRING "")

set(MMSTR_CATCH2_REPO "catchorg/Catch2" CACHE STRING "")
set(MMSTR_CATCH2_TAG "v2.13.9" CACHE STRING "")

message(STATUS "MEMESTRING_SONAME_SUFFIX_ENABLE: ${MEMESTRING_SONAME_SUFFIX_ENABLE}")
message(STATUS "MEMESTRING_BENCHMARK_ENABLE: ${MEMESTRING_BENCHMARK_ENABLE}")
message(STATUS "MEMESTRING_UNITTEST_ENABLE: ${MEMESTRING_UNITTEST_ENABLE}")

include(CheckCCompilerFlag)

set(FETCHCONTENT_TIMEOUT 120)
set(FETCHCONTENT_QUIET FALSE)

include(FetchContent)

# Configure platform-specific link libraries.
set(LINK_LIBS)
if (ANDROID)
  # The Android NDK supplies the runtime and system libraries.
elseif (NOT WIN32)
  find_package(Threads REQUIRED)
  find_library(MATH_LIBRARY m)
  set(LINK_LIBS Threads::Threads ${CMAKE_DL_LIBS} rt)
  if (MATH_LIBRARY)
    list(APPEND LINK_LIBS ${MATH_LIBRARY})
  endif()
endif()

# 设置编译选项
# set(CMAKE_C_VISIBILITY_PRESET hidden)

# 生成 shared 库
set(SRC_FILES
    src/meme_other.c
    src/meme_string__basics.c
    src/meme_string__stack.c
    src/meme_string_builder.c
    src/meme_impl__string_large.c
    src/meme_impl__string_medium.c
    src/meme_impl__string_small.c
    src/meme_impl__string_user.c
    src/meme_impl__algorithm.c
    src/meme_rune.c
    src/meme_memory.c
    src/meme_utf_converter.c
    src/meme_utf_u8rune.c
    src/meme_utf_u16rune.c
    src/meme_utf_u32rune.c
    src/meme_variable_buffer.c
    src/meme_buffer.c
    src/meme_variant.c
    src/meme_atomic__basics.c
    src/meme_conc_atomic.c
    src/meme_simd_handler.c
    src/meme_searcher.c
)
# Preserve the core source list before unit-test subdirectories reuse the
# feature-local SRC_FILES variable for their own source lists.
set(MMSTR_CORE_SRC_FILES ${SRC_FILES})

add_library(${MMSTR_PROJECT_NAME} SHARED ${SRC_FILES})
target_compile_definitions(${MMSTR_PROJECT_NAME} PRIVATE MEME_OPTION__BUILD_SHARED)
if (ANDROID)
  target_compile_definitions(${MMSTR_PROJECT_NAME} PRIVATE MEME_PLATFORM_ANDROID)
endif()
target_compile_features(${MMSTR_PROJECT_NAME} PRIVATE c_std_11)

target_include_directories(${MMSTR_PROJECT_NAME} PUBLIC include)
target_include_directories(${MMSTR_PROJECT_NAME} PRIVATE 3rdparty/cvector/include include_private)

target_link_libraries(${MMSTR_PROJECT_NAME} PRIVATE ${LINK_LIBS})

set_target_properties(${MMSTR_PROJECT_NAME} PROPERTIES C_VISIBILITY_PRESET hidden)
set_target_properties(${MMSTR_PROJECT_NAME} PROPERTIES POSITION_INDEPENDENT_CODE ON)

if (MSVC)
  target_link_options(${MMSTR_PROJECT_NAME} PRIVATE 
      "/DEF:${CMAKE_CURRENT_SOURCE_DIR}/projects/vs/libmeme_string/export.def")
endif()

if (NOT MSVC)
  # check_c_compiler_flag("-mavx2" MMSTR_COMPILER_SUPPORTS_AVX2)
  # check_c_compiler_flag("-mfpu=neon" MMSTR_COMPILER_SUPPORTS_NEON)

  # if (MMSTR_COMPILER_SUPPORTS_AVX2)
	#   target_compile_options(${MMSTR_PROJECT_NAME} PRIVATE -mavx2)
  #   message(STATUS "Compiler supports AVX2")
  # endif()

  # if (MMSTR_COMPILER_SUPPORTS_NEON)
  #   target_compile_options(${MMSTR_PROJECT_NAME} PRIVATE -mfpu=neon)
  #   message(STATUS "Compiler supports NEON")
  # endif()

endif()

# 设置 rpath
set_target_properties(${MMSTR_PROJECT_NAME} PROPERTIES
    BUILD_WITH_INSTALL_RPATH TRUE
    INSTALL_RPATH "$ORIGIN")

# 设置版本号
# string(TIMESTAMP BUILD_DATE "%Y%m%d%H%M")

if (MEMESTRING_SONAME_SUFFIX_ENABLE)
  set_target_properties(${MMSTR_PROJECT_NAME} PROPERTIES VERSION ${PROJECT_VERSION})
endif()

install(TARGETS ${MMSTR_PROJECT_NAME}
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    )
install(DIRECTORY include/ DESTINATION include)


function(MemeCheckLibraryDirectoryExistOrRemoveCache libdir libname result)
	file(GLOB libfiles CONFIGURE_DEPENDS "${libdir}/*")
	if (NOT EXISTS ${libdir} OR NOT libfiles)
		file(REMOVE_RECURSE ${FETCHCONTENT_BASE_DIR}/${libname}-build)
		file(REMOVE_RECURSE ${FETCHCONTENT_BASE_DIR}/${libname}-subbuild)
		set(${result} FALSE PARENT_SCOPE)
	else()
		list(LENGTH libfiles file_count)
		if (file_count EQUAL 1 AND EXISTS "${libdir}/.git")
			file(REMOVE_RECURSE ${libdir})
			file(REMOVE_RECURSE ${FETCHCONTENT_BASE_DIR}/${libname}-build)
			file(REMOVE_RECURSE ${FETCHCONTENT_BASE_DIR}/${libname}-subbuild)
			set(${result} FALSE PARENT_SCOPE)
		else()
			set(${result} TRUE PARENT_SCOPE)
		endif()
	endif()
endfunction()

if (MEMESTRING_BENCHMARK_ENABLE AND NOT ANDROID)
  set(MMBM_PARENT_HEADER_DIR   ${CMAKE_CURRENT_SOURCE_DIR}/include CACHE PATH "" FORCE)
  set(MMBM_PARENT_LIBRARY_FILE $<TARGET_FILE:${MMSTR_PROJECT_NAME}> CACHE FILEPATH "" FORCE)
  set(MMBM_PARENT_LINKER_FILE  $<TARGET_LINKER_FILE:${MMSTR_PROJECT_NAME}> CACHE FILEPATH "" FORCE)
  set(MMBM_GIT_HOST ${MMSTR_GIT_HOST} CACHE STRING "" FORCE)
  add_subdirectory(test/mmpp_benchmark)
endif()

if (MEMESTRING_TEST_ENABLE AND NOT ANDROID)
  set(MMTEST_PARENT_HEADER_DIR   ${CMAKE_CURRENT_SOURCE_DIR}/include CACHE PATH "" FORCE)
  set(MMTEST_PARENT_LIBRARY_FILE $<TARGET_FILE:${MMSTR_PROJECT_NAME}> CACHE FILEPATH "" FORCE)
  set(MMTEST_PARENT_LINKER_FILE  $<TARGET_LINKER_FILE:${MMSTR_PROJECT_NAME}> CACHE FILEPATH "" FORCE)
  add_subdirectory(test/mego_statvfs_print)

endif()

if (MEMESTRING_UNITTEST_ENABLE AND NOT ANDROID)

  set(MMUT_PARENT_HEADER_DIR   ${CMAKE_CURRENT_SOURCE_DIR}/include CACHE PATH "" FORCE)
  set(MMUT_PARENT_LIBRARY_FILE $<TARGET_FILE:${MMSTR_PROJECT_NAME}> CACHE FILEPATH "" FORCE)
  set(MMUT_PARENT_LINKER_FILE  $<TARGET_LINKER_FILE:${MMSTR_PROJECT_NAME}> CACHE FILEPATH "" FORCE)
  set(MMUT_GIT_HOST ${MMSTR_GIT_HOST} CACHE STRING "" FORCE)

  set(MMSTR_CATCH2_SOURCE_LOCAL_DIR ${CMAKE_CURRENT_SOURCE_DIR}/deps/Catch2-${MMSTR_CATCH2_TAG})
  MemeCheckLibraryDirectoryExistOrRemoveCache(
    ${MMSTR_CATCH2_SOURCE_LOCAL_DIR} catch2 MMSTR_CATCH2_SOURCE_LOCAL_EXISTS)
  if (NOT MMSTR_CATCH2_SOURCE_LOCAL_EXISTS)
    FetchContent_Declare(
      Catch2
      GIT_REPOSITORY https://${MMUT_GIT_HOST}/${MMSTR_CATCH2_REPO}.git
      GIT_TAG ${MMSTR_CATCH2_TAG}
      SOURCE_DIR ${MMSTR_CATCH2_SOURCE_LOCAL_DIR}
      GIT_PROGRESS TRUE
    )
  else()
    FetchContent_Declare(
      Catch2
      SOURCE_DIR ${MMSTR_CATCH2_SOURCE_LOCAL_DIR}
    )
  endif()
  FetchContent_GetProperties(catch2)
  if (NOT catch2_POPULATED)
    FetchContent_MakeAvailable(catch2)
  endif()

  add_subdirectory(unit_test/mmpp_unittest)
  add_subdirectory(unit_test/mmpp_thrd_unittest)
  add_subdirectory(unit_test/meme_atomic_unittest)
  add_subdirectory(unit_test/meme_simd_unittest)
  add_subdirectory(unit_test/meme_unittest)
  add_subdirectory(unit_test/mego_unittest)
  set(MGUT_INTERNAL_FETCHCONTENT OFF) # Reuse the parent's Catch2.
  add_subdirectory(unit_test/mgpp_unittest)
  if (NOT WIN32)
    target_link_libraries(mego_unittest PRIVATE ${LINK_LIBS})
    target_link_libraries(mgpp_unittest PRIVATE Threads::Threads)
  endif()
  if (CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_compile_definitions(mego_unittest PRIVATE _GNU_SOURCE)
  endif()

  # A compiler's default may already be C++17 or later. Compile the two
  # variants in their named modes unless the caller set a standard explicitly.
  if (NOT CMAKE_CXX_STANDARD)
    foreach(std IN ITEMS 14 17)
      set_target_properties(mmpp_unittest_cxx${std} mmpp_thrd_unittest_cxx${std}
                            PROPERTIES CXX_STANDARD ${std} CXX_STANDARD_REQUIRED YES)
    endforeach()
  endif()

  # mmpp_unittest registers its C++14/17 variants in its own directory.
  foreach(suite IN ITEMS meme_unittest meme_atomic_unittest meme_simd_unittest
                         mego_unittest mgpp_unittest
                         mmpp_thrd_unittest_cxx14 mmpp_thrd_unittest_cxx17)
    add_test(NAME ${suite} COMMAND ${suite})
  endforeach()
  # The time conversion fixtures use fixed UTC timestamps across seasons.
  set_tests_properties(mego_unittest PROPERTIES ENVIRONMENT "TZ=UTC0" TIMEOUT 60)
endif()

# ---------------------------------------------------------------------------
# CTest guard
#
# A tree configured without tests still produces a CTestTestfile, but with no
# registered test ctest prints "No tests were found!!!" and exits 0 -- a CI run
# that silently executes nothing.  Register one placeholder that fails on
# purpose and names the switches to pass instead.
#
# MEMESTRING_TEST_ENABLE builds diagnostic programs only.
# ---------------------------------------------------------------------------
if (NOT ANDROID AND NOT MEMESTRING_UNITTEST_ENABLE)
  add_test(NAME tests_not_configured
           COMMAND ${CMAKE_COMMAND} -E echo
                   "No tests were configured. Re-run cmake with -DMEMESTRING_UNITTEST_ENABLE=ON")
  set_tests_properties(tests_not_configured PROPERTIES WILL_FAIL TRUE)
endif()
