#include <iostream>
#include <string>
#include <conio.h>

#include "Narrative.h"
#include "Shootout.h"
#include "Player.h"
#include "Publican.h"
#include "MiniGames.h"

void Shootout::strangerDialogue()
{
    Narrative nar;
    MiniGames mini;
    nar.typingText("You see a stranger approaching you",5);
    nar.cont_clr();
    nar.typingText("Stranger: Who are you? I don't recognise you.",5);
    nar.typingText("Dialogue options:\n", 5);
    nar.typingText("1. We've met before don't you remember?\n", 5);
    nar.typingText("2. I got here last night", 5);
    char choice = _getch();
    switch (choice)
    {
        case '1':
        {
            nar.typingText("Stranger: No I don't, care to jog my memory?\n", 5);

            // second dialogue options
            nar.typingText("1. We met at the bar\n", 5);
            nar.typingText("2. We met at the stables \n", 5);

            char choice2 = _getch();
            switch (choice2)
            {
                case '1':
                    nar.typingText("Stranger: Oh yeah? then what was I drinking?\n", 5);

                    // third dialogue options
                    nar.typingText("1. Whisky\n", 5);
                    nar.typingText("2. Rum\n", 5);
                    nar.typingText("3. Beer\n", 5);

                    char choice3 = _getch();
                    switch (choice3)
                    {
                        case '1':
                            nar.typingText("Stranger: You're lying, I never drink whisky!\n", 5);
                            break;

                        case '2':
                            nar.typingText("Stranger: Ahh yes I remember you now, what are you doing here anyways?\n", 5);
                            reasonForVisit();
                            break;

                        case '3': 
                            nar.typingText("Stranger: There's no way that's true, I hate beer!\n", 5);
                            break;
                    }

                case '2':
                    nar.typingText("Stranger: I haven't been to the stables in years! \n", 5);
                    break;

                default:
                    nar.typingText("Invalid choice.\n", 5);
                    break;
            }

            break;
        }

        case '2':
        {
            nar.typingText("Stranger: We don't take too kindly to new folks. What are you doing here?\n", 5);
            reasonForVisit();

            break;
        }

        default:
            nar.typingText("Invalid choice.\n", 5);
            break;
    }

    mini.shootoutGame();
}

void Shootout::reasonForVisit()
{
    {
    Narrative nar;

    nar.typingText("1. I'm looking for work.\n", 5);
    nar.typingText("2. None of your business.\n", 5);

    char choice = _getch();

    switch (choice)
    {
        case '1':
            nar.typingText("Stranger: Head to the bar over that way.\n", 5);
            nar.typingText("Stranger: Look for Paul, he'll have some work for you.\n", 5);
            break;

        case '2':
            nar.typingText("Stranger: What did you just say to me?\n", 5);
            break;

        default:
            nar.typingText("Invalid choice.\n", 5);
            break;
    }
    }
}
