#pragma once

#include <iostream>
#include <windows.h>
#include <conio.h>

// oc
class AtkBar
{
private:
    int length;
    char blankSpots, cursor;
    char barCasingStart, barCasingEnd;
    char attackAreaCharacter;
    int x, y;
    int numberRuns;
    int barSpeed;

    void setBarLength(int lgth) { length = lgth; };
    void setBlankSpots(char blank) { blankSpots = blank; };
    void setCursor(char cur) { cursor = cur; };
    void setBarCasingStart(char casing) { barCasingStart = casing; };
    void setBarCasingEnd(char casing) { barCasingEnd = casing; };
    void setXY(int xPos, int yPos) { x = xPos, y = yPos; };
    void setNumRuns(int num) { numberRuns = num; };
    void setAttackChar(char figure) { attackAreaCharacter = figure; };
    void setBarSpeed(int spd) { barSpeed = spd; };

    void createBar(HANDLE console);

    int getX() { return x; };
    int getY() { return y; };
    int getNumRuns() { return numberRuns; };
    int getAttackPoint1() { return firstAttackPoint; };
    int getAttackPoint2() { return secondAttackPoint; };
    char getAttackChar() { return attackAreaCharacter; };

    int firstAttackPoint, secondAttackPoint;
    void randAttackArea();
    void setConsoleCursorVisible(bool visible)
    {
        HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
        ShowCursor(visible);
        CONSOLE_CURSOR_INFO cursorInfo{};
        GetConsoleCursorInfo(handle, &cursorInfo);
        cursorInfo.bVisible = visible ? TRUE : FALSE;
        SetConsoleCursorInfo(handle, &cursorInfo);
    }
    int getBarLength() { return length; };
    char getBlankSpots() { return blankSpots; };
    char getCursor() { return cursor; };
    char getBarCasingStart() { return barCasingStart; };
    char getBarCasingEnd() { return barCasingEnd; };

    int getBarSpeed()
    {
        if (barSpeed <= 0)
        {
            barSpeed = 1;
        }
        return barSpeed;
    }

public:
    AtkBar();
    ~AtkBar();
    void gotoXY(short x, short y)
    {
        HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
        COORD pos;
        pos.X = x;
        pos.Y = y;
        SetConsoleCursorPosition(handle, pos);
    }
    bool initAttkBar();
};