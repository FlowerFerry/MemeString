#include <catch2/catch.hpp>

#include <memepp/string.hpp>
#include <memepp/string_builder.hpp>
#include <memepp/buffer.hpp>
#include <memepp/variable_buffer.hpp>
#include <memepp/variant.hpp>
#include <memepp/varts.hpp>

#include <meme/string.h>

#include <thread>
#include <vector>
#include <atomic>
#include <cstring>

// ============================================================================
// Thread safety tests for concurrent copy operations.
//
// These tests verify the thread safety guarantees documented in AGENTS.md:
// - Concurrent copy from same source is thread-safe
// - Large/user storage uses atomic refcount
// - Source remains valid after all copies are destroyed
// - User storage destructor is called exactly once
// ============================================================================

namespace {

// Catch2 v2 assertions must stay on the test thread. Start the readers
// together and keep their results separate until all copies are destroyed.
template<class T, class Check>
void check_concurrent_copies(const T& source, Check matches)
{
    constexpr int kThreads = 8;
    constexpr int kIterations = 100;
    int completed[kThreads]{};
    std::atomic<int> ready{0};
    std::vector<std::thread> workers;
    for (int t = 0; t < kThreads; ++t) {
        workers.emplace_back([&, t] {
            ++ready;
            while (ready.load() != kThreads)
                std::this_thread::yield();
            for (int i = 0; i < kIterations; ++i) {
                T constructed{source};
                T assigned;
                assigned = source;
                if (!matches(constructed) || !matches(assigned))
                    break;
                ++completed[t];
            }
        });
    }
    for (auto& worker : workers)
        worker.join();
    for (int t = 0; t < kThreads; ++t) {
        CAPTURE(t);
        REQUIRE(completed[t] == kIterations);
    }
}

// Long payload to force large storage (> medium limit of 200 bytes)
const char kLongPayload[] =
    "012345678901234567890123456789012345678901234567890123456789"
    "012345678901234567890123456789012345678901234567890123456789"
    "012345678901234567890123456789012345678901234567890123456789"
    "012345678901234567890123456789012345678901234567890123456789"
    "012345678901234567890123456789012345678901234567890123456789";

const size_t kLongPayloadLen = sizeof(kLongPayload) - 1;

// User storage payload
struct UserPayload {
    char* data;
    size_t size;
};

void user_payload_destructor(void* p) {
    auto* payload = static_cast<UserPayload*>(p);
    delete[] payload->data;
    delete payload;
}

const char* user_payload_data(const void* p) {
    return static_cast<const UserPayload*>(p)->data;
}

size_t user_payload_size(const void* p) {
    return static_cast<const UserPayload*>(p)->size;
}

} // anonymous namespace

// ============================================================================
// string tests
// ============================================================================

// Global counter for tracking destructor calls in user storage tests
static std::atomic<int> g_user_destroy_count{0};

static void user_string_destructor(void* p) {
    g_user_destroy_count++;
    user_payload_destructor(p);
}

TEST_CASE("memepp::string concurrent copies have independent small and medium storage",
          "[thread_safety][string]")
{
    using storage = memepp::string_storage_t;
    for (const auto tier : {storage::small, storage::medium}) {
        CAPTURE(tier);
        const mmint_t length = tier == storage::small ? 5 : 64;
        const memepp::string source{kLongPayload, length, tier};
        REQUIRE(source.storage_type() == tier);
        check_concurrent_copies(source, [&](memepp::string& copy) {
            if (copy.data() == source.data() || copy.size() != length ||
                std::memcmp(copy.data(), kLongPayload, length) != 0)
                return false;
            copy.reset();
            return copy.empty() && source.size() == length;
        });
        REQUIRE(source.storage_type() == tier);
        REQUIRE(source.size() == length);
        REQUIRE(std::memcmp(source.data(), kLongPayload, length) == 0);
    }
}

