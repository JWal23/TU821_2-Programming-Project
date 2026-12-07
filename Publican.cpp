#include <conio.h>

#include "HeadsOrTails.h"
#include "Publican.h"
#include "loot.h"
#include "AtkBar.h"
#include "narrative.h"

Publican::Publican() = default;

Publican::~Publican() = default;

void Publican::pubText()
{
    Narrative nar;
    nar.typingText("The bar smells like a mixture of cigarettes, gunpowder, and cheap alcohol.", 5);
    nar.cont_clr();
    nar.typingText("You hear shouting in the back of the bar.", 5);
    nar.cont_clr();
    nar.typingText("Choose a path:\n", 1);
    nar.typingText("1. Go outside and investigate\n", 1);
    nar.typingText("2. Get a drink at the bar\n", 1);
    char key;

    do
    {
        key = _getch();
        switch (key)
        {
        case '1':
            investigateOutside();
            break;
        case '2':
            goToBar();
            break;
        default:
            std::cout << key << " is invalid. Please try again.\n";
            nar.cont_clr();
        }
    } while (key != '1' && key != '2');
}

void Publican::goToBar()
{
    bartenderConv();
}

void Publican::investigateOutside()
{
    std::cout << "Heading outside...\n";
}

std::string Publican::bartenderConv()
{
    Narrative nar;
    nar.typingText("Welcome!\nThe menu is not available yet.\n", 5);
    return std::string();
}
