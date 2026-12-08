#include "HeadsOrTails.h"
#include "narrative.h"
#include "tiers.h"
string HeadsOrTails::flipAnimate()
{
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos;
    ShowCursor(false);
    CONSOLE_CURSOR_INFO cursorInfo{};
    GetConsoleCursorInfo(handle, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(handle, &cursorInfo);
    // gamble(handle, pos);
    gnrtHRT();
    hideCurs();

    pos.X = getX();
    pos.Y = getY() - 5;
    SetConsoleCursorPosition(handle, pos);
    std::cout << "\nBeginning the coin flip... ";
    Sleep(100);

    pos.Y = getY();
    SetConsoleCursorPosition(handle, pos);
    std::cout << "_";
    SetConsoleCursorPosition(handle, pos);
    Sleep(getDelay());
    std::cout << "      ";

    pos.Y--;
    pos.X++;
    SetConsoleCursorPosition(handle, pos);
    std::cout << "\\";
    SetConsoleCursorPosition(handle, pos);
    Sleep(getDelay());
    std::cout << "      ";

    pos.X++;
    pos.X++;
    pos.Y--;
    SetConsoleCursorPosition(handle, pos);
    std::cout << "|";

    for (int i = 0; i < 3; i++)
    {
        getDelay();
        Sleep(getDelay());
        SetConsoleCursorPosition(handle, pos);
        std::cout << "/";
        Sleep(getDelay());
        SetConsoleCursorPosition(handle, pos);
        std::cout << "-";
        Sleep(getDelay());
        SetConsoleCursorPosition(handle, pos);
        std::cout << "\\";
        Sleep(getDelay());
        SetConsoleCursorPosition(handle, pos);
        std::cout << "|";
    }

    Sleep(getDelay());
    SetConsoleCursorPosition(handle, pos);
    std::cout << "      ";

    pos.Y++;
    SetConsoleCursorPosition(handle, pos);
    std::cout << "  /";
    SetConsoleCursorPosition(handle, pos);
    Sleep(getDelay());
    std::cout << "      ";

    pos.Y++;
    pos.X++;
    SetConsoleCursorPosition(handle, pos);
    std::cout << "  _";
    Sleep(100);
    std::cout << " .";
    Sleep(100);
    std::cout << ".";
    Sleep(100);
    std::cout << ".";
    Sleep(500);
    std::cout << " " << result;
    if (result == choice)
        std::cout << "! Congratulations!\n";
    // add winnings;

    else
        std::cout << " - Unlucky.\n";
    // add losers prize;
    showCurs();
    // int stop; // testing purposes
    // std::cin >> stop;//just for testing

    return result;
}

bool HeadsOrTails::gamble(int aNum, int gNum, Inventory &inventory, Player &player)
// currently assumes there is always a gun, but as of now the player always
// has one, bar the first scene, but there is no way to not have a gun here
// so wont bother changing/
{
    hideCurs();
    Narrative nar;
    GunsNArmour *gun = inventory.getEquippedItem(0);
    GunsNArmour *armour = inventory.getEquippedItem(1);
    GunsNArmour *winnings;
    GunsNArmour *losersComp;
    GunsNArmour *wager;
    bool rtn;
    int wNum;
    int lNum;
    int slot;
    char choose;
    // string reward = inventory.getItem(2)->getName();  // no need for this
    if (armour != nullptr)
    {
        do
        {
            nar.typingText("Choose an item to wager:\n1) ", 1);
            cout << *gun;
            nar.typingText("2) ", 1);
            cout << *armour;

            switch (choose = _getch())
            {
            case ('1'):
                wNum = gNum;
                lNum = 0;
                winnings = inventory.getItem(wNum);
                losersComp = inventory.getItem(lNum);
                wager = gun;
                slot = 0;
                break;

            case ('2'):
                wNum = aNum;
                winnings = inventory.getItem(wNum);
                wager = armour;
                slot = 1;
                break;

            default:
                std::cout << "Please enter 1 or 2.\n";
                nar.cont_clr();
            }
        } while (choose != '1' && choose != '2');
    }
    else
    {
        do
        {
            nar.typingText("Choose an item to wager:\n1) ", 1);
            cout << *gun;
            switch (choose = _getch())
            {
            case ('1'):
                wNum = gNum;
                lNum = 0;
                winnings = inventory.getItem(wNum);
                losersComp = inventory.getItem(lNum);
                wager = gun;
                slot = 0;
                break;

            default:
                std::cout << "Please enter 1 to wager your weapon.\n";
                nar.cont_clr();
            }
        } while (choose != '1');
    }
    nar.typingText("\nWagering: ", 1);
    nar.typingText(wager->getName(), 1);
    nar.cont_clr();
    std::cout << "Choose heads or tails:\n1) Heads\n2) Tails\n";
    char key;
    do
    {
        switch (key = _getch())
        {
        case (49):
            choice = "Heads";
            std::cout << choice;
            break;
        case (50):
            choice = "Tails";
            std::cout << choice;
            break;
        default:
            std::cout << "Please enter 1 or 2.\n";
            nar.cont_clr();
        }
    } while (key != 49 && key != 50);

    if (flipAnimate() == choice)
    {
        nar.typingText("Your ", 1);
        nar.typingText(wager->getName(), 1);
        nar.typingText(" has been upgraded!\n", 1);
        inventory.take(wNum, slot); // would be cool to use weapon instead of wNum, but that requires restructuring
        nar.typingText("Congratulations!\n", 1);
        // take function and everything that calls it, so will leave gunTake as an int.
        if (slot == 1)
            inventory.changeACtr(wNum);
        else
            inventory.changeGCtr(wNum);
        rtn = true;
    }
    else
    {
        if (wager->getTier() == ItemTier::Gun)
        {
            nar.typingText("We won't leave you empty-handed.\nHere's a ", 1);
            nar.typingText(losersComp->getName(), 1);
            nar.typingText(" instead. Enjoy!\n", 1);
            inventory.take(lNum, slot); // would be cool to use weapon instead of wNum, but that requires restructuring
                                        // take function and everything that calls it, so will leave gunTake as an int.
            inventory.changeGCtr(lNum);
            rtn = false;
        }
        else
        {
            nar.typingText("You lost your ", 1);
            nar.typingText(wager->getName(), 1);
            nar.typingText(".\n", 1);
            inventory.setEquippedItem(1, nullptr); // removing armour
            inventory.changeACtr(-1);
            rtn = false;
        }
    }
    nar.cont_clr();
    return rtn;
}

void HeadsOrTails::gnrtHRT()
{
    int HRT = rand() % 2;
    if (HRT == 1)
        result = "Heads";
    else
        result = "Tails";
}

void HeadsOrTails::hideCurs()
{
    ShowCursor(false);
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo{};
    GetConsoleCursorInfo(handle, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(handle, &cursorInfo);
}

void HeadsOrTails::showCurs()
{
    ShowCursor(true);
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo{};
    GetConsoleCursorInfo(handle, &cursorInfo);
    cursorInfo.bVisible = TRUE;
    SetConsoleCursorInfo(handle, &cursorInfo);
}

HeadsOrTails::HeadsOrTails()
{
    setXY(0, 10);
    setDelay(100);
}

HeadsOrTails::~HeadsOrTails() {}
