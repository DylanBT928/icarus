#pragma once

#include <kernel/boot/multiboot2.hpp>

#include <cstddef>
#include <cstdint>

// boot paging identity-maps only the first 4 GiB
inline constexpr std::uintptr_t identityMapEnd{ 1ULL << 32 };

enum class Color : std::uint32_t
{
    Black = 0x000000,
    LightGreen = 0x55FF55,
    LightRed = 0xFF5555,
    White = 0xFFFFFF,
};

class Framebuffer
{
  public:
    static bool isSupported(const Multiboot2::FramebufferInfo& info);

    explicit Framebuffer(const Multiboot2::FramebufferInfo& info);

    std::uint32_t pack(Color color) const;
    volatile std::uint32_t* scanline(std::size_t y) const;
    void clear(std::uint32_t pixel) const;

    const std::size_t width;
    const std::size_t height;

  private:
    static std::uint32_t packChannel(std::uint32_t value, Multiboot2::ColorField field);

    volatile std::uint32_t* pixels;
    std::size_t stride; // pixels per scanline, including padding
    Multiboot2::RgbLayout rgb;
};
