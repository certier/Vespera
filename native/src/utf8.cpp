#include "vespera/utf8.hpp"

#include <utility>

namespace vespera {
namespace {

void append_utf8(std::string& output, std::uint32_t code_point) {
    if (code_point <= 0x7f) {
        output.push_back(static_cast<char>(code_point));
    } else if (code_point <= 0x7ff) {
        output.push_back(static_cast<char>(0xc0 | (code_point >> 6)));
        output.push_back(static_cast<char>(0x80 | (code_point & 0x3f)));
    } else if (code_point <= 0xffff) {
        output.push_back(static_cast<char>(0xe0 | (code_point >> 12)));
        output.push_back(static_cast<char>(0x80 | ((code_point >> 6) & 0x3f)));
        output.push_back(static_cast<char>(0x80 | (code_point & 0x3f)));
    } else {
        output.push_back(static_cast<char>(0xf0 | (code_point >> 18)));
        output.push_back(static_cast<char>(0x80 | ((code_point >> 12) & 0x3f)));
        output.push_back(static_cast<char>(0x80 | ((code_point >> 6) & 0x3f)));
        output.push_back(static_cast<char>(0x80 | (code_point & 0x3f)));
    }
}

}  // namespace

bool utf16_to_utf8(const std::uint16_t* input, std::size_t length,
                   std::string& output, std::string& error) {
    if (input == nullptr && length != 0) {
        error = "UTF-16 input is null";
        return false;
    }

    std::string converted;
    converted.reserve(length);
    for (std::size_t index = 0; index < length; ++index) {
        std::uint32_t code_point = input[index];
        if (code_point >= 0xd800 && code_point <= 0xdbff) {
            if (index + 1 >= length) {
                error = "unpaired high surrogate in JNI string";
                return false;
            }
            const std::uint32_t low = input[index + 1];
            if (low < 0xdc00 || low > 0xdfff) {
                error = "high surrogate is not followed by a low surrogate";
                return false;
            }
            code_point = 0x10000 + ((code_point - 0xd800) << 10) + (low - 0xdc00);
            ++index;
        } else if (code_point >= 0xdc00 && code_point <= 0xdfff) {
            error = "unpaired low surrogate in JNI string";
            return false;
        }
        append_utf8(converted, code_point);
    }

    output = std::move(converted);
    return true;
}

}  // namespace vespera
