#include <iostream>
#include <windows.h>

#include "narrative.h"
#include "loot.h"
#include "Publican.h"
#include "Player.h"

using namespace std;

Narrative::Narrative() {}

Narrative::~Narrative() {}

// added the homesequence here which calls
// dialogue options related to home
// HOME DIALOGUE -------------------------------------------------------------------------------------------------------------------------
int Narrative::homeDialogue()
{
    intro();
    return outside_house();
}

// HOME FUNCTIONS:
void Narrative::intro() // intro sequence of the game, this is the first part of the game
{
    Inventory inv;
    Loot loot;
    void starter_chest_open();
    char choice;
    // must add input checking to make sure the user inputs a valid option, if not it will ask them to try again.

    // Add start menu here, with options to start a new game, load a game, settings etc.
    //  void startMenu();
    system("cls");
    typingText("You wake up....", 5);
    cont_clr();
    typingText("It's scortching hot outside", 5);
    cont_clr();
    typingText("That was a weird dream...5185, why do i remember those numbers?...", 5);
    // this will lead on to the fact they have gear left on the dresser from previus run
    cont_clr();
    typingText("Paul, a dangerous outlaw that you have been tasked by the town to defeat is on the loose.", 1);
    cont_clr();
    typingText("He is the boss of the crusty crew of outlaws and has a massive bounty on his head", 1);
    cont_clr();

    /*
     make sure to add the if:
     if(had gear and died){cout << "There seems to be a(n) " << ...
     ITEM_FROM_DEATH << " on the dresser \n I wonder why?" << endl
     update inventory to hold item}
    */

    typingText("You stand up and walk over to your storage chest and open it up", 5);
    cout << endl;
    loot.chest_menu(0, 2, inv); // creates a chest menu with a shotgun or a revolver, and passes inv object
}
    int Narrative::outside_house()
    {
        // int rtn = 0;
        char choice;
        typingText("You have exited the house and are now in the desert\n", 5);
        cont_clr();
        typingText("You see a small town in the distance, you walk towards it\n", 5);
        cont_clr();
        typingText("The air is dry and hot, you can feel the sweat dripping down your face\n", 5);
        cont_clr();
        cout << "*BANG*\n";
        typingText("You hear a gunshot in the distance, you look around and see a small group of people running towards you\n\n", 5);
        typingText("DIALOGUE OPTION:\n", 1);
        typingText("Would you like to ask them what's going on, or run away?\n", 1);
        typingText("1) Ask\n2) Run\n", 1);
        // dialogue was changed from this to being done in functions below, its much cleaner i advise you do the same
        char choic;
        do
        {
            switch (choic = _getch())
            {
            case '1':
                system("cls");
                return minidialogue();
                break;
            case '2':
            default:
                cout << "\nInvalid input\n.";
                cont_clr();
                return outside_house();
            }
        } while (choic != '1' && choic != '2');
    }

    int Narrative::minidialogue()
    {
        char choice;
        typingText("'Theres been a shootout in the bar.' - Passing Cowboy\n\n", 1);
        typingText("DIALOGUE OPTION:\n", 1);
        typingText("'Where is the bar?' (b)\n", 1);
        typingText("'Run away' (r)\n", 1);
        cin >> choice;
        choice = tolower(choice);
        // must add input checking to make sure the user inputs a valid option, if not it will ask them to try again.
        switch (choice)
        {
        case 'b':
            system("cls");
            typingText("'Its the big red wooden building in the middle of town. You can't miss it' - Passing Cowboy\n", 5);
            system("pause");
            typingText("\n'I guess I should go check it out' - You\n", 5);
            cont_clr();
            return 1; // calls the bar() function from game.cpp
        case 'r':
            system("cls");
            typingText("You have chosen to run away\n", 5);
            cont_clr();
            ranAway();
            return 2; // calls the shticks dialogue from game.cpp
        default:
            cout << " invalid input: try again.\n";
            cont_clr();
            return minidialogue();
        }
    }

    // BAR DIALOGUE -------------------------------------------------------------------------------------------------------------------------------

    void Narrative::barDialogue()
    {
        typingText("The bar smells like a mixture cigarettes, gunpowder and cheap alcohol.", 5);
        cont_clr();
        typingText("You hear shouting in the back of the bar.", 5);
        cont_clr();
        typingText("Path Option: \n", 1);
        typingText("Would you like to:\n", 1);
        typingText("(1) Go outside and investigate\n", 1);
        typingText("(2) Go get a drink at the bar\n", 1);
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
                cout << "Invalid input. Please try again.";
                cont_clr();
                barDialogue();
            }
        } while (key != '1' && key != '2');
    }

    // bar functions:
    void Narrative::goToBar()
    {
        typingText("\n\nWelcome!\n\nWhat can I get for you today?\n\n", 5);
        typingText("MENU:\n1.(...scutter bubbly, bubbly scutter...etc)\n\n", 1);
        // switch statement -  oisin, you can add something here for the scutter juice item or anything with the menu
        typingText("Would you be interested in playing a little game? It's high risk but also... high reward...\n\n", 1);
        typingText("DIALOGUE OPTION:\n", 1);
        typingText("(1) Yeah sure, why not... \n", 1);
        typingText("(2). Sorry I'm not so interested. I'd rather go outside and see what that noise is about.\n\n", 1);
        char key;
        do
        {
            key = _getch();
            switch (key)
            {
            case '1':
                typingText("That's what I like to hear.", 1);
                cont_clr();
                gambling(); // gambling minigame (function is defined below)

                typingText("'There is still something going on outside, I guess ill check it out' - You\n", 1);
                investigateOutside();
                break;
            case '2':
                investigateOutside();
                break;
            default:
                cout << key << " is invalid, Please try again.";
                cont_clr();
                goToBar();
            }
        } while (key != '1' && key != '2');
    }

    void Narrative::investigateOutside() // bar function
    {
        cont_clr();
        typingText("Outside you see an well known outlaw, Dusty longbottom, causing a ruckus.\n", 1);
        cont_clr();
        typingText("'Yall know im part of the crusty crew of outlaws! You owe big Paul money!!' - Dusty\n", 1);
        cont_clr();
        typingText("You catch the attention of the rustic cowboy you as you enter into the outside area.\n\n'Hey your that bounty hunter looking for Paul aint ya?' - Dusty", 1);
        cont_clr();
        // fight sequence:

        // end of fight sequence:
        typingText("Dusty roles on the ground in pain\n", 1);
        cont_clr();
        typingText("'Fine, I'll tell you what you want!'\n\n'Everything your looking for is in that old church at the end of town! I swear!'", 1);
        cont_clr();
        typingText("'A church? interesting... I'll go check it out.' - You\n", 1);
        cont_clr();
    }

    void Narrative::gambling() // bar function
    {
        // Oisin, you can add the gambling sequence here and some dialgoue if you feel like it.
    }

    // SHTICKS DIALOGUE -------------------------------------------------------------------------------------------------------------------------

    void Narrative::shticksDialogue()
    {
        cout << "outlaw stuff(jacks minigame and stuff)" << endl;
    }

    // CHURCH DIALOGUE ---------------------------------------------------------------------------------------------------------------------------

    void Narrative::churchDialogue()
    {

        typingText("The church smells woody and the atmosphere is chilly.", 5);
        cont_clr();
        typingText("In the corner of your eye you spot something shiny in the wall.", 5);
        cont_clr();
        typingText("Looking a little closer it seems to be a vault!.\n\nWould you like to unlock it?\n\n", 5);
        typingText("DIALOGUE OPTION\n", 1);
        typingText("(1) Yeah, I want to see whats inside.\n", 1);
        typingText("(2) No this is not the right thing to do.\n", 1);

        char key;
        cin >> key;
        switch (key)
        {
        case '1':
            typingText("*****THE ESTEEMED VAULT OF THE HOLY CHURCH*****\n     You have 1 attempt...\n\n", 1);
            typingText("'Hmmm its a 4 digit code... where have I seen that before...'.", 5);
            cont_clr();
            typingText("PLease enter the code\n\n", 1);
            unlockTheVault();
            break;

        case '2':
            typingText("\n'What else is around here?' - you", 1);
            break;
        default:
            cerr << "invalid input";
            churchDialogue(); // restarts the dialogue if its wrong for now
        }
        cont_clr();
        typingText("Looking around the empty church, you find a small notebook at the back of the altar", 1);
        cont_clr();
        typingText("'Cave Of Treasures.. interesting title...'", 1);
        cont_clr();
        typingText("You open the notebook to the most recent page", 1);
        cont_clr();
        typingText("'The boss Paul resides in a cave 20 miles west of here with all his stolen bounty.\n\nThe secret way to cave is found on a map buried in captain smchucks hand'", 1);
        cont_clr();
        typingText("'There doesn't seem to be anything else here, I'll go check outside' - You", 1);
        cont_clr();
        typingText("***THE CEMETARY***", 5);
        cont_clr();
        typingText("'It's an earie place around here' - You\n\nYou start inspecting the gravestones", 1);
        cont_clr();
        typingText("One particular name catches your eye...\n\n'Captain Tom Smuchks', thats pretty lucky ay? - You\n\n", 5);
        typingText("GAME OPTION:\n", 1);
        typingText("(1) dig this grave?\n", 1);
        typingText("(2) Thats to much hassle I dont need a map\n", 1);

        char choice;
        cin >> choice;
        switch (choice)
        {
        case '1':
            graveDigging();
            break;

        case '2':
            typingText("\n'I'll head west and find the cave, I have what i need.' - You", 1);
            cont_clr();
            typingText("Heading west you begin your journey to Paul.", 1);
            cont_clr();
            typingText("after many days of trecking through the wasteland you finally reach the cave.", 1);
            cont_clr();
            hasMap = false;
            break;

        default:
            cerr << "Invalid input. try again. ";
            churchDialogue(); // restarts whole dialogue
        }
    }

    // church functions:
    void Narrative::unlockTheVault()
    {
        int code;
        cin >> code;
        if (code == 5185)
        {
            typingText("\n\nYou have cracked the vault!", 1);
            cont_clr();
            typingText("You have unlocked a new weapen\n\n   --The Holy Bible--\n\n Would you like to equip it?", 1);
            // yes or no // idk how you wanna pick up weapons
        }
        else
        {
            typingText("You have entered the wrong code!!\n\n", 1);
            typingText("All the lights turn on and the warden is alerted!\n\n", 1);
            typingText("'Hey thief! We're going to have take you away!' - Warden\n", 1);
            // fight with the warden // lose restart
        }
    }

    void Narrative::graveDigging()
    {
        typingText("With a nearby shovel you start digging", 1);
        cont_clr();
        typingText("After a a good while you hit something solid.", 1);
        cont_clr();
        typingText("Cracking the coffin open, A strong scent of death hits you", 1);
        cont_clr();
        typingText("Pushing through the smell you reach for the map... the captains finger twitchs...", 1);
        cont_clr();
        typingText("The corpse shoots up and grabs your arm with bony fingers\n\n'I think you're trying to steal somethin of mine boy!' - Zombie Shmucks\n\n", 1);
        typingText("Jumping back you reach for your weapon!", 1);
        cont_clr();

        // fight with zombie shmucks!!!
        // if you lose you restart

        // if you win:
        typingText("After putting the zombie captain to rest, you see the crumbled map on the ground", 1);
        cont_clr();
        typingText("Picking it up, you read the contents\n\n\n", 1);
        typingText("'Secret tunnel to Pauls lair - avoiding all his men!'", 1);
        cont_clr();
        typingText("'I'll head north through the secret tunnel and meet Paul when he least expects it!'", 1);
        cont_clr();
        hasMap = true;
    }
}

