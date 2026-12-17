#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace Multiboot2
{
inline constexpr std::uint32_t bootMagic{ 0x36D76289 };

class Information
{
  public:
    explicit Information(std::span<const std::byte> bytes);

    [[nodiscard]] static std::optional<Information> parse(const std::byte* data, std::size_t readableBytes);

    // returns the payload of the first matching tag without its header or padding
    [[nodiscard]] std::optional<std::span<const std::byte>> findTag(std::uint32_t type) const;

  private:
    std::span<const std::byte> bytes;
};
} // namespace Multiboot2
