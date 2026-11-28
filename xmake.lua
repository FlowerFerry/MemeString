
set_project("meme_string")

set_xmakever("2.6.0")

-- Derive the version from include/meme/version.h (the value mmver_str()
-- reports at runtime) instead of maintaining a second copy in this file.
local _ver_hdr   = io.readfile("include/meme/version.h") or ""
local _ver_major = _ver_hdr:match("#define%s+MMVER_MAJOR%s+(%d+)")
local _ver_minor = _ver_hdr:match("#define%s+MMVER_MINOR%s+(%d+)")
local _ver_patch = _ver_hdr:match("#define%s+MMVER_PATCH%s+(%d+)")
assert(_ver_major and _ver_minor and _ver_patch,
       "cannot parse MMVER_MAJOR/MINOR/PATCH from include/meme/version.h")

set_version(_ver_major .. "." .. _ver_minor .. "." .. _ver_patch, {build = "%Y%m%d%H%M"})

add_rules("mode.debug", "mode.release")

option("memestr_test_enable")
    set_default(false)
    set_showmenu(true)
    set_description("Enable unit test of meme library")
option_end()

option("memestr_benchmark_enable")
    set_default(false)
    set_showmenu(true)
    set_description("Enable benchmark of meme library")
option_end()

option("simd_enable")
    set_default(true)
    set_showmenu(true)
    set_description("Enable SIMD optimizations for meme_string")
option_end()

-- stdc = "c11"
-- set_languages(stdc)

add_includedirs("include", {public = true})

target("meme_string")
    add_defines("MEME_OPTION__BUILD_SHARED")
    set_languages("c11")
    add_includedirs(
        "include_private",
        "3rdparty/cvector/include"
    )
    add_files("src/*.c")
    add_syslinks("pthread", "dl")
    if is_os("windows") ~= true then
        add_syslinks("rt")
        add_cxxflags("-fPIC", "-fexceptions")
        add_ldflags ("-fPIC", "-fexceptions")
    end
    set_kind("shared")
    set_symbols("hidden")
    add_rpathdirs("$ORIGIN")
    if has_config("simd_enable") then
        -- add_cflags("-mavx2", { force = false })
        -- add_cflags("-mfpu=neon", { force = false })
        add_defines("MMOPT__SIMD_DISABLED=0")
    else
        add_defines("MMOPT__SIMD_DISABLED=1")
    end
    -- after_load(function (target)
    --     import("core.project.config")  
    --     import("xmake_check")

    --     if config.get("cc") ~= "cl" then
    --         local supports_avx2 = xmake_check.check_c_compiler_flag("-mavx2")
    --         local supports_neon = xmake_check.check_c_compiler_flag("-mfpu=neon")
    
    --         if supports_avx2 then
    --             target:add("cflags", "-mavx2")
    --             print("Supports AVX2")
    --         end
    
    --         if supports_neon then
    --             target:add("cflags", "-mfpu=neon")
    --             print("Supports NEON")
    --         end
    --     else
    --         print("MSVC compiler detected, skipping AVX2/NEON flag checks")
    --     end
    -- end)
target_end()

target("mmpp_unittest")
    set_kind("binary")
    set_languages("c11", "cxx17")
    add_includedirs(
        "3rdparty/catch2/include"
    )
    add_files("unit_test/mmpp_unittest/*.cpp")
    add_syslinks("pthread", "dl")
    if is_os("windows") ~= true then
        add_syslinks("rt")
    end
    if has_config("test_enable") then
        add_deps("meme_string")
        add_links("meme_string")
    end
    on_load(function (target)
        if has_config("test_enable") then
            target:set("enabled", true)
        else
            target:set("enabled", false)
        end
    end)
    add_rpathdirs("$ORIGIN")
target_end()

target("mmpp_benchmark")
    set_kind("binary")
    set_languages("c11", "cxx17")
    add_files("test/mmpp_benchmark/*.cpp")
    add_syslinks("pthread", "dl")
    if is_os("windows") ~= true then
        add_syslinks("rt")
    end
    if has_config("benchmark_enable") then
        add_deps("meme_string")
        add_links("meme_string")
    end
    on_load(function (target)
        if has_config("benchmark_enable") then
            target:set("enabled", true)
        else
            target:set("enabled", false)
        end
    end)
    add_rpathdirs("$ORIGIN")
target_end()
