#pragma once

#include <iostream>
#include <windows.h>

using namespace std;

class Cowboy
{
private:
    int x, y;

public:
    Cowboy();
    int getX() { return x; };
    int getY() { return y; };
    void gotoXY(short x, short y);
    void setXY(int xPos, int yPos) { x = xPos, y = yPos; };

    void dispCowboy();
    void playAnimation();
};