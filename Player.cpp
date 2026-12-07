#include <fstream>

#include "Player.h"
#include "narrative.h"

const int MAXGARRAY = 14; // number can change idk how many guns we will need.
Inventory::Inventory()
{
    allGunsNArmour = new GunsNArmour *[MAXGARRAY];
    //guns
    allGunsNArmour[0] = new GunsNArmour("Tin of Beans", ItemTier::Gun, 1, 1, 0); // name, gun or armour, damage, ammo, extrahp.
    allGunsNArmour[1] = new GunsNArmour("Pocket Derringer", ItemTier::Gun, 2, 5, 0);
    allGunsNArmour[2] = new GunsNArmour("Revolver", ItemTier::Gun, 2, 6, 0);
    allGunsNArmour[3] = new GunsNArmour("Double-Barrel Shotgun", ItemTier::Gun, 5, 2, 0);
    allGunsNArmour[4] = new GunsNArmour("Lever-Action Rifle", ItemTier::Gun, 7, 1, 0);
    allGunsNArmour[5] = new GunsNArmour("Winchester Repeater", ItemTier::Gun, 5, 5, 0);
    allGunsNArmour[6] = new GunsNArmour("AK-47", ItemTier::Gun, 6, 30, 0);
    allGunsNArmour[7] = new GunsNArmour("Platinum Deagle", ItemTier::Gun, 8, 7, 0);
    allGunsNArmour[8] = new GunsNArmour("Smith and Wessen 642", ItemTier::Gun, 10, 5, 0);
    allGunsNArmour[9] = new GunsNArmour("Holy Bible", ItemTier::Gun, 100, 100, 0);
    //armour
    allGunsNArmour[10] = new GunsNArmour("Leather Jacket", ItemTier::Armour, 0, 0, 2);
    allGunsNArmour[11] = new GunsNArmour("Cowboy Boots", ItemTier::Armour, 0, 0, 5);
    allGunsNArmour[12] = new GunsNArmour("Mysterious Cowboy Hat", ItemTier::Armour, 0, 0, 10); // quite how this hat
    // saves your whole person from taking damage is a mystery
    allGunsNArmour[13] = new GunsNArmour("Buckskin Coat", ItemTier::Armour, 0, 0, 15);
    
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
    setHp(5);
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

bool Player::loadCharacter(Inventory &inventory, Place &place)
{
    Narrative nar;
    bool rtn;
    fstream readFile("userInfo.txt", ios::in); // read from file
    if (!readFile.is_open())
    {
        cerr << "User File failed to open\nSave file has been lost or has not been created." << endl;
        return false;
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
        int savedLoc, savedGun, savedArmour;

        if (!(readFile >> savedLoc >> savedGun >> savedArmour))
        {
            cerr << "Saved game data is incomplete." << endl;
            rtn = false;
        }
        else if (savedLoc < 0 || savedLoc > 4 ||
                 savedGun < 0 || savedGun >= MAXGARRAY ||
                 inventory.getItem(savedGun)->getTier() != ItemTier::Gun ||
                 (savedArmour != -1 &&
                  (savedArmour < 0 || savedArmour >= MAXGARRAY ||
                   inventory.getItem(savedArmour)->getTier() != ItemTier::Armour)))
        {
            cerr << "Some saved data is invalid." << endl;
            rtn = false;
        }
        else
        {
            place.placeCtr = savedLoc;

            inventory.items[0] = nullptr;
            inventory.items[1] = nullptr;
            inventory.gCtr = 0;
            inventory.aCtr = 0;

            if (savedLoc != 0) // Home starts with no equipment
            {
                inventory.gCtr = savedGun;
                inventory.take(savedGun, 0);

                if (savedArmour != -1)
                {
                    inventory.aCtr = savedArmour;
                    inventory.take(savedArmour, 1);
                }
            }

            rtn = true;
        }
    }
    else
    {
        cout << "Incorrect username or password\n";
        system("pause");
        system("cls");
        rtn = false;
    }

    readFile.close();
    return rtn;
}

void Player::saveState(Inventory &inventory, Place &place) // make bool
{
    GunsNArmour *gun = inventory.items[0];
    if (gun == nullptr || inventory.gCtr < 0 || inventory.gCtr >= MAXGARRAY || inventory.getItem(inventory.gCtr) != gun || gun->getTier() != ItemTier::Gun)
    {
        cerr << "Cannot save: invalid gun in inventory." << endl;
        return;
    }

    GunsNArmour *armour = inventory.items[1];
    if (armour != nullptr &&
        (inventory.aCtr < 0 || inventory.aCtr >= MAXGARRAY || inventory.getItem(inventory.aCtr) != armour || armour->getTier() != ItemTier::Armour))
    {
        cerr << "Cannot save: invalid armour in inventory." << endl;
        return;
    }

    fstream writeTo("userInfo.txt", ios::out);
    if (!writeTo.is_open())
    {
        cerr << "User File failed to open" << endl;
        return;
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

    nar.typingText("\nLocation: ", 1);
    nar.typingText(place.getPlacename(), 1);
    writeTo << getUser() << endl;
    writeTo << password << endl;
    writeTo << place.placeCtr << endl;
    writeTo << inventory.gCtr << endl;
    cout << "\n\n";
    if (armour != nullptr)
    {
        writeTo << inventory.aCtr << endl;
    }
    else
    {
        writeTo << -1 << endl; // writes -1 if no armour is saved
    }

    writeTo.close();
    system("pause");
    system("cls");
}