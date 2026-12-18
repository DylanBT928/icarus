#include <kernel/boot/multiboot2.hpp>

namespace
{
constexpr std::size_t infoHeaderSize{ 8 };
constexpr std::size_t tagHeaderSize{ 8 };
constexpr std::size_t tagAlignment{ 8 };
constexpr std::uint32_t endTag{ 0 };
constexpr std::uint32_t framebufferTag{ 8 };
constexpr std::size_t framebufferCommonSize{ 24 }; // common payload ends with 2 reserved bytes after the mode type
constexpr std::size_t rgbLayoutSize{ 6 };

std::uint8_t readU8(const std::byte* data)
{
    return std::to_integer<std::uint8_t>(*data);
}

std::uint32_t readU32(const std::byte* data)
{
    return (std::to_integer<std::uint32_t>(data[0])) |
           (std::to_integer<std::uint32_t>(data[1]) << 8) |
           (std::to_integer<std::uint32_t>(data[2]) << 16) |
           (std::to_integer<std::uint32_t>(data[3]) << 24);
}

std::uint64_t readU64(const std::byte* data)
{
    return readU32(data) | (static_cast<std::uint64_t>(readU32(data + 4)) << 32);
}

bool fits(Multiboot2::ColorField field, std::uint8_t bitsPerPixel)
{
    return field.size != 0 && field.position + field.size <= bitsPerPixel;
}

bool overlaps(Multiboot2::ColorField a, Multiboot2::ColorField b)
{
    return a.position < b.position + b.size && b.position < a.position + a.size;
}

std::size_t paddedSize(std::size_t size)
{
    return (size + tagAlignment - 1) & ~(tagAlignment - 1);
}
} // namespace

Multiboot2::Information::Information(std::span<const std::byte> bytes)
    : bytes{ bytes }
{
}

std::optional<Multiboot2::Information> Multiboot2::Information::parse(const std::byte* data, std::size_t readableBytes)
{
    if (data == nullptr || readableBytes < infoHeaderSize ||
        reinterpret_cast<std::uintptr_t>(data) % tagAlignment != 0)
    {
        return std::nullopt;
    }

    const std::size_t totalSize{ readU32(data) };
    if (totalSize < infoHeaderSize + tagHeaderSize || totalSize > readableBytes || totalSize % tagAlignment != 0)
    {
        return std::nullopt;
    }

    for (std::size_t offset{ infoHeaderSize }; offset < totalSize;)
    {
        const auto* tag{ data + offset };
        const std::size_t remaining{ totalSize - offset };
        const auto type{ readU32(tag) };
        const std::size_t size{ readU32(tag + sizeof(type)) };
        if (size < tagHeaderSize || size > remaining)
        {
            return std::nullopt;
        }

        if (type == endTag)
        {
            if (size == tagHeaderSize && size == remaining)
            {
                return Information{ std::span{ data, totalSize } };
            }
            return std::nullopt;
        }

        offset += paddedSize(size);
    }

    return std::nullopt;
}

std::optional<std::span<const std::byte>> Multiboot2::Information::findTag(std::uint32_t type) const
{
    for (std::size_t offset{ infoHeaderSize }; offset < bytes.size();)
    {
        const auto* tag{ bytes.data() + offset };
        const auto tagType{ readU32(tag) };
        const std::size_t size{ readU32(tag + sizeof(tagType)) };
        if (tagType == endTag)
        {
            break;
        }
        if (tagType == type)
        {
            return std::span{ tag + tagHeaderSize, size - tagHeaderSize };
        }
        offset += paddedSize(size);
    }

    return std::nullopt;
}

std::optional<Multiboot2::FramebufferInfo> Multiboot2::Information::framebuffer() const
{
    const auto payload{ findTag(framebufferTag) };
    if (!payload || payload->size() < framebufferCommonSize)
    {
        return std::nullopt;
    }

    const auto* data{ payload->data() };
    FramebufferInfo info{ .physicalAddress = readU64(data),
                          .pitch = readU32(data + 8),
                          .width = readU32(data + 12),
                          .height = readU32(data + 16),
                          .bitsPerPixel = readU8(data + 20),
                          .type = static_cast<FramebufferType>(readU8(data + 21)),
                          .rgb = std::nullopt };
    if (info.width == 0 || info.height == 0 || info.bitsPerPixel == 0 ||
        static_cast<std::uint64_t>(info.pitch) * 8 < static_cast<std::uint64_t>(info.width) * info.bitsPerPixel)
    {
        return std::nullopt;
    }

    switch (info.type)
    {
    case FramebufferType::Indexed:
    case FramebufferType::EgaText:
        return info;
    case FramebufferType::RGB:
        break;
    default:
        return std::nullopt;
    }

    if (payload->size() < framebufferCommonSize + rgbLayoutSize)
    {
        return std::nullopt;
    }

    const auto* color{ data + framebufferCommonSize };
    const RgbLayout rgb{ .red = { readU8(color), readU8(color + 1) },
                         .green = { readU8(color + 2), readU8(color + 3) },
                         .blue = { readU8(color + 4), readU8(color + 5) } };
    if (!fits(rgb.red, info.bitsPerPixel) || !fits(rgb.green, info.bitsPerPixel) ||
        !fits(rgb.blue, info.bitsPerPixel) || overlaps(rgb.red, rgb.green) ||
        overlaps(rgb.red, rgb.blue) || overlaps(rgb.green, rgb.blue))
    {
        return std::nullopt;
    }

    info.rgb = rgb;
    return info;
}
