#include <iostream>
#include <string>
#include <conio.h>
#include <chrono>

#include "loot.h"
#include "Narrative.h"
#include "Shootout.h"
#include "Player.h"

bool Shootout::shootoutGame(Inventory &inv)
{
    Narrative nar;
    bool rtn;

    nar.typingText("Reaction test\n\n", 1);
    nar.typingText("Press space to start", 1);
    nar.cont_clr();

    _getch();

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

            if (key == ' ')
            {
                auto end = std::chrono::steady_clock::now();

                double reactionTime =
                    std::chrono::duration<double, std::milli>(end - start).count();

                if (reactionTime < 700)
                {
                    nar.typingText("*BANG*\nYou win!", 1);
                    rtn = true;
                }
                else
                {
                    rtn = false;
                }

<<<<<<< HEAD:Shootout.cpp
//     default:
//         nar.typingText("Invalid choice.\n", 1);
//         break;
//     }

//         shootoutGame();
//     }
// }

// void Shootout::reasonForVisit()
// {
//     Narrative nar;

//     nar.typingText("1. I'm looking for work.\n", 1);
//     nar.typingText("2. None of your business.\n", 1);

//     char choice = _getch();
//     switch (choice)
//     {
//     case '1':
//         nar.typingText("Stranger: Head to the bar over that way.\n", 1);
//         nar.typingText("Stranger: Look for Paul, he'll have some work for you.\n", 1);
//         break;

//     case '2':
//         nar.typingText("Stranger: What did you just say to me?\n", 1);
//         break;

//     default:
//         nar.typingText("Invalid choice.\n", 1);
//         break;
//     }
// }

// void Shootout::shootoutGame()
// {
//     std::cout << "Reaction test" << std::endl;
//     std::cout << "Press space to start" << std::endl;

//     _getch();

//     auto now = std::chrono::steady_clock::now();

//     int delay = 1 + (now.time_since_epoch().count() % 10);

//     std::cout << "Get ready" << std::endl;

//     auto waitStart = std::chrono::steady_clock::now();

//     while (std::chrono::duration<double>(
//                std::chrono::steady_clock::now() - waitStart)
//                .count() < delay)
//     {
//         if (_kbhit())
//         {
//             _getch();
//             std::cout << "Too early. Try again" << std::endl;
//             return;
//         }
//     }

//     std::cout << "GO!" << std::endl;

//     // start timer
//     auto start = std::chrono::steady_clock::now();

//     while (true)
//     {
//         if (_kbhit())
//         {
//             char key = _getch();

//             if (key == ' ')
//             {
//                 auto end = std::chrono::steady_clock::now();

//                 double reactionTime =
//                     std::chrono::duration<double, std::milli>(end - start).count();

//                 if (reactionTime < 500)
//                 {
//                     std::cout << "BANG!, you shot the cowboy";
//                 }
//                 else
//                 {
//                     std::cout << "Too slow, the cowboy shot you";
//                 }

=======
>>>>>>> f5b4af11d172c89f7b1accfc542f5881740cc860:shootout.cpp
                break;
            }
        }
    }
<<<<<<< HEAD:Shootout.cpp
=======
    return rtn;
>>>>>>> f5b4af11d172c89f7b1accfc542f5881740cc860:shootout.cpp
}
