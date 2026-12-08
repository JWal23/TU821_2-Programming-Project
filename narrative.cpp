#include <iostream>
#include <windows.h>
#include <conio.h>
#include <chrono>

#include "narrative.h"
#include "loot.h"
#include "shootout.h"
#include "HeadsOrTails.h"
#include "Player.h"
#include "Enemy.h"

using namespace std;

Narrative::Narrative() {}

Narrative::~Narrative() {}

// HOME DIALOGUE -------------------------------------------------------------------------------------------------------------------------
int Narrative::homeDialogue(Inventory &inv, Player &player)
{
    intro(inv);
    return outside_house(inv, player);
}

// HOME FUNCTIONS:
void Narrative::intro(Inventory &inv) // intro sequence of the game, this is the first part of the game
{
    Loot loot;

    system("cls");
    typingText("You wake up...", 1);
    cont_clr();
    typingText("It's scorching hot outside.", 1);
    cont_clr();
    typingText("That was a weird dream... 5185. Why do I remember those numbers?", 1);
    cont_clr();
    typingText("Paul, a dangerous outlaw the town has tasked you with defeating, is on the loose.", 1);
    cont_clr();
    typingText("He is the leader of the Crusty Crew of outlaws and has a massive bounty on his head.", 1);
    cont_clr();
    typingText("You stand up and walk over to your storage chest...\n", 1);
    loot.chest_menu(1, 2, inv); // pocket derringer, revolver
}

int Narrative::outside_house(Inventory &inv, Player &player)
{
    char choice;
    typingText("You step out of the house into the desert.\n", 1);
    cont_clr();
    typingText("Trudging through the heat and sand, you come across a rogue bandit!\n", 1);
    cont_clr();
    typingText("'Hey there, partner. Looks like it's your lucky day... Hand over all your belongings!'\n", 1);
    cont_clr();
    // fight sequence
    Enemy bandit(4, "Desert Bandit", 1, inv, player);
    // loot dropped
    Loot chest;

    cont_clr();
    chest.chest_menu(14, 10, inv); // frontier peacemaker, leather jacket
    cont_clr();
    typingText("You see a small town in the distance and walk towards it.\n", 1);
    cont_clr();
    typingText("The air is dry and hot, and you can feel the sweat dripping down your face.\n", 1);
    cont_clr();
    typingText("You hear a gunshot in the distance. You look around and see a small group of people running towards you.\n\n", 1);

    while (true)
    {
        typingText("DIALOGUE OPTION:\n", 1);
        typingText("Would you like to ask them what's going on, or run away?\n", 1);
        typingText("(1) Ask\n(2) Run\n", 1);
        // cin >> choice;
        // choice = tolower(choice);
        switch (choice = _getch())
        {
        case '1':
            system("cls");
            return minidialogue();
        case '2':
            system("cls");
            typingText("You have chosen to run away.\n", 1);
            cont_clr();
            ranAway();
            return 2;
        default:
            cout << "Invalid input. Please try again.\n";
            cont_clr();
        }
    }
}

int Narrative::minidialogue()
{
    char choice;
    typingText("'There's been a shootout in the bar.' - Passing Cowboy\n\n", 1);

    while (true)
    {
        typingText("DIALOGUE OPTION:\n", 1);
        typingText("(1) 'Where is the bar?'\n", 1);
        typingText("(2) 'Run away'\n", 1);
        // cin >> choice;
        // choice = tolower(choice);
        switch (choice = _getch())
        {
        case '1':
            system("cls");
            typingText("'It's the big red wooden building in the middle of town. You can't miss it.' - Passing Cowboy\n", 1);
            cont_clr();
            typingText("'I guess I'll go check it out.' - You\n", 1);
            cont_clr();
            return 1; // calls the bar() function from game.cpp
        case '2':
            system("cls");
            typingText("You have chosen to run away.\n", 1);
            cont_clr();
            ranAway();
            return 2; // calls the shticks dialogue from game.cpp
        default:
            cout << "Invalid input. Please try again.\n";
            cont_clr();
        }
    }
}

// BAR DIALOGUE -------------------------------------------------------------------------------------------------------------------------------

