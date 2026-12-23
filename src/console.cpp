/****** Windows console set up, kept apart as windows.h also defines "boolean" *******/

#ifdef _WIN32
#include <windows.h>
#endif

#include <cstdlib>
#include "console.h"

#ifdef _WIN32
static CONSOLE_CURSOR_INFO old_cursor;
static bool cursor_saved = false;
#endif

static void cursor_restore(void)
    {
    std::cout << "\x1b[0 q" << std::flush;          // terminal default shape
#ifdef _WIN32
    if (cursor_saved)
        SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &old_cursor);
#endif
    }

void cursor_block(void)
    {
#ifdef _WIN32
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);

    if (GetConsoleCursorInfo(out, &old_cursor))
        {
        CONSOLE_CURSOR_INFO block = { 100, TRUE };  // 100% of the cell
        cursor_saved = true;
        SetConsoleCursorInfo(out, &block);
        }
#endif
    std::cout << "\x1b[2 q" << std::flush;          // steady block
    std::atexit(cursor_restore);
    }

void console_init(void)
    {
#ifdef _WIN32
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;

    if (GetConsoleMode(out, &mode))
        SetConsoleMode(out, mode | 0x0004);     // virtual terminal processing

    SetConsoleOutputCP(CP_UTF8);
#endif
    }
