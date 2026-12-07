// #include <iostream>
// #include <string>
// #include <conio.h>
// #include <chrono>

// #include "Narrative.h"
// #include "Shootout.h"
// #include "Player.h"
// #include "Publican.h"

// void Shootout::strangerDialogue()
// {
//     Narrative nar;
//     nar.typingText("You see a stranger approaching you", 1);
//     nar.cont_clr();
//     nar.typingText("Stranger: Who are you? I don't recognise you.", 1);
//     nar.typingText("Dialogue options:\n", 1);
//     nar.typingText("1. We've met before don't you remember?\n", 1);
//     nar.typingText("2. I got here last night", 1);
//     char choice = _getch();
//     char choice2 = _getch();
//     char choice3 = _getch();
//     switch (choice)
//     {
//     case '1':
//     {
//         nar.typingText("Stranger: No I don't, care to jog my memory?\n", 1);

//         // second dialogue options
//         nar.typingText("1. We met at the bar\n", 1);
//         nar.typingText("2. We met at the stables \n", 1);

//         switch (choice2)
//         {
//         case '1':
//         {
//             nar.typingText("Stranger: Oh yeah? Then what was I drinking?\n", 1);

//             // Third dialogue options
//             nar.typingText("1. Whisky\n", 1);
//             nar.typingText("2. Rum\n", 1);
//             nar.typingText("3. Beer\n", 1);

//             char choice3 = _getch();
//             switch (choice3)
//             {
//             case '1':
//                 nar.typingText("Stranger: You're lying, I never drink whisky!\n", 1);
//                 break;

//             case '2':
//                 nar.typingText("Stranger: Ahh yes I remember you now, what are you doing here anyways?\n", 1);
//                 reasonForVisit();
//                 break;

//             case '3':
//                 nar.typingText("Stranger: There's no way that's true, I hate beer!\n", 1);
//                 break;

//             default:
//                 nar.typingText("Invalid choiAce.\n", 1);
//                 break;
//             }

//             break; // Exit switch(choice2)
//         }

//         case '2':
//         {
//             nar.typingText("Stranger: I haven't been to the stables in years!\n", 1);
//             break;
//         }

//         default:
//         {
//             nar.typingText("Invalid choice.\n", 1);
//             break;
//         }

//         break;
//         }

//     case '2':
//     {
//         nar.typingText("Stranger: We don't take too kindly to new folks. What are you doing here?\n", 1);
//         reasonForVisit();

//         break;
//     }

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

//                 break;
//             }
//         }
//     }
// }
