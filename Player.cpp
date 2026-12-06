#include <fstream>

#include "Player.h"
#include "narrative.h"

const int MAXGARRAY = 8; // number can change idk how many guns we will need.
Inventory::Inventory()
{
    allGunsNArmour = new GunsNArmour *[MAXGARRAY];
    allGunsNArmour[0] = new GunsNArmour("Revolver", ItemTier::Gun, 2, 6, 0); // name, gun or armour, damage, ammo, extrahp.
    allGunsNArmour[1] = new GunsNArmour("Shotgun", ItemTier::Gun, 5, 2, 0);
    allGunsNArmour[2] = new GunsNArmour("Platinum Deagle", ItemTier::Gun, 8, 7, 0);
    allGunsNArmour[3] = new GunsNArmour("Holy Bible", ItemTier::Gun, 100, 100, 0);
    allGunsNArmour[4] = new GunsNArmour("AK-47", ItemTier::Gun, 6, 30, 0);
    allGunsNArmour[5] = new GunsNArmour("Leather Jacket", ItemTier::Armour, 0, 0, 2);
    allGunsNArmour[6] = new GunsNArmour("Mysterious Cowboy Hat", ItemTier::Armour, 0, 0, 10); // quite how this hat
    // saves your whole person from taking damage is a mystery
    allGunsNArmour[7] = new GunsNArmour("Scutter Juice", ItemTier::Gun, 1, 1, 0);
    // allGunsNArmour[8] = new GunsNArmour("Nothing", ItemTier::Armour, 0, 0, 0); // dont need
    items[0] = nullptr; // for guns
    items[1] = nullptr; // for armour
}

Inventory::~Inventory()
{
    for (int ctr = 0; ctr < MAXGARRAY; ctr++)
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

void Player::characterCreator() // make bool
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
    cout << userName << endl;
}

void Player::loadCharacter(Inventory &inventory) // should make bool
{
    Narrative nar;
    fstream readFile("userInfo.txt", ios::in); // read from file
    if (!readFile.is_open())
    {
        cerr << "User File failed to open\nSave file has been lost or has not been created." << endl;
        return; // false
    }
    string storedUser, storedPass;
    getline(readFile, storedUser);
    getline(readFile, storedPass);

    cout << "****Player Login****" << endl;
    cout << "Enter your username:" << endl;
    cin >> userName;
    cout << "Enter your password:" << endl;
    cin >> password;

    if (userName == storedUser && password == storedPass)
    {
        cout << "Username and password correct\n";
        // add getting the location and inventory here (make a function) // guns done
        // then add go to them [need doill to finish his part first]

        if (readFile >> inventory.gCtr)
        {
            if (inventory.gCtr < MAXGARRAY && inventory.gCtr >= 0)
                if (inventory.getItem(inventory.gCtr)->getTier() == ItemTier::Gun)
                    inventory.take(inventory.gCtr, 0);
        }
        if (readFile >> inventory.aCtr)
        {
            if (inventory.aCtr < MAXGARRAY && inventory.aCtr >= 0)
                if (inventory.getItem(inventory.aCtr)->getTier() == ItemTier::Armour)
                    inventory.take(inventory.aCtr, 1);
        }

        // string exampleVar;
        // readFile >> exampleVar;
        //"DOILL PUT A STRING VARIABLE HERE TO SAVE THE LOCATION TO IT YOU CAN THEN USE THAT VARIABLE TO"
        //"CALL THE LOCATION EG goto("exampleVar"), AND exampleVar IS A STRING EG HOUSE!!"
    }
    else
    {
        cout << "Incorrect username or password\n";
        system("pause");
        system("cls");
        loadCharacter(inventory);
    }

    readFile.close();
}

void Player::saveState(Inventory &inventory) // make bool
{
    // Validate inventory before opening the file so invalid data won't truncate the save.
    GunsNArmour *gun = inventory.items[0];
    if (gun == nullptr || inventory.gCtr < 0 
    || inventory.gCtr >= MAXGARRAY || inventory.getItem(inventory.gCtr) != gun 
    || gun->getTier() != ItemTier::Gun)
    {
        cerr << "Cannot save: invalid gun in inventory." << endl;
        return;
    }

    // Armour is optional; validate it only when the slot is occupied.
    GunsNArmour *armour = inventory.items[1];
    if (armour != nullptr &&
        (inventory.aCtr < 0 || inventory.aCtr >= MAXGARRAY 
        || inventory.getItem(inventory.aCtr) != armour 
        || armour->getTier() != ItemTier::Armour))
    {
        cerr << "Cannot save: invalid armour in inventory." << endl;
        return;
    }

    fstream writeTo("userInfo.txt", ios::out);
    if (!writeTo.is_open())
    {
        cerr << "User File failed to open" << endl;
        return; // false
    }

    Narrative nar;
    nar.typingText("Saving inventory and current location for ", 1);
    nar.typingText(getUser(), 1);
    nar.typingText("\nSaving:\n", 1);
    nar.typingText("1) ", 1);
    nar.typingText(gun->getName(), 1);
    if (armour != nullptr)
    {
        nar.typingText("\n2) ", 1);
        nar.typingText(armour->getName(), 1);
    }

    //  nar.typingText("\n3) ", 1);
    //  nar.typingText("DOILL PUT THE LOCATION NAME HERE!", 1);
    writeTo << getUser() << endl;
    writeTo << password << endl;
    writeTo << inventory.gCtr << endl;
    if (armour != nullptr)
        writeTo << inventory.aCtr << endl;

    //  writeTo << "DOILL PUT THE PLACE NAME HERE, YOU SHOULD USE A FUNCTION TO AUTOMATICALLY DETECT WHAT IT IS!" << endl;

    writeTo.close();
}