void Narrative::barDialogue(Inventory &inv, Player &player)
{
    typingText("The bar smells like a mixture of cigarettes, gunpowder, and cheap alcohol.", 1);
    cont_clr();
    typingText("You hear shouting in the back of the bar.", 1);
    cont_clr();

    char key;
    do
    {
        typingText("Choose a path:\n", 1);
        typingText("(1) Go outside and investigate\n", 1);
        typingText("(2) Check out the bar\n", 1);
        key = _getch();
        switch (key)
        {
        case '1':
            investigateOutside(inv, player);
            break;
        case '2':
            goToBar(inv, player);
            break;
        default:
            cout << "Invalid input. Please try again.\n";
            cont_clr();
        }
    } while (key != '1' && key != '2');
}

// bar functions:
void Narrative::goToBar(Inventory &inv, Player &player)
{
    system("cls");
    typingText("At the bar, you see a shady figure shuffling cards.\n", 1);
    typingText("You catch his eye, and he signals for you to come over...", 1);
    cont_clr();
    typingText("Hey, stranger. Would you be interested in playing a little game? It's high risk, but also... high reward?\n\n", 1);

    char key;
    do
    {
        typingText("DIALOGUE OPTION:\n", 1);
        typingText("(1) Yeah, sure. Why not?\n", 1);
        typingText("(2) Sorry, I'm not interested. I'd rather go outside and see what that noise is about.\n\n", 1);

        key = _getch();
        switch (key)
        {
        case '1':
            system("cls");
            typingText("'That's what I like to hear.' - shady figure", 1);
            cont_clr();
            gambling(inv, player); // gambling minigame (function is defined below)

            typingText("'There's still something going on outside. I guess I'll check it out.' - You\n", 1);
            investigateOutside(inv, player);
            break;
        case '2':
            investigateOutside(inv, player);
            break;
        default:
            cout << key << " is invalid. Please try again.\n";
            cont_clr();
        }
    } while (key != '1' && key != '2');
}

void Narrative::investigateOutside(Inventory &inv, Player &player) // bar function
{
    cont_clr();
    typingText("Outside, you see a well-known outlaw, Dusty Longbottom, causing a ruckus.\n", 1);
    cont_clr();
    typingText("'Y'all know I'm part of the Crusty Crew of outlaws! You owe Big Paul money!' - Dusty\n", 1);
    cont_clr();
    typingText("As you enter the outdoor area, the rustic cowboy catches your attention.\n\n'Hey, you're that bounty hunter looking for Paul, ain't ya?' - Dusty", 1);
    cont_clr();

    // fight sequence:
    Enemy dusty(10, "Dusty", 1, inv, player);
    // end of fight sequence:
    Loot chest;

    typingText("Dusty drops his loot in a panic and runs away shouting!\n", 1);
    cont_clr();
    typingText("'Fine, I'll tell you! Everything you're looking for is in that old church at the end of town. I swear!'\n", 1);
    cont_clr();
    chest.chest_menu(3, 11, inv); // double-barrel shotgun, cowboy boots
    typingText("'A church? Interesting... I'll go check it out.' - You\n", 1);
    cont_clr();
}

void Narrative::gambling(Inventory &inv, Player &player) // bar function
{
    // gambling - heads or tails function
    HeadsOrTails flippy;
    flippy.gamble(12, 7, inv, player); // mysterious cowboy hat, platinum deagle
}

// SHTICKS DIALOGUE -------------------------------------------------------------------------------------------------------------------------

