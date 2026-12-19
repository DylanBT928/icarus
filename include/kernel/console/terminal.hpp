#pragma once

#include <kernel/drivers/framebuffer.hpp>

#include <cstddef>
#include <cstdint>

class Terminal
{
  public:
    explicit Terminal(const Framebuffer& framebuffer);

    void setColor(Color color);
    void setBackgroundColor(Color color);
    void putChar(char c);
    void writeString(const char* str);

  private:
    void nextLine();

    const Framebuffer& framebuffer;
    std::size_t columns;
    std::size_t rows;
    std::size_t row{};
    std::size_t col{};
    std::uint32_t foreground;
    std::uint32_t background;
};
