#include "CowboyAni.h"

void Cowboy::gotoXY(short x, short y)
{
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos;
    pos.X = x;
    pos.Y = y;
    SetConsoleCursorPosition(handle, pos);
}

Cowboy::Cowboy()
{
    setXY(0, 0);
}

void Cowboy::dispCowboy()
{
    gotoXY(getX(), getY());
    setXY(getX(), getY() + 1);
    cout << "      ___";
    gotoXY(getX(), getY());
    setXY(getX(), getY() + 1);
    cout << "   __|___|__";
    gotoXY(getX(), getY());
    setXY(getX(), getY() + 1);

    cout << "    ('o_o') ";
    gotoXY(getX(), getY());
    setXY(getX(), getY() + 1);

    cout << "    _\\~-~/_   ,------.";
    gotoXY(getX(), getY());
    setXY(getX(), getY() + 1);
    // cout << (getY());
    // system("pause");
    // Y = 5 here...

    cout << "   //\\__/\\ \\ ~(_]---'";
    gotoXY(getX(), getY());
    setXY(getX(), getY() + 1);

    cout << "  / )O  O( .\\/_)";
    gotoXY(getX(), getY());
    setXY(getX(), getY() + 1);

    cout << "  \\ \\    / \\_/";
    gotoXY(getX(), getY());
    setXY(getX(), getY() + 1);

    cout << "  )/_|  |_\\ ";
    gotoXY(getX(), getY());
    setXY(getX(), getY() + 1);

    cout << " // /(\\/)\\ \\ ";
    gotoXY(getX(), getY());
    setXY(getX(), getY() + 1);

    cout << " /_/      \\_\\ ";
    gotoXY(getX(), getY());
    setXY(getX(), getY() + 1);

    cout << "(_||      ||_) ";
    gotoXY(getX(), getY());
    setXY(getX(), getY() + 1);

    cout << "  \\| |__| |/ ";
    gotoXY(getX(), getY());
    setXY(getX(), getY() + 1);

    cout << "   | |  | | ";
    gotoXY(getX(), getY());
    setXY(getX(), getY() + 1);

    cout << "   | |  | | ";
    gotoXY(getX(), getY());
    setXY(getX(), getY() + 1);

    cout << "   |_|  |_| ";
    gotoXY(getX(), getY());
    setXY(getX(), getY() + 1);

    cout << "   /_\\  /_\\ ";
    gotoXY(getX(), getY());
    setXY(getX(), getY() + 1);
}

void Cowboy::playAnimation()
{
    ShowCursor(false);
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo{};
    GetConsoleCursorInfo(handle, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(handle, &cursorInfo);

    setXY(22, 3);
    string display = "HOUNTY BUNTER!";
    string displayM = "!RETNUB YTNUOH";
    for (int i = 0; i <= display.length(); i++)
    {
        gotoXY(getX(), getY());
        cout << display.substr(display.length() - i);
        Sleep(100);
    }
    setXY(0, 15);
    gotoXY(getX(), getY());
    ShowCursor(true);
    GetConsoleCursorInfo(handle, &cursorInfo);
    cursorInfo.bVisible = TRUE;
    SetConsoleCursorInfo(handle, &cursorInfo);
}
