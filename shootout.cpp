#include <iostream>
#include <string>
#include <conio.h>
#include <chrono>
#include <windows.h>

#include "loot.h"
#include "Narrative.h"
#include "Shootout.h"
#include "Player.h"


bool Shootout::shootoutGame(Inventory &inv)
{
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo{};
    ShowCursor(false);
    GetConsoleCursorInfo(handle, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(handle, &cursorInfo);

    Narrative nar;
    bool rtn;

    nar.typingText("Reaction test\n\n", 1);
    nar.typingText("Press space to start", 1);
    nar.cont_clr();

    // _getch();

    auto now = std::chrono::steady_clock::now();

    int delay = 1 + (now.time_since_epoch().count() % 10);

    std::cout << "Get ready" << std::endl;

    auto waitStart = std::chrono::steady_clock::now();

    while (std::chrono::duration<double>(
               std::chrono::steady_clock::now() - waitStart)
               .count() < delay)

    {
        if (_kbhit())
        {
            _getch();
            std::cout << "Too early. Try again" << std::endl;
            break;
        }
    }

    std::cout << "GO!" << std::endl;

    // start timer
    auto start = std::chrono::steady_clock::now();

    while (true)
    {
        if (_kbhit())
        {
            char key = _getch();

            if (key == ' ' || key == '\r')
            {
                auto end = std::chrono::steady_clock::now();

                double reactionTime =
                    std::chrono::duration<double, std::milli>(end - start).count();

                if (reactionTime < 800)
                {
                    nar.typingText("*BANG*\nYou win!", 1);
                    nar.cont_clr();
                    rtn = true;
                }
                else
                {
                    rtn = false;
                }

                break;
            }
        }
    }
    ShowCursor(true);
    GetConsoleCursorInfo(handle, &cursorInfo);
    cursorInfo.bVisible = TRUE;
    SetConsoleCursorInfo(handle, &cursorInfo);
    return rtn;
}
