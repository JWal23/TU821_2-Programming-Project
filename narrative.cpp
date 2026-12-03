#include <iostream>
#include <windows.h>

#include "narrative.h"
#include "loot.h"
#include "Publican.h"
#include "Player.h"

using namespace std;

Narrative::Narrative() {}

Narrative::~Narrative() {}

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
    typingText("That was a weird dream", 5);
    // this will lead on to the fact they have gear left on the dresser from previus run
    cont_clr();

    /*
     make sure to add the if:
     if(had gear and died){cout << "There seems to be a(n) " << ...
     ITEM_FROM_DEATH << " on the dresser \n I wonder why?" << endl
     update inventory to hold item}
    */

    do
    {
        typingText("You stand up and walk over to your storage chest...", 5);
        cout << endl;
        typingText("Would you like to open it, or exit through the front door?", 5);
        cout << endl;
        typingText("Open (O)", 1);
        cout << "\n";
        typingText("\nExit(E)\n", 1);
        cout << endl; // First dialogue option
        cin >> choice;

        choice = tolower(choice);
        if (choice != 'o' && choice != 'e')
        {
            typingText("Please enter an shown input\n", 1);
            cont_clr();
        } // if the user inputs anything other than 'o' or 'e', it will display an error message
          // and ask them to try again

    } while (choice != 'o' && choice != 'e'); // while loop will keep asking the user for input until they enter a valid option

    if (choice == 'o')
    {
        loot.chest_menu(0, 2, inv);
    }
    else if (choice == 'e')
    {
        typingText("You have exited through the front door\n", 5);
        // this skips the chest squence and goes straight outside with no gear.
        cont_clr();
    }
}

void Narrative::outside_house()
{
    char choice;
    typingText("You have exited the house and are now in the desert\n", 5);
    cont_clr();
    typingText("You see a small town in the distance, you walk towards it\n", 5);
    cont_clr();
    typingText("The air is dry and hot, you can feel the sweat dripping down your face\n", 5);
    cont_clr();
    typingText("You hear a gunshot in the distance, you look around and see a small group of people running towards you\n\n", 5);
    typingText("DIALOGUE OPTION:\n", 1);
    typingText("Would you like to ask them what's going on, or run away?\n", 1);
    typingText("Ask (a)\n Run (r)\n", 1);
    // dialogue was changed from this to being done in functions below, its much cleaner i advise you do the same
    cin >> choice;
    choice = tolower(choice);
    // must add input checking to make sure the user inputs a valid option, if not it will ask them to try again.
    switch (choice)
    {
    case 'a':
        system("cls");
        dialogueOneA();
        break;
    case 'r':
        system("cls");
        typingText("You have chosen to run away\n", 5);
        cont_clr();
        ranAway();
        return;
    }

    typingText("You have entered the town, and see the big red wooden building the cowboy was talking about\n", 5);
    cont_clr();
    typingText("You can smell the gunpowder in the air, and see smoke rising from behind the bar.\n", 5);
    cont_clr();
    typingText("You can hear the sound of gunfire and shouting coming from inside the bar.\n", 5);
    cont_clr();
    typingText("You look to your right and see the sheriff's station.", 5);
    cont_clr();
   // dialogueTwoA();
}


// added the homesequence here which calls
// dialogue options related to home
int Narrative::homeDialogue()
{
    intro();
    outside_house();
    dialogueOneA();
    minidialogue();
    // still need to figure out what to do with in between dialogue
    return minidialogue();
}

void Narrative::barDialogue()
// do i need to define the functions globally or can i do it in their own dialogue functions??
{   
    cout << "bar stuff" << endl;
    

    typingText("The Bar smells like a mixture cigarettes, gunpowder and cheap alcohol.", 5);
    cont_clr();
    typingText("You hear shouting in the back of the bar.", 5);
    cont_clr();
    typingText("Path Option: \n", 1);
    typingText("Would you like to:", 1);
    typingText("1. Go outside and investigate", 1);
    typingText("2. Go get a drink at the bar", 1);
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
            cout << key << " is invalid, Please try again.";
            cont_clr();
        }
    } while (key != '1' && key != '2');


}

void Narrative::shticksDialogue()
{   
    cout << "outlaw stuff" << endl;
}

void Narrative::churchDialogue()
{
    cout << "holy spiel" << endl;


}

void Narrative::caveDialogue()
{
    cout << " Paul's Cave" << endl;
}

