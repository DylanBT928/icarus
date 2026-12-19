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

    // terminal.writeString("for he knew to");
    // terminal.setColor(Color::LightGreen);
    // terminal.writeString(" fall ");
    // terminal.setColor(Color::White);
    // terminal.writeString("means to once have ");
    // terminal.setColor(Color::LightRed);
    // terminal.writeString("soared\n");
    // terminal.setColor(Color::White);
    //
    // terminal.writeString("welcome to icarus\n");

    terminal.setColor(Color::DarkRed);
    terminal.writeString("Dark red\n");
    terminal.setColor(Color::Red);
    terminal.writeString("Red\n");
    terminal.setColor(Color::LightRed);
    terminal.writeString("Light red\n");

    terminal.setColor(Color::DarkOrange);
    terminal.writeString("Dark orange\n");
    terminal.setColor(Color::Orange);
    terminal.writeString("Orange\n");
    terminal.setColor(Color::LightOrange);
    terminal.writeString("Light orange\n");

    terminal.setColor(Color::DarkYellow);
    terminal.writeString("Dark yellow\n");
    terminal.setColor(Color::Yellow);
    terminal.writeString("Yellow\n");
    terminal.setColor(Color::LightYellow);
    terminal.writeString("Light yellow\n");

    terminal.setColor(Color::DarkGreen);
    terminal.writeString("Dark green\n");
    terminal.setColor(Color::Green);
    terminal.writeString("Green\n");
    terminal.setColor(Color::LightGreen);
    terminal.writeString("Light green\n");

    terminal.setColor(Color::DarkBlue);
    terminal.writeString("Dark blue\n");
    terminal.setColor(Color::Blue);
    terminal.writeString("Blue\n");
    terminal.setColor(Color::LightBlue);
    terminal.writeString("Light blue\n");

    terminal.setColor(Color::DarkPurple);
    terminal.writeString("Dark purple\n");
    terminal.setColor(Color::Purple);
    terminal.writeString("Purple\n");
    terminal.setColor(Color::LightPurple);
    terminal.writeString("Light purple\n");

    terminal.setColor(Color::DarkRose);
    terminal.writeString("Dark rose\n");
    terminal.setColor(Color::Rose);
    terminal.writeString("Rose\n");
    terminal.setColor(Color::LightRose);
    terminal.writeString("Light rose\n");

    terminal.setColor(Color::DarkCyan);
    terminal.writeString("Dark cyan\n");
    terminal.setColor(Color::Cyan);
    terminal.writeString("Cyan\n");
    terminal.setColor(Color::LightCyan);
    terminal.writeString("Light cyan\n");

    terminal.setColor(Color::White);
    terminal.writeString("White\n");
    terminal.setBackgroundColor(Color::White);
    terminal.setColor(Color::Black);
    terminal.writeString(" Black \n");
    terminal.setBackgroundColor(Color::Black);

    terminal.setColor(Color::DarkGray);
    terminal.writeString("Dark gray\n");
    terminal.setColor(Color::Gray);
    terminal.writeString("Gray\n");
    terminal.setColor(Color::LightGray);
    terminal.writeString("Light gray\n");

    terminal.setColor(Color::White);
}
