#include "MiniGames.h"
#include <iostream>
#include <chrono>
#include <conio.h>

void MiniGames::shootoutGame()
{
    std::cout << "Reaction test" << std::endl;
    std::cout << "Press space to start" << std::endl;

    _getch();

    auto now = std::chrono::steady_clock::now();

    int delay = 1 + (now.time_since_epoch().count() % 10);

    std::cout << "Get ready" << std::endl;

    auto waitStart = std::chrono::steady_clock::now();

    while (std::chrono::duration<double>(
        std::chrono::steady_clock::now() - waitStart).count() < delay)
    {
        if (_kbhit())
        {
            _getch();
            std::cout << "Too early. Try again" << std::endl;
        }
    }

    std::cout << "GO!" << std::endl; 

    //start timer
    auto start = std::chrono::steady_clock::now();

    while (true)
    {
        if (_kbhit())
        {
            char key = _getch();

            if (key == ' ')
            {
                auto end = std::chrono::steady_clock::now();

                double reactionTime = 
                    std::chrono::duration<double, std::milli>(end - start).count();

                    if (reactionTime <500){
                         std::cout << "BANG!, you shot the cowboy";

                    }
                    else {
                        std::cout << "Too slow, the cowboy shot you";
                    }

                break;
            }
        }
    }
}