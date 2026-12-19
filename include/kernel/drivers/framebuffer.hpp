#pragma once

#include <kernel/boot/multiboot2.hpp>

#include <cstddef>
#include <cstdint>

// boot paging identity-maps only the first 4 GiB
inline constexpr std::uintptr_t identityMapEnd{ 1ULL << 32 };

enum class Color : std::uint32_t
{
    DarkRed = 0x762638,
    Red = 0xB23A51,
    LightRed = 0xF24840,

    DarkOrange = 0x8B4B2E,
    Orange = 0xCB7846,
    LightOrange = 0xFFA368,

    DarkYellow = 0x807633,
    Yellow = 0xB9AB4A,
    LightYellow = 0xFFEB62,

    DarkGreen = 0x4C6941,
    Green = 0x789A69,
    LightGreen = 0x80C46F,

    DarkBlue = 0x1D5677,
    Blue = 0x2A7FAC,
    LightBlue = 0x4095FF,

    DarkPurple = 0x5F3E79,
    Purple = 0x9165AA,
    LightPurple = 0xC792E3,

    DarkRose = 0x803642,
    Rose = 0xBC4F5A,
    LightRose = 0xFB5175,

    DarkCyan = 0x2D7067,
    Cyan = 0x44A799,
    LightCyan = 0x52CCBD,

    White = 0xD2D8D9,
    Black = 0x101719,

    DarkGray = 0x525D61,
    Gray = 0x7C8A8F,
    LightGray = 0xA5B1B5,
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
