#include <benchmark/benchmark.h>
#include <meme/utf/converter.h>
#include <string>

namespace {

void validate(benchmark::State& state, const std::string& input, mmint_t expected)
{
    const auto data = reinterpret_cast<const mmbyte_t*>(input.data());
    const auto size = static_cast<mmint_t>(input.size());
    if (mmutf_u8valid(data, size) != expected) {
        state.SkipWithError("incorrect valid UTF-8 prefix");
        return;
    }
    for (auto _ : state)
        benchmark::DoNotOptimize(mmutf_u8valid(data, size));
    state.SetBytesProcessed(state.iterations() * size);
}

void Utf8_ValidateAscii(benchmark::State& state)
{
    const std::string input(static_cast<size_t>(state.range(0)), 'a');
    validate(state, input, state.range(0));
}
BENCHMARK(Utf8_ValidateAscii)->Arg(8)->Arg(15)->Arg(16)->Arg(17)->Arg(31)
    ->Arg(32)->Arg(33)->Arg(88)->Arg(4096)->Arg(65536)->Arg(32 << 20);

void Utf8_ValidateMixed(benchmark::State& state)
{
    const auto stride = static_cast<size_t>(state.range(0));
    const std::string group = std::string(stride - 7, 'A') + "\xE4\xB8\xAD\xF0\x9F\x98\x80";
    std::string input;
    while (input.size() < 65536)
        input += group;
    validate(state, input, static_cast<mmint_t>(input.size()));
}
BENCHMARK(Utf8_ValidateMixed)->Arg(8)->Arg(64)->Arg(4096);

void Utf8_ValidateMultibyte(benchmark::State& state)
{
    const std::string groups[] = { "\xC3\xA9", "\xE4\xB8\xAD", "\xF0\x9F\x98\x80" };
    const auto& group = groups[state.range(0) - 2];
    std::string input;
    while (input.size() < 65536)
        input += group;
    validate(state, input, static_cast<mmint_t>(input.size()));
}
BENCHMARK(Utf8_ValidateMultibyte)->Arg(2)->Arg(3)->Arg(4);

void Utf8_ValidateTruncated(benchmark::State& state)
{
    const auto n = static_cast<size_t>(state.range(0));
    const std::string input = std::string(n, 'x') + "\xF0\x9F";
    validate(state, input, state.range(0));
}
BENCHMARK(Utf8_ValidateTruncated)->Arg(15)->Arg(31)->Arg(65534);

} // namespace
