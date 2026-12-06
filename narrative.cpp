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

    typingText("You stand up and walk over to your storage chest and open it up", 5);
    cout << endl;
    loot.chest_menu(0, 2, inv); // creates a chest menu with a shotgun or a revolver, and passes inv object

    // else if (choice == 'e')
    // {
    // typingText("You have exited through the front door\n", 5);
    // this skips the chest squence and goes straight outside with no gear.
    // cont_clr();
    // } For simplicity sake make it so you always get a gun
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
            dialogueOneA();
            break;
        case '2':
            system("cls");
            typingText("You have chosen to run away\n", 5);
            cont_clr();
            ranAway(); // doill add what heppens when they run here!
            return;
        }
    } while (choic != '1' && choic != '2');

    typingText("You have entered the town, and see the big red wooden building the cowboy was talking about\n", 5);
    cont_clr();
    typingText("You can smell the gunpowder in the air, and see smoke rising from behind the bar.\n", 5);
    cont_clr();
    typingText("You can hear the sound of gunfire and shouting coming from inside the bar.\n", 5);
    cont_clr();
    typingText("You look to your right and see the sheriff's station.", 5);
    cont_clr();
    dialogueTwoA();
}

void Narrative::cont_clr()
{
    cout << "\n\n";
    system("pause");
    system("cls");
}

// added the homesequence here which calls
// dialogue options related to home
void Narrative::homeDialougue()
{
    intro();
    outside_house();
    dialogueOneA();
    // still need to figure out what to do with in between dialogue
}

void Narrative::barDialogue()
{
    cout << "bar stuff" << endl;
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
    typingText("1) 'Why was there a shootout?'\n", 1);
    typingText("2) 'Where is the bar?'\n", 1);
    char choie;
    do
    {
        switch (choie = _getch())
        {
        case '1':
            system("cls");
            typingText("'I don't know. \n'Theres always shootouts at the bar'\n 'But I sure as hell ain't stickin' around!' - Passing Cowboy\n", 5);
            system("pause");
            minidialogue();
            break;
        case '2':
            system("cls");
            typingText("'Its the big red wooden building in the middle of town'\n'You can't miss it' - Passing Cowboy\n\n", 5);
            cont_clr();
            typingText("'I guess I should go check it out' - You\n", 5);
            cont_clr();
            break;
        }
    } while (choie != '1' && choie != '2');
}
void Narrative::minidialogue()
{
    char choice;
    typingText("DIALOGUE OPTION:\n", 1);
    typingText("1) 'Where is the bar?'\n", 1);
    typingText("2) 'Run away' (r)\n", 1);

    do
    {
        switch (choice = getch())
        {
        case '1':
            system("cls");
            typingText("'Its the big red wooden building in the middle of town'\n'You can't miss it' - Passing Cowboy\n", 5);
            system("pause");
            typingText("'I guess I should go check it out' - You\n", 5);
            cont_clr();
            break;
        case '2':
            system("cls");
            typingText("You have chosen to run away\n", 5);
            cont_clr();
            ranAway(); // ADD WHAT HAPPENS WHEN YOU RUN HERE!
            break;
        }
    } while (choice != '1' && choice != '2');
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

        pub.pubText();// DOILL ADD WHAT HAPPENS IN THE BAR HERE!

        break;
    }
    case 'b':
        system("cls");
        typingText("You have chosen to go to the sheriff's office\n", 5);
// DIOLL U CAN CHANGE THIS TO CHURCH ?
        cont_clr();
//CHURCH HERE
        break;
    }
}

void Narrative::ranAway()
{
    typingText("You flee into the crowd and disappear before the cowboy can catch up.", 5);
    cout << "\n";
    cont_clr();
    //GO TO STICKS
}

void Narrative::DoillSequence()
{
    // Doill sequence here
    //  oisin sucks  - excuse me!
    cout << "is this working\n";
    cout << "is it stillworking ";
    cout << "idk is it";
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