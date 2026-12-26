# MemeString

A string library that is expected to span dynamic libraries

---

MemeString is a C11 string library built around a small, self-describing stack
handle (`mmstrstk_t`, 24 bytes on 64-bit) that can safely cross a dynamic-library
boundary, plus a header-only C++ wrapper layer (`memepp/`) that mirrors the
`std::string` interface.

The version lives in `include/meme/version.h` — that is the value `mmver_str()`
reports at runtime, and the CMake build reads it from there, so the artifact name
and the runtime string cannot drift apart.

## Requirements

- A C11 compiler (GCC, Clang, or MSVC 2019+)
- CMake ≥ 3.14
- Optional: Ninja

## Build with CMake

```bash
# Library only (no tests are compiled)
cmake -B build
cmake --build build

# Library and unit tests (CMake 3.20+ and a C++17 compiler)
cmake -B build-tests -G Ninja -DMEMESTRING_UNITTEST_ENABLE=ON
cmake --build build-tests
```

| Option | Default | Effect |
| --- | --- | --- |
| `MEMESTRING_UNITTEST_ENABLE` | `OFF` | Builds the unit tests and registers them with CTest |
| `MEMESTRING_TEST_ENABLE` | `OFF` | Builds the `test/mego_statvfs_print` diagnostic program |
| `MEMESTRING_BENCHMARK_ENABLE` | `OFF` | Builds `test/mmpp_benchmark` |
| `MEMESTRING_SONAME_SUFFIX_ENABLE` | `ON` | Sets the shared library's `VERSION` property (artifact name / SONAME) |
| `MEMESTRING_DISABLE_EXCEPTIONS` | `OFF` | Builds `memepp` in the `errc` (no-exception) mode |

With `MEMESTRING_DISABLE_EXCEPTIONS=OFF`, failure-reporting `memepp` APIs such as
`string::concat`, `string::replace` and the `trim_*` family are not `noexcept`:
a non-zero `mgec_t` from the C layer is raised through `throw_errc()` as
`bad_alloc` / `errc_except` and can be caught by the caller. With `ON`,
`throw_errc()` is compiled out, those APIs keep their `noexcept` specification
and report failure through the returned empty object plus `errc()`.

The first configure needs to fetch **Catch2 v2.13.9** and **minunit**. If
`deps/Catch2-v2.13.9` and `unit_test/meme_atomic_unittest/deps/minunit` are already
populated, configure offline with `-DFETCHCONTENT_FULLY_DISCONNECTED=ON`.

## Tests

```bash
ctest --test-dir build-tests --output-on-failure
```

The nine CTest entries cover the C API, atomic operations, SIMD, the C and C++
utility libraries, and both the C++ wrapper and concurrency suites in C++14
and C++17. The wrapper suite loads a separate plugin to test DLL imports,
exports and object lifetimes after unload. The compatibility executable
`mmpp_unittest` uses the same sources as the C++17 suite and runs only when
invoked directly.

For multi-configuration generators, use the same configuration when building
and testing, e.g. `cmake --build build-tests --config Release` and
`ctest --test-dir build-tests -C Release --output-on-failure`.

A tree configured without tests still produces a ctest file, but a single
placeholder named `tests_not_configured` fails and prints the switches to pass —
without it `ctest` would print "No tests were found!!!" and exit 0, which looks
like a green run that executed nothing.

## Minimal usage

C:

```c
#include <meme/string.h>

mmstrstk_t s;
mmstrstk_init(&s);                    /* empty small string */
mmstrstk_init_by_u8(&s, "hello", 5);  /* or build from bytes */
printf("%d\n", (int)MemeString_byteSize((mmstr_cptr_t)(void*)&s));
mmstrstk_uninit(&s);                  /* always pair with an init/assign */
```

C++:

```cpp
#include <memepp/string.hpp>

memepp::string s = "hello";
s = s + " world";             // operator+ returns a new string
auto pos = s.find("world");   // 6
```

## Directory layout

| Path | Contents |
| --- | --- |
| `src/` | C implementation |
| `include/meme/` | Public C API |
| `include/memepp/` | C++ wrapper layer (header-only) |
| `include_private/` | Internal implementation headers |
| `include/mego/`, `include/megopp/` | Utility layer (predef macros, threads, memory, errors) |
| `unit_test/` | Unit tests (five targets) |
| `test/` | Extra test programs and benchmarks (off by default) |
| `docs/` | Design notes and reports |

`AGENTS.md` describes the architecture and the DLL-boundary contract in depth.

## License

MIT — see [LICENSE](LICENSE).

