#include "multiboot2.hpp"

namespace
{
constexpr std::size_t infoHeaderSize{ 8 };
constexpr std::size_t tagHeaderSize{ 8 };
constexpr std::size_t tagAlignment{ 8 };
constexpr std::uint32_t endTag{ 0 };

std::uint32_t readU32(const std::byte* data)
{
    return (std::to_integer<std::uint32_t>(data[0])) |
           (std::to_integer<std::uint32_t>(data[1]) << 8) |
           (std::to_integer<std::uint32_t>(data[2]) << 16) |
           (std::to_integer<std::uint32_t>(data[3]) << 24);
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