TEST_CASE("memepp::string concurrent copy — large storage", "[thread_safety][string]")
{
    // Create shared source with large storage
    memepp::string source{kLongPayload, static_cast<mmint_t>(kLongPayloadLen),
                          memepp::string_storage_t::large};
    REQUIRE(source.storage_type() == memepp::string_storage_t::large);

    check_concurrent_copies(source, [&](const memepp::string& copy) {
        return copy == source && copy.size() == source.size() && copy.data() == source.data();
    });

    // Verify source is still valid
    REQUIRE(source.size() == static_cast<mmint_t>(kLongPayloadLen));
    REQUIRE(source.storage_type() == memepp::string_storage_t::large);
}

TEST_CASE("memepp::string concurrent copy — user storage destructor", "[thread_safety][string]")
{
    g_user_destroy_count = 0;

    {
        // Create user storage source using C API
        auto* payload = new UserPayload;
        payload->data = new char[sizeof(kLongPayload)];
        std::memcpy(payload->data, kLongPayload, sizeof(kLongPayload));
        payload->size = kLongPayloadLen;

        mmstrstk_t raw;
        REQUIRE(mmstrstk_init_by_user_v0(&raw, MMSTR__OBJ_SIZE, payload,
            user_string_destructor, user_payload_data, user_payload_size) == 0);

        memepp::string source{std::move(raw)};
        REQUIRE(source.storage_type() == memepp::string_storage_t::user);

        check_concurrent_copies(source, [&](const memepp::string& copy) {
            return copy == source && copy.data() == source.data();
        });

        // Source should still be valid
        REQUIRE(g_user_destroy_count.load() == 0);
        REQUIRE(source.storage_type() == memepp::string_storage_t::user);
        REQUIRE(source.size() == static_cast<mmint_t>(kLongPayloadLen));

        // source destructor will be called here
    }

    // Destructor should be called exactly once (when source is destroyed)
    REQUIRE(g_user_destroy_count == 1);
}

// ============================================================================
// buffer tests
// ============================================================================

TEST_CASE("memepp::buffer concurrent copy — large storage", "[thread_safety][buffer]")
{
    // Create shared source with large storage
    const uint8_t data[] = {0xDE, 0xAD, 0xBE, 0xEF, 0x01, 0x02, 0x03, 0x04};
    memepp::buffer source{data, sizeof(data), memepp::buffer_storage_t::large};
    REQUIRE(source.storage_type() == memepp::buffer_storage_t::large);

    check_concurrent_copies(source, [&](const memepp::buffer& copy) {
        return copy == source && copy.size() == source.size() && copy.data() == source.data();
    });

    // Verify source is still valid
    REQUIRE(source.size() == sizeof(data));
    REQUIRE(source.storage_type() == memepp::buffer_storage_t::large);
}

TEST_CASE("memepp::variable_buffer concurrent copies can be modified independently",
          "[thread_safety][variable_buffer]")
{
    for (mmint_t length : {5, 128}) {
        CAPTURE(length);
        const memepp::variable_buffer source{length, 0xA5};
        REQUIRE(source.size() == length);
        check_concurrent_copies(source, [&](memepp::variable_buffer& copy) {
            if (copy.data() == source.data() || copy != source || copy.size() != length)
                return false;
            copy[0] = 0;
            copy.push_back(0xFF);
            return copy.size() == length + 1 && copy.front() == 0 && copy.back() == 0xFF &&
                   source.size() == length && source.front() == 0xA5;
        });
        REQUIRE(source.size() == length);
        REQUIRE(source.count(0xA5) == length);
    }
}

// ============================================================================
// variant tests
// ============================================================================

TEST_CASE("memepp::variant concurrent copy — string payload", "[thread_safety][variant]")
{
    // Create variant with string payload
    memepp::string str{kLongPayload, static_cast<mmint_t>(kLongPayloadLen),
                       memepp::string_storage_t::large};
    memepp::variant source{str};
    REQUIRE(source.is_type(memepp::meta::typid::string));

    check_concurrent_copies(source, [&](const memepp::variant& copy) {
        return copy.is_type(memepp::meta::typid::string) &&
               copy.get_or<memepp::string>() == str;
    });

    // Verify source is still valid
    REQUIRE(source.is_type(memepp::meta::typid::string));
    REQUIRE(source.get_or<memepp::string>().size() == static_cast<mmint_t>(kLongPayloadLen));
}

