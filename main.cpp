#include <cstdlib>
#include <ctime>
#include "Console.h"
#include "Menu.h"
#include "Screen.h"

// The assignment requires an 80x25 console. "mode con" resizes both the window and
// the buffer (no scrollbars, nothing printed outside the visible area).
static void setConsoleSize80x25() {
#ifdef PLATFORM_WINDOWS
    system("mode con: cols=80 lines=25");
#endif
}

int main() {
    setConsoleSize80x25();
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    init_console();
    clrscr();
    hideCursor();

    Menu menu;
    menu.run();

    gotoxy(0, Screen::MAX_Y - 1);
    reset_color();
    showCursor();
    cleanup_console();
    return 0;
}
