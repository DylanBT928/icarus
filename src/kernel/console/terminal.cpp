#include <kernel/console/terminal.hpp>

#include <kernel/console/font.hpp>

Terminal::Terminal(const Framebuffer& framebuffer)
    : framebuffer{ framebuffer },
      columns{ framebuffer.width / Font::width },
      rows{ framebuffer.height / Font::height },
      foreground{ framebuffer.pack(Color::White) },
      background{ framebuffer.pack(Color::Black) }
{
    framebuffer.clear(background);
}

void Terminal::setColor(Color color)
{
    foreground = framebuffer.pack(color);
}

void Terminal::setBackgroundColor(Color color)
{
    background = framebuffer.pack(color);
}

void Terminal::putChar(char c)
{
    if (c == '\n')
    {
        nextLine();
        return;
    }

    if (c == '\t')
    {
        col += 4; // tab is 4 spaces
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

void Terminal::writeString(const char* str)
{
    for (; *str != '\0'; ++str)
    {
        putChar(*str);
    }
}

void Terminal::nextLine()
{
    col = 0;
    if (++row == rows)
    {
        row = 0;
    }
}