TEST_CASE("memepp::variant concurrent copy — buffer payload", "[thread_safety][variant]")
{
    // Create variant with buffer payload
    const uint8_t data[] = {0xDE, 0xAD, 0xBE, 0xEF, 0x01, 0x02, 0x03, 0x04};
    memepp::buffer buf{data, sizeof(data), memepp::buffer_storage_t::large};
    memepp::variant source{buf};
    REQUIRE(source.is_type(memepp::meta::typid::buffer));

    check_concurrent_copies(source, [&](const memepp::variant& copy) {
        return copy.is_type(memepp::meta::typid::buffer) &&
               copy.get_or<memepp::buffer>() == buf;
    });

    // Verify source is still valid
    REQUIRE(source.is_type(memepp::meta::typid::buffer));
    REQUIRE(source.get_or<memepp::buffer>().size() == sizeof(data));
}

// ============================================================================
// varts tests
// ============================================================================

TEST_CASE("memepp::varts concurrent copy", "[thread_safety][varts]")
{
    // Create varts with string payload
    memepp::string str{kLongPayload, static_cast<mmint_t>(kLongPayloadLen),
                       memepp::string_storage_t::large};
    memepp::variant var{str};
    memepp::varts source{var, 1700000000LL, static_cast<int8_t>(42)};

    REQUIRE(source.timestamp() == 1700000000LL);
    REQUIRE(source.userdata() == 42);
    REQUIRE(source.var().is_type(memepp::meta::typid::string));

    check_concurrent_copies(source, [&](const memepp::varts& copy) {
        return copy.timestamp() == source.timestamp() && copy.userdata() == source.userdata() &&
               copy.var().is_type(memepp::meta::typid::string) &&
               copy.var().get_or<memepp::string>() == str;
    });

    // Verify source is still valid
    REQUIRE(source.timestamp() == 1700000000LL);
    REQUIRE(source.userdata() == 42);
    REQUIRE(source.var().is_type(memepp::meta::typid::string));
    REQUIRE(source.var().get_or<memepp::string>().size() == static_cast<mmint_t>(kLongPayloadLen));
}

// ============================================================================
// string_builder tests
// ============================================================================

TEST_CASE("memepp::string_builder concurrent generate — const method",
          "[thread_safety][string_builder]")
{
    // Several parts so generate() has real work to do.
    memepp::string_builder builder;
    builder += "part_one_";
    builder += "part_two_";
    builder += "part_three_";
    builder += "part_four_";

    const std::string expected = "part_one_part_two_part_three_part_four_";
    REQUIRE(builder.generate() == memepp::string{ expected.c_str() });

    constexpr int kThreads    = 8;
    constexpr int kIterations = 100;

    std::vector<std::thread> threads;
    std::atomic<int>  success_count{ 0 };
    std::atomic<bool> mismatched{ false };

    for (int t = 0; t < kThreads; ++t) {
        threads.emplace_back([&]() {
            for (int i = 0; i < kIterations; ++i) {
                // generate() is const: no thread writes to the builder, so this
                // exercises concurrent const reads of the shared parts vector.
                memepp::string out = builder.generate();

                if (out != memepp::string{ expected.c_str() } ||
                    out.size() != static_cast<mmint_t>(expected.size()))
                {
                    mismatched = true;
                }
                success_count++;
            }
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    REQUIRE(mismatched == false);
    REQUIRE(success_count == kThreads * kIterations);

    // The builder must be unchanged and still usable.
    REQUIRE(builder.generate() == memepp::string{ expected.c_str() });
    REQUIRE(builder.empty() == false);
}
