#include "font.hpp"
#include "multiboot2.hpp"

#include <cstddef>
#include <cstdint>

// boot paging identity-maps only the first 4 GiB
constexpr std::uintptr_t identityMapEnd{ 1ULL << 32 };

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
    static bool isSupported(const Multiboot2::FramebufferInfo& info)
    {
        return info.type == Multiboot2::FramebufferType::RGB &&
               info.rgb != std::nullopt &&
               info.bitsPerPixel == 32 &&
               info.width >= Font::width &&
               info.height >= Font::height &&
               info.pitch % sizeof(std::uint32_t) == 0 &&
               info.physicalAddress % alignof(std::uint32_t) == 0 &&
               info.physicalAddress != 0 &&
               info.physicalAddress < identityMapEnd &&
               static_cast<std::uint64_t>(info.pitch) * info.height <= identityMapEnd - info.physicalAddress;
    }

    explicit Framebuffer(const Multiboot2::FramebufferInfo& info)
        : width{ info.width },
          height{ info.height },
          pixels{ reinterpret_cast<volatile std::uint32_t*>(info.physicalAddress) },
          stride{ info.pitch / sizeof(std::uint32_t) },
          rgb{ *info.rgb }
    {
    }

    std::uint32_t pack(Color color) const
    {
        const auto value{ static_cast<std::uint32_t>(color) };
        return packChannel(value >> 16, rgb.red) |
               packChannel((value >> 8) & 0xFF, rgb.green) |
               packChannel(value & 0xFF, rgb.blue);
    }

    volatile std::uint32_t* scanline(std::size_t y) const
    {
        return pixels + y * stride;
    }

    void clear(std::uint32_t pixel) const
    {
        for (std::size_t y{}; y < height; ++y)
        {
            auto* line{ scanline(y) };
            for (std::size_t x{}; x < width; ++x)
            {
                line[x] = pixel;
            }
        }
    }

    const std::size_t width;
    const std::size_t height;

  private:
    static std::uint32_t packChannel(std::uint32_t value, Multiboot2::ColorField field)
    {
        const auto maxValue{ (std::uint64_t{ 1 } << field.size) - 1 };
        return static_cast<std::uint32_t>(((value * maxValue + 127) / 255) << field.position);
    }

    volatile std::uint32_t* pixels;
    std::size_t stride; // pixels per scanline, including padding
    Multiboot2::RgbLayout rgb;
};

class Terminal
{
  public:
    explicit Terminal(const Framebuffer& framebuffer)
        : framebuffer{ framebuffer },
          columns{ framebuffer.width / Font::width },
          rows{ framebuffer.height / Font::height },
          foreground{ framebuffer.pack(Color::White) },
          background{ framebuffer.pack(Color::Black) }
    {
        framebuffer.clear(background);
    }

    void setColor(Color color)
    {
        foreground = framebuffer.pack(color);
    }

    void putChar(char c)
    {
        if (c == '\n')
        {
            nextLine();
            return;
        }

        auto code{ static_cast<std::uint8_t>(c) };
        if (code < Font::firstChar || code > Font::lastChar)
        {
            code = '?';
        }

        const auto& glyph{ Font::glyphs[code - Font::firstChar] };
        for (std::size_t y{}; y < Font::height; ++y)
        {
            auto* line{ framebuffer.scanline(row * Font::height + y) + col * Font::width };
            for (std::size_t x{}; x < Font::width; ++x)
            {
                line[x] = (glyph[y] & (0x80u >> x)) != 0 ? foreground : background;
            }
        }

        if (++col == columns)
        {
            nextLine();
        }
    }

    void writeString(const char* str)
    {
        for (; *str != '\0'; ++str)
        {
            putChar(*str);
        }
    }

  private:
    void nextLine()
    {
        col = 0;
        if (++row == rows)
        {
            row = 0;
        }
    }

    const Framebuffer& framebuffer;
    std::size_t columns;
    std::size_t rows;
    std::size_t row{};
    std::size_t col{};
    std::uint32_t foreground;
    std::uint32_t background;
};

extern "C" void kernel_main(std::uint32_t magic, std::uintptr_t multibootInfo)
{
    if (magic != Multiboot2::bootMagic || multibootInfo >= identityMapEnd)
    {
        return;
    }

    const auto bootInfo{
        Multiboot2::Information::parse(reinterpret_cast<const std::byte*>(multibootInfo),
                                       identityMapEnd - multibootInfo)
    };
    if (!bootInfo)
    {
        return;
    }

    const auto info{ bootInfo->framebuffer() };
    if (!info || !Framebuffer::isSupported(*info))
    {
        return;
    }

    const Framebuffer framebuffer{ *info };
    Terminal terminal{ framebuffer };

    terminal.writeString("for he knew to");
    terminal.setColor(Color::LightGreen);
    terminal.writeString(" fall ");
    terminal.setColor(Color::White);
    terminal.writeString("means to once have ");
    terminal.setColor(Color::LightRed);
    terminal.writeString("soared\n");
    terminal.setColor(Color::White);

    terminal.writeString("welcome to icarus\n");
}
