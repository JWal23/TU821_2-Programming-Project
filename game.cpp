#include <iostream>
#include <limits>

#include "game.h"
#include "narrative.h"
#include "Player.h"
#include "Enemy.h"
#include "headsOrTails.h"
#include "CowboyAni.h"

using namespace std;
// if you wanna look at the headers for each section
// look at the name of the .cpp, and find its corresponding .h file,
// they are in the same folder as the .cpp files

bool Game::Initl() // runs the game
{
    manager.createPlaces(); // creates the 5 places when the game starts //DK
    return true;
}

void Game::ProcInpts()
{
    // this sequence of code: if your in the settings or instructions, // DK
    // press any key (character) to go back to the main menu

    if (currentState == Instructions || currentState == Settings)
    {
        char choice;
        if (cin >> choice)
        {
            currentState = MENU;
        }
        else
        {
            g_isRunning = false; // safely shuts down the game if something goes wrong
        }
        return;
    }

    if (currentState == MENU)
    {
        // in the menu if the user types letters instead of numbers
        char choice;
        do
        {
            switch (choice = _getch())
            {
            case '1':
                currentState = Play;
                break;
            case '2':
                currentState = Instructions;
                break;
            case '3':
                currentState = Settings;
                break;
            case '4':
                currentState = Exit;
                g_isRunning = false;
                break;
            case '0':
                currentState = DEVSKIPPER;
                break;
            default:
                cout << "\nInvalid choice. Please choose 1, 2, 3, or 4.\n";
                break;
            }
        } while (choice != '0' && choice != '1' && choice != '2' && choice != '3' && choice != '4');
    }
}

void Game::Update()
{
    // placeholder for updating game state, not sure if this will be used in the final version of the game,
    // but it is here just in case
}

void Game::Draw()
{
    // draws the game,
    //(its just a text based game so it will be mostly cout statements ie from narative.cpp)
    // GAME MENU

    if (currentState == MENU) // DK
    {
        Narrative nar;
        Cowboy cow;
        // cout << "****HOUNTY BUNTER****\n\n";
        cow.dispCowboy();
        cow.playAnimation();
        nar.cont_clr();
        cout << "****MAIN MENU****" << endl;
        cout << "(1) Play\n"
             << "(2) Instructions\n"
             << "(3) Settings\n"
             << "(4) Exit\n";
        // use 0 to skip to a developer part
    }
    else if (currentState == Play) // once character selected??
    {
        Inventory inventory;
        Narrative narrate;
        cout << "****PLAY****" << endl;
        cout << "(1) Continue Game\n"
             << "(2) New Game\n"
             << "(3) Exit\n";
        char picker = _getch();
        switch (picker)
        {
        case '1':
        {
            // plr.loadCharacter(inventory);
            Place place;
            if (plr.loadCharacter(inventory, place))
            {
                switch (place.getPlaceCtr())
                {
                case 1:
                    bar(inventory, plr);
                    church(inventory, plr);
                    cave(inventory, plr);
                    break;
                case 2:
                    shticks(inventory, plr);
                    church(inventory, plr);
                    cave(inventory, plr);
                    break;
                case 3:
                    church(inventory, plr);
                    cave(inventory, plr);
                    break;
                case 4:
                    cave(inventory, plr);
                    break;
                default:
                    home(inventory, plr);
                    break;
                }
            }
            else
            {
                currentState = MENU;
                Draw();
            }
            break;
        }
        case '2':
            plr.characterCreator();
            // devSkip(plr);
            home(inventory, plr);
            break;
        case '3':
            g_isRunning = false;
            break;
        default:
            currentState = Play;
        }
    }
    else if (currentState == Instructions)
    {
        cout << "****INSTRUCTIONS****" << endl;
        cout << "This is a text-based adventure game where you choose from a range of options." << endl;
        cout << "Press the number key beside your choice. You do not need to press Enter." << endl;
        cout << "To return to the main menu, press any key, then press Enter." << endl;
        // placeholder
    }
    else if (currentState == Settings)
    {
        cout << "Settings are not available yet." << endl;
        cout << "Press any key, then press Enter, to return to the menu." << endl;
        // placeholder
    }
    else if (currentState == DEVSKIPPER)
    {
        // put place to skip to with developer mode here
        Inventory inventory;
        devSkip(plr, inventory);
    }
}

// GAME FUNCTIONS - THE AREAS -----------------------------------------------------------------------------------------------------------------------------------------------
// seperated startAdventure into 5 seperate functions. So in each dialogue phase, these functions are called which dictate where the game goes. // DK
void Game::home(Inventory &inv, Player &player)
{
    Place currentPlace = manager.getPlace(0);
    currentPlace.setPlaceCtr(0);
    currentPlace.displayPlace(); // displays place
    // story.homeDialogue(); //  calls places story

    int choice = story.homeDialogue(inv, player); // if the choice is the 1st in miniDialogue. you go to the bar. if its 2, you go to the shticks.

    if (choice == 1)
    {
        bar(inv, player);
    }
    else if (choice == 2)
    {
        shticks(inv, player);
    }
    church(inv, player); // they after either going to the bar or the shticks they must go to the church then the cave.
    cave(inv, player);
}

void Game::bar(Inventory &inv, Player &player)
{
    Place currentPlace = manager.getPlace(1);
    currentPlace.setPlaceCtr(1);
    player.saveState(inv, currentPlace);
    currentPlace.displayPlace();    // displays place
    story.barDialogue(inv, player); // calls places story
}

void Game::shticks(Inventory &inv, Player &player)
{
    Place currentPlace = manager.getPlace(2);
    currentPlace.setPlaceCtr(2);
    player.saveState(inv, currentPlace);
    currentPlace.displayPlace();
    story.shticksDialogue(inv, player);
}

void Game::church(Inventory &inv, Player &player)
{
    // CHURCH
    Place currentPlace = manager.getPlace(3);
    currentPlace.setPlaceCtr(3);
    player.saveState(inv, currentPlace);
    currentPlace.displayPlace();
    story.churchDialogue(inv, player);
}

void Game::cave(Inventory &inv, Player &player)
{
    Place currentPlace = manager.getPlace(4);
    currentPlace.setPlaceCtr(4);
    player.saveState(inv, currentPlace);
    currentPlace.displayPlace();
    story.caveDialogue(inv, player);
}

// RUNNING THE GAME ---------------------------------------------------------------------------------------------------------------------------------------------

void Game::devSkip(Player &player, Inventory &inv)
{
    Loot lt;

    // calling chest menu with revolver & shotgun
    lt.chest_menu(2, 3, inv); // revolver, double-barrel shotgun
    system("pause");
    system("cls");
    lt.chest_menu(10, 11, inv); // leather jacket, cowboy boots
    system("pause");
    system("cls");
    // creating enemy paul with 3hp
    // Enemy nme(20, "Paul", 2, inventory, player);
    // player.saveState(inventory);
    // HeadsOrTails play;
    // play.gamble(inv, player); // check with oisin whats needed here
}

Game::Game()
    : g_isRunning{true} // initialize game state to running by setting g_isRunning to true
{
    currentState = MENU; // starts game at the menu
}

Game::~Game()
{
}

void Game::Run()
{
    if (!Initl()) // if the game fails to initialize, return and end the game
    {
        return;
    }

    while (g_isRunning)
    {
        Draw();

        if (currentState == Play || currentState == DEVSKIPPER)
        {

            currentState = MENU;
            continue;
        }

        ProcInpts();
    }
}
