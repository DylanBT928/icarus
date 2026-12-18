#pragma once

#include <cstddef>
#include <cstdint>

namespace Font
{
inline constexpr std::size_t width{ 8 };
inline constexpr std::size_t height{ 16 };
inline constexpr std::uint8_t firstChar{ 0x20 };
inline constexpr std::uint8_t lastChar{ 0x7e };

// indexed by ASCII code minus firstChar
// bit 7 is the leftmost pixel of each row
extern const std::uint8_t glyphs[lastChar - firstChar + 1][height];
} // namespace Font
