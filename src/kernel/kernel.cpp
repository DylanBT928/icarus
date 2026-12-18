#include <kernel/boot/multiboot2.hpp>
#include <kernel/console/terminal.hpp>
#include <kernel/drivers/framebuffer.hpp>

#include <cstddef>
#include <cstdint>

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