void Narrative::dialogueOneA()
{
    char choice;
    system("cls");
    typingText("'Theres been a shootout in the bar.' - Passing Cowboy\n\n", 5);
    typingText("DIALOGUE OPTION:\n", 1);
    typingText("'Why was there a shootout?' (w)\n", 1);
    typingText("'Where is the bar?' (b)\n", 1);
    cin >> choice;
    choice = tolower(choice);
    // must add input checking to make sure the user inputs a valid option, if not it will ask them to try again.
    switch (choice)
    {
    case 'w':
        system("cls");
        typingText("'I don't know. \n'Theres always shootouts at the bar'\n 'But I sure as hell ain't stickin' around!' - Passing Cowboy\n", 5);
        system("pause");
        minidialogue();
        break;
    case 'b':
        system("cls");
        typingText("'Its the big red wooden building in the middle of town'\n'You can't miss it' - Passing Cowboy\n\n", 5);
        cont_clr();
        typingText("'I guess I should go check it out' - You\n", 5);
        cont_clr();
        
        barDialogue(); // goes to the bar
        break;
    }
}
int Narrative::minidialogue()
{
    char choice;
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

        // barDialogue(); // chose to go to the bar.
        return 1;
       // break;
    case 'r':
        system("cls");
        typingText("You have chosen to run away\n", 5);
        cont_clr();

        ranAway();
        
         // shticksDialogue(); // chose to run away so now he goes to the shticks;
        return 2;      
        //break;
        default:
        cout << " invalid input: try again.\n";
        minidialogue();
        break;
        // return minidialogue();
    }
    return 0;
}

void Narrative::dialogueTwoA()
{
    char choice;
    typingText("Path Option:\n(A)Go to the bar\n(B)Go inside the Sheriff's office and ask why they arent doing anything\n", 1);
    cin >> choice;
    choice = tolower(choice);
    // must add input checking to make sure the user inputs a valid option, if not it will ask them to try again.
    switch (choice)
    {
    case 'a':
    {
        Publican pub;
        system("cls");
        typingText("You have chosen to go into the bar\n", 5);
        cont_clr();

        pub.pubText();

        break;
    }
    case 'b':
        system("cls");
        typingText("You have chosen to go to the sheriff's office\n", 5);
        // doesnt have to be sherriffs, could be whatever you want it to be, just make sure to change the text in the cout statement above
        cont_clr();
        // Sheriff's office sequence here
        break;
    }
}

void Narrative::ranAway()
{
    typingText("You flee into the crowd and disappear before the cowboy can catch up.", 5);
    cout << "\n";
    cont_clr();
}

void Narrative::goToBar() // bar function
{
     typingText("Welcome!\nWhat can I get for you today?\n", 5);
        typingText("MENU:\n1.(...scutter bubbly, bubbly scutter...etc)\n", 1);
        // switch statement
        typingText("Would you be interested in playing a little game?\nIt high risk but also... high reward...\n",1);
        typingText("(1) Yeah sure, why not... ", 1);
        typingText("(2). Sorry I'm not so interested. I'd rather go outside and see what that noise is about.", 1);
        char key;
        do
        {
            key = _getch();
            switch (key)
            {
            case '1':
                typingText("That's what I like to hear.",1);
                gambling(); // gambling sequence called
                
                typingText("There is still something going on outside, I guess ill check it out - You\n",1);
                investigateOutside();
                break;
            case '2':
                investigateOutside();
                break;
            default:
                cout << key << " is invalid, Please try again.";
                cont_clr();
            }
        } while (key != '1' && key != '2');

}

void Narrative::investigateOutside() // bar function
{
       // this is where the fight will happen
        typingText("Outside you see an well known outlaw, Dusty longbottom, causing a ruckus.\n",1);
        cont_clr();
        typingText("Yall know im part of the crusty crew of outlaws! You owe big Paul money!! - Dusty\n",1);
        cont_clr();
        typingText("You catch the attention of the rustic cowboy you as you enter into the outside area.\nHey your that bounty hunter looking for Paul aint ya? - Dusty",1);
        cont_clr();
        // fight sequence:

        // end of fight sequence:
        typingText("Dusty roles on the ground in pain\n",1);
        cont_clr();
        typingText("Fine, I'll tell you what you want!\n Everything your looking for is in that old church at the end of town! I swear!",1);
        cont_clr();
        typingText("...- You\n",1);

        // church dialogue??
        churchDialogue(); // goes to the church (i should be calling the array so theres a descrition attached to the place too)
}

void Narrative::gambling() // bar function
{
    // Oisin, you can add the gambling sequence here and some dialgoue if you feel like it.
}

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