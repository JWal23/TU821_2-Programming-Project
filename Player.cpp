#include <fstream>

#include "Player.h"
#include "narrative.h"

const int MAXGARRAY = 7;
Inventory::Inventory()
{
    allGunsNArmour = new GunsNArmour *[MAXGARRAY];                // number can change idk how many guns we will need.
    allGunsNArmour[0] = new GunsNArmour("Revolver", ItemTier::Gun, 2, 6, 0); // name, gun or armour, damage, ammo, extrahp.
    allGunsNArmour[1] = new GunsNArmour("Shotgun", ItemTier::Gun, 5, 2, 0);
    allGunsNArmour[2] = new GunsNArmour("Platinum Deagle", ItemTier::Gun, 8, 7, 0);
    allGunsNArmour[3] = new GunsNArmour("Holy Bible", ItemTier::Gun, 100, 100, 0);
    allGunsNArmour[4] = new GunsNArmour("AK-47", ItemTier::Gun, 3, 30, 0);
    allGunsNArmour[5] = new GunsNArmour("Leather Jacket", ItemTier::Armour, 0, 0, 2);
    allGunsNArmour[6] = new GunsNArmour("OP Armour", ItemTier::Armour, 0, 0, 10);
    items[0] = nullptr; // for guns
    items[1] = nullptr; // for armour
}

Inventory::~Inventory()
{
    for (int ctr = 0; ctr < 6; ctr++)
    {
        delete allGunsNArmour[ctr];
    }
    delete[] allGunsNArmour;
}

void Inventory::take(int gunTake, int gOrA)
{
    cout << "taking " << allGunsNArmour[gunTake]->getName() << endl;
    items[gOrA] = allGunsNArmour[gunTake];
}

GunsNArmour *Inventory::getItem(int index)
{
    return allGunsNArmour[index]; 
}

Player::Player()
{
    setHp(3);
    setXtraHp(0);
}

Player::~Player() = default;

void Player::characterCreator()
{
    Narrative nar;
    cout << "****Character Creator****" << endl;
    fstream writeFile("userInfo.txt", ios::out); // write to file
    cout << "What would you like to name your character? " << endl;
    cin >> userName;
    writeFile << userName << endl; // saves username followed by newline
    cout << "\nChoose a password for this account." << endl;
    cin >> password;
    writeFile << password << endl; // saves password followed by newline
    cout << "\nNew Username and Password saved.";
    nar.cont_clr();
    writeFile.close();
    cout << userName <<endl;
}

void Player::loadCharacter()
{
    Narrative nar;
    fstream readFile("userInfo.txt", ios::in);
    string storedUser, storedPass;
    getline(readFile, storedUser);
    getline(readFile, storedPass);
    if (!readFile.is_open())
        cerr << "User File failed to open, please create a new user." << endl;

    cout << "****Player Login****" << endl;
    cout << "Enter your username:" << endl;
    cin >> userName;
    cout << "Enter your password:" << endl;
    cin >> password;
    if (userName == storedUser && password == storedPass)
    {
        cout << "Username and password correct\n";
        //add getting the location and inventory here (make a function)
        //then add go to them [need doill to finish his part first]
    }
    else
    {
        cout << "Incorrect username or password\n";
        system("pause");
        system("cls");
        loadCharacter();
    }
    readFile.close();
}

void Player::saveState(Inventory& inventory)
{
    Narrative nar;
    nar.typingText("Saving inventory and current location for ",1);
    nar.typingText(getUser(),1);
    nar.typingText("\nSaving:\n1)",1);
    nar.typingText(inventory.items[0]->getName(),1);
    nar.typingText("\n2) ",1);
    nar.typingText(inventory.items[1]->getName(),1);

    fstream writeTo("userInfo.txt", ios::out);
    writeTo << inventory.gCtr << endl; 
    //gCtr wont work!
    // how to get the index number of the gun??
    
}