int Narrative::minidialogue()
{
    char choice;
    typingText("'Theres been a shootout in the bar.' - Passing Cowboy\n\n", 1);
    typingText("DIALOGUE OPTION:\n", 1);
    typingText("'Where is the bar?' (b)\n", 1);
    typingText(" 'Run away' (r)\n", 1);
    cin >> choice;
    choice = tolower(choice);
    // must add input checking to make sure the user inputs a valid option, if not it will ask them to try again.
    switch (choice)
    {
    case 'b':
        system("cls");
        typingText("'Its the big red wooden building in the middle of town'\n'You can't miss it' - Passing Cowboy\n", 5);
        system("pause");
        typingText("'I guess I should go check it out' - You\n", 5);
        cont_clr();
        typingText("Paul knows you're here...", 1);
        cont_clr();
        // 2-3 fights to make it paul? or however many you want

        typingText("After defeating all of Pauls goons, you make it to the entrance of his residence.\n\nPushing the door open to walk into Pauls lair.", 1);
        cont_clr();
        // GO TO STICKS
    }

    void Narrative::mapRoute()
    {
        typingText("You have been trecking through the harsh mountains for hours now, with no end in sight...", 1);
        cont_clr();
        typingText("climbing over the next peak, you see a large entrance at the foot of the mountain...", 1);
        cont_clr();
        typingText("'We finally made it...' - You", 1);
        cont_clr();
        riddle(); // calls the riddle function
    }

    void Narrative::riddle()
    {
        typingText("Upon reaching the entrance secret tunnel, you are faced with a giant troll guarding the gate.", 1);
        cont_clr();
        typingText("Brandishing his weapon, he turns to you...\n\n ", 1);
        typingText("'You have found this unspoken entrance to the cave, but dont think its so easy to pass...' - Troll", 1);
        cont_clr();

        pub.pubText();

        break;
       
        default:
        cerr << "Invalid input. try again. ";
        churchDialogue(); // restarts whole dialogue
    }
   

}

