#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

namespace vespera {

// Convert JNI UTF-16 code units to standard UTF-8. Unpaired surrogates fail.
bool utf16_to_utf8(const std::uint16_t* input, std::size_t length,
                   std::string& output, std::string& error);

}  // namespace vespera