void Narrative::shticksDialogue(Inventory &inv, Player &player)
{
    Shootout shot;
    typingText("After running away you reach the edge of town...", 1);
    cont_clr();
    typingText("You see a stranger approaching you", 1);
    cont_clr();
    typingText("Stranger: Who are you? I don't recognise you.\n\n", 1);
    cont_clr();
    typingText("The stranger is one of Paul's associates!\n\n'I need to play it cool' - You\n\n", 1);

    char choice;
    do
    {
        typingText("Dialogue options:\n", 1);
        typingText("(1) We've met before don't you remember?\n", 1);
        typingText("(2) I got here last night", 1);
        choice = _getch();
        switch (choice)
        {
        case '1':
        {
            char choice2;
            do
            {
                typingText("\n\nStranger: No I don't, care to jog my memory?\n", 1);
                typingText("(1) We met at the bar\n", 1);
                typingText("(2) We met at the church \n", 1);
                choice2 = _getch();
                switch (choice2)
                {
                case '1':
                {

                    char choice3;
                    do
                    {
                        typingText("\n\nStranger: Oh yeah? Then what was I drinking?\n", 1);
                        typingText("(1) Whisky\n", 1);
                        typingText("(2) Rum\n", 1);
                        typingText("(3) Beer\n", 1);
                        choice3 = _getch();
                        switch (choice3)
                        {
                        case '1':
                            typingText("\n\nStranger: You're lying, I never drink whisky!\n", 1);
                            if (shot.shootoutGame(inv))
                            {
                                Loot chest;
                                chest.chest_menu(10, 8, inv);
                                cont_clr();
                                typingText("After defeating the cowboy and taking his loot, a rundown church at the edge of town catches your eye...", 1);
                                cont_clr();
                                typingText("'That places empty...maybe we should check it out'- You", 1);
                                cont_clr();
                            }
                            else
                            {
                                typingText("Too slow, the cowboy shot you", 1);
                                typingText("You died!", 1);
                                abort();
                            }
                            break;

                        case '2':
                            typingText("\n\nStranger: Heh thats a lucky guess, what are you doing here anyways?\n", 1);
                            reasonForVisit(inv);
                            break;

                        case '3':
                            typingText("\n\nStranger: Lies!! I hate beer!\n", 1);
                            if (shot.shootoutGame(inv))
                            {
                                Loot chest;
                                chest.chest_menu(10, 8, inv);
                                cont_clr();
                                typingText("After defeating the cowboy and taking his loot, a rundown church at the edge of town catches your eye...", 1);
                                cont_clr();
                                typingText("'That places empty...maybe we should check it out'- You", 1);
                                cont_clr();
                            }
                            else
                            {
                                typingText("Too slow, the cowboy shot you", 1);
                                typingText("You died!", 1);
                                abort();
                            }
                            break;

                        default:
                            typingText("Invalid choice.\n", 1);
                            break;
                        }
                    } while (choice3 != '1' && choice3 != '2' && choice3 != '3');

                    break;
                }

                case '2':
                    typingText("\n\nStranger: You're lying! I'm an atheist!\n\nPrepare to die!!", 1);
                    if (shot.shootoutGame(inv))
                    {
                        Loot chest;
                        chest.chest_menu(10, 8, inv);
                        cont_clr();
                        typingText("After defeating the cowboy and taking his loot, a rundown church at the edge of town catches your eye...", 1);
                        cont_clr();
                        typingText("'That places empty...maybe we should check it out'- You", 1);
                        cont_clr();
                    }
                    else
                    {
                        typingText("Too slow, the cowboy shot you", 1);
                        typingText("You died!", 1);
                        abort();
                    }
                    break;

                default:
                    typingText("Invalid choice.\n", 1);
                    break;
                }
            } while (choice2 != '1' && choice2 != '2');

            break;
        }

        case '2':
            typingText("\n\nStranger: We don't take too kindly to new folks. What are you doing here?\n", 1);
            reasonForVisit(inv);
            break;

        default:
            typingText("Invalid choice.\n", 1);
            break;
        }
    } while (choice != '1' && choice != '2');
}

// SHTICK FUNCTIONS
void Narrative::reasonForVisit(Inventory &inv)
{
    Shootout shot;
    char choice;
    do
    {
        typingText("(1) I'm looking for Paul, I want to join the Crusty Crew.\n", 1);
        typingText("(2) None of your business.\n", 1);
        choice = _getch();
        switch (choice)
        {
        case '1':
            typingText("\n\nStranger: Check out the church, he's probably there reading his holy bible.\n", 1);
            cont_clr();
            typingText("Once the stranger leaves, you continue your path to the edge of town where the church resides...", 1);
            break;

        case '2':
            typingText("\n\nStranger: What did you just say to me?\n", 1);
            if (shot.shootoutGame(inv))
            {
                Loot chest;
                chest.chest_menu(10, 8, inv);
                cont_clr();
                typingText("After defeating the cowboy and taking his loot, a rundown church at the edge of town catches your eye...", 1);
                cont_clr();
                typingText("'That places empty...maybe we should check it out'- You", 1);
                cont_clr();
            }
            else
            {
                typingText("Too slow, the cowboy shot you", 1);
                typingText("You died!", 1);
                abort();
            }
            break;

        default:
            typingText("Invalid choice.\n", 1);
            break;
        }
    } while (choice != '1' && choice != '2');
}

