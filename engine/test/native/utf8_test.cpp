#include "vespera/utf8.hpp"

#include <string>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (false)

int main() {
    const std::uint16_t input[] = {
        0x0041, 0x0627, 0x0644, 0x0639, 0x0631, 0x0628, 0x064a, 0x0629,
        0xd83d, 0xde00
    };
    const std::string expected = "A\xd8\xa7\xd9\x84\xd8\xb9\xd8\xb1\xd8\xa8\xd9\x8a\xd8\xa9\xf0\x9f\x98\x80";
    std::string output;
    std::string error;
    CHECK(vespera::utf16_to_utf8(input, sizeof(input) / sizeof(input[0]), output, error));
    CHECK(output == expected);

    const std::uint16_t embedded_nul[] = {0x0041, 0x0000, 0x0042};
    CHECK(vespera::utf16_to_utf8(embedded_nul, 3, output, error));
    CHECK(output.size() == 3 && output[1] == '\0');

    const std::uint16_t unpaired_high[] = {0xd800};
    CHECK(!vespera::utf16_to_utf8(unpaired_high, 1, output, error));
    CHECK(error == "unpaired high surrogate in JNI string");

    const std::uint16_t invalid_pair[] = {0xd800, 0x0041};
    CHECK(!vespera::utf16_to_utf8(invalid_pair, 2, output, error));

    const std::uint16_t unpaired_low[] = {0xdc00};
    CHECK(!vespera::utf16_to_utf8(unpaired_low, 1, output, error));

    CHECK(vespera::utf16_to_utf8(nullptr, 0, output, error));
    CHECK(output.empty());
    CHECK(!vespera::utf16_to_utf8(nullptr, 1, output, error));
    return 0;
}
