# Builds the plugin shared library used by mmpp_unittest to exercise
# import_from_dll / export_into_dll across a real module boundary.
#
# The plugin embeds its own static copy of the C core library so that the
# host and plugin use two independent MemeString runtimes (separate globals
# and code).  That is what makes the unload tests meaningful: host objects
# must not depend on the plugin runtime after FreeLibrary/dlclose.
#
# The plugin is built from this subdirectory as a child target of
# mmpp_unittest, and emitted into the same directory as the test executables
# so the loader finds it without extra path juggling.

set(MMPP_PLUGIN_RUNTIME_SOURCES)
foreach(_mmpp_src IN LISTS MMSTR_CORE_SRC_FILES)
  list(APPEND MMPP_PLUGIN_RUNTIME_SOURCES "${CMAKE_SOURCE_DIR}/${_mmpp_src}")
endforeach()

add_library(mmpp_dll_plugin_runtime STATIC ${MMPP_PLUGIN_RUNTIME_SOURCES})
target_compile_definitions(mmpp_dll_plugin_runtime PRIVATE MEME_OPTION__BUILD_STATIC)
if (ANDROID)
  target_compile_definitions(mmpp_dll_plugin_runtime PRIVATE MEME_PLATFORM_ANDROID)
endif()
target_compile_features(mmpp_dll_plugin_runtime PRIVATE c_std_11)
target_include_directories(mmpp_dll_plugin_runtime PRIVATE
  ${CMAKE_SOURCE_DIR}/include
  ${CMAKE_SOURCE_DIR}/include_private
  ${CMAKE_SOURCE_DIR}/3rdparty/cvector/include
)
set_target_properties(mmpp_dll_plugin_runtime PROPERTIES
  C_VISIBILITY_PRESET hidden
  POSITION_INDEPENDENT_CODE ON
)
target_link_libraries(mmpp_dll_plugin_runtime PUBLIC ${LINK_LIBS})

add_library(mmpp_dll_plugin SHARED
  ${CMAKE_CURRENT_SOURCE_DIR}/plugin.c
)

target_compile_features(mmpp_dll_plugin PRIVATE c_std_11)
target_compile_definitions(mmpp_dll_plugin PRIVATE MEME_OPTION__BUILD_STATIC)

target_include_directories(mmpp_dll_plugin PRIVATE
  ${MMUT_PARENT_HEADER_DIR}
)

target_link_libraries(mmpp_dll_plugin PRIVATE
  mmpp_dll_plugin_runtime
)

# Keep the name free of the platform default "lib" prefix so dlsym/LoadLibrary
# lookups are identical on every platform.
set_target_properties(mmpp_dll_plugin PROPERTIES
  PREFIX ""
  OUTPUT_NAME "mmpp_dll_plugin"
)