// CHURCH DIALOGUE ---------------------------------------------------------------------------------------------------------------------------

void Narrative::churchDialogue(Inventory &inv, Player &player)
{

    typingText("The church smells of wood, and the atmosphere is chilly.", 1);
    cont_clr();
    typingText("Out of the corner of your eye, you spot something shiny in the wall.", 1);
    cont_clr();
    typingText("Looking closer, it seems to be a vault. Would you like to unlock it?\n\n", 1);

    char input;
    do
    {
        typingText("DIALOGUE OPTION:\n", 1);
        typingText("(1) Yes, I want to see what's inside.\n", 1);
        typingText("(2) No, I don't think that's the right thing to do.\n", 1);

        input = _getch();
        switch (input)
        {
        case '1':
            system("cls");
            typingText("*****THE ESTEEMED VAULT OF THE HOLY CHURCH*****\n     You have 1 attempt...\n\n", 1);
            typingText("'Hmm, it's a four-digit code... Where have I seen that before?'", 1);
            cont_clr();
            typingText("Please enter the code:\n", 1);
            unlockTheVault(inv, player);
            break;

        case '2':
            typingText("'What else is around here?' - You\n", 1);
            break;
        default:
            cerr << "Invalid input. Please try again.\n";
            cont_clr();
        }
    } while (input != '1' && input != '2');

    typingText("Looking around the empty church, you find a small notebook at the back of the altar.", 1);
    cont_clr();
    typingText("'Cave of Treasures... Interesting title.'", 1);
    cont_clr();
    typingText("You open the notebook to the most recent page.", 1);
    cont_clr();
    typingText("'Paul, the leader, resides in a cave 20 miles west of here with all his stolen bounty.\n\nThe secret route to the cave is marked on a map buried with Captain Smuchks.'", 1);
    cont_clr();
    typingText("'There doesn't seem to be anything else here. I'll go check outside.' - You", 1);
    cont_clr();
    typingText("***THE CEMETERY***\n\n", 1);
    typingText("'It's an eerie place around here.' - You\n\nYou start inspecting the gravestones.", 1);
    cont_clr();
    typingText("One particular name catches your eye...\n\n'Captain Tom Smuchks.' That's pretty lucky, eh? - You\n\n", 1);

    char choice;
    do
    {
        typingText("PATH OPTION:\n", 1);
        typingText("(1) Dig up this grave?\n", 1);
        typingText("(2) That's too much hassle; I don't need a map.\n", 1);
        switch (choice = getch())
        {
        case '1':
            graveDigging(inv, player);
            break;

        case '2':
            typingText("'I'll head west and find the cave. I have what I need.' - You", 1);
            cont_clr();
            typingText("Heading west, you begin your journey to Paul.", 1);
            cont_clr();
            typingText("On the way, you meet a travelling merchant.\n", 1);
            typingText("Merchant: 'Hey, wanna flip a coin and win a reward? Trust me, it's worth it!'\n", 1);
            char option;
            do
            {
                typingText("Would you like to:\n(1) Flip a coin with the merchant\n(2) Pass on the opportunity\n", 1);

                switch (option = _getch())
                {
                case '1':
                {
                    HeadsOrTails flippy;
                    if (flippy.gamble(13, 8, inv, player)) // buckskin coat, smith and wessen 642
                    {
                        typingText("Merchant: Congratulations!\nI told you it was worth it!", 1);
                    }
                    else
                    {
                        typingText("Merchant: Can't win 'em all, eh!\n", 1);
                        if (inv.getEquippedItem(1) != nullptr)
                        {
                            typingText("Enjoy the ", 1);
                            typingText(inv.getEquippedItem(0)->getName(), 1);
                        }
                    }
                    break;
                }
                case '2':
                    typingText("Alright then, I bid thee farewell", 1);
                    break;
                default:
                    typingText("Please enter 1 or 2.\n", 1);
                    break;
                }
                cont_clr();
            } while (option != '1' && option != '2');

            typingText("After many days of trekking through the wasteland, you finally reach the cave.", 1);
            cont_clr();
            hasMap = false;
            break;

        default:
            cerr << "Invalid input. Please try again.\n";
        }

    } while (choice != '1' && choice != '2');
}

