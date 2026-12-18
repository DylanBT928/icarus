#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace Multiboot2
{
inline constexpr std::uint32_t bootMagic{ 0x36D76289 };

enum class FramebufferType : std::uint8_t
{
    Indexed = 0,
    RGB = 1,
    EgaText = 2
};

struct ColorField
{
    std::uint8_t position;
    std::uint8_t size;
};

struct RgbLayout
{
    ColorField red;
    ColorField green;
    ColorField blue;
};

struct FramebufferInfo
{
    std::uint64_t physicalAddress;
    std::uint32_t pitch; // bytes per row
    std::uint32_t width;
    std::uint32_t height;
    std::uint8_t bitsPerPixel;
    FramebufferType type;
    std::optional<RgbLayout> rgb;
};

class Information
{
  public:
    explicit Information(std::span<const std::byte> bytes);

    [[nodiscard]] static std::optional<Information> parse(const std::byte* data, std::size_t readableBytes);

    // returns the payload of the first matching tag without its header or padding
    [[nodiscard]] std::optional<std::span<const std::byte>> findTag(std::uint32_t type) const;

    // retrieves the common fields and the RGB channel layout
    [[nodiscard]] std::optional<FramebufferInfo> framebuffer() const;

  private:
    std::span<const std::byte> bytes;
};
} // namespace Multiboot2