// church functions:
void Narrative::unlockTheVault()
{
    int code;
    cin >> code;
    if(code == 5185)
    {
        typingText("\n\nYou have cracked the vault!",1);
        cont_clr();
        typingText("The more you take, the more you leave behind...What am I? - Troll\n\n\n", 1);

        string ans;
        bool correct = false;
        int const MAX_ATTEMPTS = 3;
        for (int i = 1; i <= MAX_ATTEMPTS; i++)
        {
            typingText("\nEnter you answer:", 1);
            cin >> ans;

            if (ans == "footsteps")
            {
                correct = true;
                break;
            }
            cout << "\nWRONG! Attempts remaining " << MAX_ATTEMPTS - i << "\n"
                 << endl;
        }

        if (correct)
        {
            typingText("\nCorrect. You may proceed through the tunnel...\n\n", 1);
            cont_clr();
            // go to paul
        }
        else
        {
            typingText("YOU HAVE FAILED...\n\n", 1);
            typingText("You must fight the troll.", 1);
            cont_clr();
            // fight the troll

            // if you win then go to paul
            typingText("You have defeated the troll. You may proceed through the tunnel...", 1);
            cont_clr();
        }

        typingText("Reaching the end of the tunnel. You push open the a small wooden door.", 1);
        cont_clr();
    }

    void Narrative::bossFight()
    {
        typingText("'I didnt expect you to make it this far boy...' - Big Paul", 1);
        cont_clr();
        typingText("'You have come for my bounty ay? Lets see if you can take it!' - Big Paul", 1);
        cont_clr();

        // fight paul

        typingText("*******CONGRATULATIONS*********\n\n", 1);
        typingText("You have beaten Paul and ended his tiereny!", 1);
        cont_clr();
        typingText("You have recieved his bounty and the town rejoices at their newfound peace.", 1);
        cont_clr();
        typingText("Thank you for playing our game!\n\n", 5);
        typingText("*****HOUNTY BUNTER*****", 5);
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

        return;
    }

    void Narrative::cont_clr()
    {
        cout << "\n\n";
        system("pause");
        system("cls");
    }

    void Narrative::ranAway()
    {
        typingText("You flee into the crowd and disappear before the cowboy can catch up.", 5);
        cout << "\n";
        cont_clr();
    }