// church functions:
void Narrative::unlockTheVault(Inventory &inv, Player &player)
{
    ShowCursor(true);
    string code;
    cin >> code;
    ShowCursor(false);
    if (code == "5185")
    {
        typingText("You have cracked the vault!", 1);
        cont_clr();
        typingText("You have unlocked a new weapon:\n--The Holy Bible--\nWould you like to equip it?\n", 1);
        inv.take(9, 0);
        inv.changeGCtr(9);
        cont_clr();
        // yes or no // idk how you wanna pick up weapons
    }
    else
    {
        typingText("You entered the wrong code.\n", 1);
        typingText("All the lights turn on, and the warden is alerted!\n", 1);
        typingText("'Hey, thief! We're going to have to take you away!' - Warden\n", 1);
        cont_clr();

        Enemy warden(20, "Church Warden", 1, inv, player);
        Loot chest;
        chest.chest_menu(4, 12, inv); // lever-action rifle, mysterious cowboy hat
        cont_clr();
    }
}

void Narrative::graveDigging(Inventory &inv, Player &player)
{
    typingText("\nWith a nearby shovel, you start digging.", 1);
    cont_clr();
    typingText("After a while, you hit something solid.", 1);
    cont_clr();
    typingText("Cracking the coffin open, a strong scent of death hits you...", 1);
    cont_clr();
    typingText("Pushing through the smell, you reach for the map... The captain's fingers twitch...", 1);
    cont_clr();
    typingText("The corpse shoots up and grabs your arm with bony fingers.\n\n'I think you're trying to steal something of mine, boy!' - Zombie Shmucks\n", 1);
    typingText("Jumping back, you reach for your weapon!", 1);
    cont_clr();

    // fight with zombie shmucks!!!
    Enemy shmucks(20, "Zombie", 3, inv, player);
    Loot chest;
    chest.chest_menu(6, 13, inv); // ak-47, buckskin coat

    typingText("After putting the zombie captain to rest, you see the crumpled map on the ground.", 1);
    cont_clr();
    typingText("Picking it up, you read the contents:\n\n", 1);
    typingText("'Secret tunnel to Paul's lair - avoid all his men!'", 1);
    cont_clr();
    typingText("'I'll head north through the secret tunnel and meet Paul when he least expects it!'", 1);
    cont_clr();
    hasMap = true;
}

// CAVE DIALOGUE -------------------------------------------------------------------------------------------------------------------------------------------------
void Narrative::caveDialogue(Inventory &inv, Player &player)
{

    if (hasMap == true) // if they beat they get the map, so the game reads this as true and the get the secret route.
    {
        mapRoute(inv, player);
    }
    else // if not they did not fight the zombie and get the map the go the normal way.
    {
        normalRoute(inv, player);
    }

    bossFight(inv, player);
}

// cave functions:
void Narrative::normalRoute(Inventory &inv, Player &player)
{
    typingText("Taking a deep breath, you step into the darkness of the cave...", 1);
    cont_clr();
    typingText("Paul knows you're here...", 1);
    cont_clr();
    // 2-3 fights to make it paul? or however many you want
    Enemy goon1(20, "Goon", 2, inv, player);
    Loot chest;
    chest.chest_menu(5, 15, inv); // winchester repeater, cattleman's carbine
    // dialogue

    // jacks fight here
    // dialogue

    typingText("After defeating all of Paul's goons, you reach the entrance to his residence.\n\nYou push open the door and enter Paul's lair.", 1);
    cont_clr();
}

