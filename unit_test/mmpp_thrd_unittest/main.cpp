#define CATCH_CONFIG_MAIN
#include <catch2/catch.hpp>

#include <memepp/string.hpp>
#include <memepp/convert/std/string.hpp>
#include <memepp/string_view.hpp>

#include <atomic>
#include <cstring>
#include <string>
#include <thread>
#include <vector>

TEST_CASE("shared string views survive a source reset on another thread",
          "[thread_safety][string_view]")
{
    const std::string expected(512, 'x');
    memepp::string source;
    SECTION("large storage") {
        source = memepp::string{expected.data(), static_cast<mmint_t>(expected.size()),
                               memepp::string_storage_t::large};
        REQUIRE(source.storage_type() == memepp::string_storage_t::large);
    }
    SECTION("user storage") {
        source = mm_from(std::string{expected});
        REQUIRE(source.storage_type() == memepp::string_storage_t::user);
    }

    const auto* data = source.data();
    std::atomic<bool> released{false};
    std::atomic<int> matched{0};
    std::vector<std::thread> readers;
    for (int i = 0; i < 8; ++i) {
        // Capture each view before resetting the source. Only the shared
        // block is accessed from the readers.
        readers.emplace_back([&, view = memepp::string_view{source}] {
            while (!released.load())
                std::this_thread::yield();
            if (view.data() == data && view.size() == static_cast<mmint_t>(expected.size()) &&
                std::memcmp(view.data(), expected.data(), expected.size()) == 0)
                ++matched;
        });
    }
    source.reset();
    released = true;
    for (auto& reader : readers)
        reader.join();
    REQUIRE(matched.load() == 8);
}
