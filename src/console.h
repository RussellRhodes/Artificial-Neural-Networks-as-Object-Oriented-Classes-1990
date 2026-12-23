/****** Console support, replacing Zortech library and DOS ANSI.SYS features *******/

#ifndef CONSOLE_H
#define CONSOLE_H

#include <conio.h>
#include <cstdarg>
#include <cstdio>
#include <iostream>

    // enable ANSI escape sequences and UTF-8 box characters (console.cpp)

void console_init(void);

    // full block cursor, restored when the program exits

void cursor_block(void);

inline void cls(void)
    {
    std::cout << "\x1b[2J\x1b[H";
    }

inline void move_to(int row, int col)
    {
    std::cout << "\x1b[" << row << ';' << col << 'H';
    }

    // replacement for Zortech form()

inline const char *form(const char *format, ...)
    {
    static char buffer[256];
    va_list args;

    va_start(args, format);
    std::vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    return buffer;
    }

    // flush pending output before waiting for a key

inline int read_key(void)       { std::cout.flush(); return _getch(); }
inline int read_key_echo(void)  { std::cout.flush(); return _getche(); }

#endif