void Narrative::mapRoute(Inventory &inv, Player &player)
{
    typingText("You have been trekking through the harsh mountains for hours, with no end in sight...", 1);
    cont_clr();
    typingText("Climbing over the next peak, you see a large entrance at the foot of the mountain...", 1);
    cont_clr();
    typingText("'We finally made it...' - You", 1);
    cont_clr();
    riddle(inv, player); // calls the riddle function
}

void Narrative::riddle(Inventory &inv, Player &player)
{
    typingText("Upon reaching the secret tunnel entrance, you find a giant troll guarding the gate.", 1);
    cont_clr();
    typingText("Brandishing his weapon, he turns to you...\n\n", 1);
    typingText("'You found this hidden entrance to the cave, but don't think passing will be easy...' - Troll", 1);
    cont_clr();
    typingText("'You have three attempts to solve this riddle.\n\nAnswer correctly, and you may pass. If not... you die.\n\nAre you ready?' - Troll", 1);
    cont_clr();

    string ans;
    bool correct = false;
    int const MAX_ATTEMPTS = 3;
    for (int i = 1; i <= MAX_ATTEMPTS; i++)
    {
        typingText("The more you take, the more you leave behind... What am I? - Troll\n", 1);

        typingText("Enter your answer: ", 1);
        cin >> ans;

        if (ans == "footsteps")
        {
            correct = true;
            break;
        }
        cout << "Incorrect! Attempts remaining: " << MAX_ATTEMPTS - i << '\n';
    }

    if (correct)
    {
        typingText("Correct! You may proceed through the tunnel.\n", 1);
        cont_clr();
        // go to paul
    }
    else
    {
        typingText("You have failed.\n", 1);
        typingText("You must fight the troll.", 1);
        cont_clr();
        // fight the troll
        Enemy troll(30, "Troll", 3, inv, player);
        Loot chest;
        chest.chest_menu(7, 8, inv); // platinum deagle, smith and wessen 642

        // if you win then go to paul
        typingText("You have defeated the troll. You may proceed through the tunnel...", 1);
        cont_clr();
    }

    typingText("Reaching the end of the tunnel, you push open a small wooden door.", 1);
    cont_clr();
}

void Narrative::bossFight(Inventory &inv, Player &player)
{
    Shootout shot;
    typingText("'I didn't expect you to make it this far, boy...' - Big Paul", 1);
    cont_clr();
    typingText("'You've come for my bounty, eh? Let's see if you can take it!' - Big Paul", 1);
    cont_clr();

    // fight paul
    Enemy paul(50, "Paul", 4, inv, player);
    // now add reaction speed test!, and add a bit of dialogue before? eg
    typingText("'OW! paul exclaims in pain.'\n'I have one more thing I know will stop you!!'", 1);
    cont_clr();
    typingText("You see paul reach for the revolver in his holster...", 1);
    cont_clr();
    if (shot.shootoutGame(inv))
    {
        typingText("sick shot pal",1);
        cont_clr();
    }
    else
    {
        typingText("Too slow, the cowboy shot you", 1);
        typingText("You died!", 1);
        abort();
    }

    // now reaction test

    typingText("******* CONGRATULATIONS! *******\n\n", 1);
    typingText("You have beaten Paul and ended his tyranny!", 1);
    cont_clr();
    typingText("You have received his bounty, \na ",1);
    cout << *inv.getItem(0)<<endl;
    typingText("The town rejoices at its newfound peace.", 1);
    cont_clr();
    typingText("Thank you for playing our game!\n", 5);
    // typingText("***** BOUNTY HUNTER *****", 5);
    cont_clr();
}

// displaying the narrative functions ---------------------------------------------------------------------------------------------------------------------------
void Narrative::typingText(std::string text, int delay)
{
    for (int i = 0; i < text.length(); i++)
    {
        cout << text[i];
        Sleep(delay); // Sleep for the specified delay in milliseconds
    }
}

void Narrative::cont_clr()
{
    cout << '\n';
    system("pause");
    system("cls");
}

void Narrative::ranAway()
{
    typingText("You flee into the crowd and disappear before the cowboy can catch up.", 5);
    cont_clr();
}