#include <kernel/drivers/framebuffer.hpp>

#include <kernel/console/font.hpp>

bool Framebuffer::isSupported(const Multiboot2::FramebufferInfo& info)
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

Framebuffer::Framebuffer(const Multiboot2::FramebufferInfo& info)
    : width{ info.width },
      height{ info.height },
      pixels{ reinterpret_cast<volatile std::uint32_t*>(info.physicalAddress) },
      stride{ info.pitch / sizeof(std::uint32_t) },
      rgb{ *info.rgb }
{
}

std::uint32_t Framebuffer::pack(Color color) const
{
    const auto value{ static_cast<std::uint32_t>(color) };
    return packChannel(value >> 16, rgb.red) |
           packChannel((value >> 8) & 0xFF, rgb.green) |
           packChannel(value & 0xFF, rgb.blue);
}

volatile std::uint32_t* Framebuffer::scanline(std::size_t y) const
{
    return pixels + y * stride;
}

void Framebuffer::clear(std::uint32_t pixel) const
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

std::uint32_t Framebuffer::packChannel(std::uint32_t value, Multiboot2::ColorField field)
{
    const auto maxValue{ (std::uint64_t{ 1 } << field.size) - 1 };
    return static_cast<std::uint32_t>(((value * maxValue + 127) / 255) << field.position);
}
