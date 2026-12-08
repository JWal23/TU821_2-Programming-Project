#include <fstream>

#include "Player.h"
#include "narrative.h"

Inventory::Inventory()
{
    // guns
    allGunsNArmour[0] = new GunsNArmour("Tin of Beans", ItemTier::Gun, 1, 1, 0); // name, gun or armour, damage, ammo, extrahp.
    allGunsNArmour[1] = new GunsNArmour("Pocket Derringer", ItemTier::Gun, 3, 3, 0);
    allGunsNArmour[2] = new GunsNArmour("Revolver", ItemTier::Gun, 2, 6, 0);
    allGunsNArmour[3] = new GunsNArmour("Double-Barrel Shotgun", ItemTier::Gun, 5, 2, 0);
    allGunsNArmour[4] = new GunsNArmour("Lever-Action Rifle", ItemTier::Gun, 7, 1, 0);
    allGunsNArmour[5] = new GunsNArmour("Winchester Repeater", ItemTier::Gun, 5, 5, 0);
    allGunsNArmour[6] = new GunsNArmour("AK-47", ItemTier::Gun, 6, 30, 0);
    allGunsNArmour[7] = new GunsNArmour("Platinum Deagle", ItemTier::Gun, 8, 7, 0);
    allGunsNArmour[8] = new GunsNArmour("Smith and Wessen 642", ItemTier::Gun, 10, 5, 0);
    allGunsNArmour[9] = new GunsNArmour("Holy Bible", ItemTier::Gun, 100, 100, 0);
    // armour
    allGunsNArmour[10] = new GunsNArmour("Leather Jacket", ItemTier::Armour, 0, 0, 2);
    allGunsNArmour[11] = new GunsNArmour("Cowboy Boots", ItemTier::Armour, 0, 0, 5);
    allGunsNArmour[12] = new GunsNArmour("Mysterious Cowboy Hat", ItemTier::Armour, 0, 0, 10); // quite how this hat
    // saves your whole person from taking damage is a mystery
    allGunsNArmour[13] = new GunsNArmour("Buckskin Coat", ItemTier::Armour, 0, 0, 15);
    //dang it we need more guns
    allGunsNArmour[14] = new GunsNArmour("Frontier Peacemaker", ItemTier::Gun, 3, 5, 0);
    allGunsNArmour[15] = new GunsNArmour("Cattleman's Carbine", ItemTier::Gun, 5, 4, 0);

    setEquippedItem(0, nullptr); // for guns
    setEquippedItem(1, nullptr); // for armour
}

Inventory::~Inventory()
{
    for (int ctr = 0; ctr < MAXGARRAY; ctr++)
    {
        delete allGunsNArmour[ctr];
    }
}

void Inventory::take(int gunTake, int gOrA)
{
    cout << "\n\nAdded to inventory: " << *allGunsNArmour[gunTake];
    setEquippedItem(gOrA, allGunsNArmour[gunTake]);
    if (gOrA == 0)
        changeGCtr(gunTake);
    else
        changeACtr(gunTake);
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
    cout << "What would you like to name your character?" << endl;
    cin >> userName;
    writeFile << userName << endl; // saves username followed by newline
    cout << "Choose a password for this account." << endl;
    cin >> password;
    writeFile << password << endl; // saves password followed by newline
    cout << "Username and password saved.\n";
    nar.cont_clr();
    writeFile.close();
    cout << "Character created for " << userName << ".\n";
}

bool Player::loadCharacter(Inventory &inventory, Place &place)
{
    Narrative nar;
    bool rtn;
    fstream readFile("userInfo.txt", ios::in); // read from file
    if (!readFile.is_open())
    {
        cerr << "User file failed to open.\nThe save file may be missing or lost." << endl;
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
            place.setPlaceCtr(savedLoc);

            inventory.setEquippedItem(0, nullptr);
            inventory.setEquippedItem(1, nullptr);
            inventory.changeGCtr(-1);
            inventory.changeACtr(-1);

            if (savedLoc != 0) // Home starts with no equipment
            {
                inventory.changeGCtr(savedGun);
                inventory.take(savedGun, 0);

                if (savedArmour != -1)
                {
                    inventory.changeACtr(savedArmour);
                    inventory.take(savedArmour, 1);
                }
            }

            rtn = true;
        }
    }
    else
    {
        cout << "Incorrect username or password.\n";
        system("pause");
        system("cls");
        rtn = false;
    }

    readFile.close();
    return rtn;
}

void Player::saveState(Inventory &inventory, Place &place) // make bool
{
    GunsNArmour *gun = inventory.getEquippedItem(0);
    if (gun == nullptr || inventory.getGCtr() < 0 || inventory.getGCtr() >= MAXGARRAY || inventory.getItem(inventory.getGCtr()) != gun || gun->getTier() != ItemTier::Gun)
    {
        cerr << "Cannot save: the inventory has no valid gun." << endl;
        return;
    }

    GunsNArmour *armour = inventory.getEquippedItem(1);
    if (armour != nullptr &&
        (inventory.getACtr() < 0 || inventory.getACtr() >= MAXGARRAY || inventory.getItem(inventory.getACtr()) != armour || armour->getTier() != ItemTier::Armour))
    {
        cerr << "Cannot save: the armour in the inventory is invalid." << endl;
        return;
    }

    fstream writeTo("userInfo.txt", ios::out);
    if (!writeTo.is_open())
    {
        cerr << "User file failed to open." << endl;
        return;
    }

    Narrative nar;
    nar.typingText("Saving inventory and current location for ", 1);
    nar.typingText(getUser(), 1);
    nar.typingText(":\nInventory:\n", 1);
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
    writeTo << place.getPlaceCtr() << endl;
    writeTo << inventory.getGCtr() << endl;
    cout << '\n';
    if (armour != nullptr)
    {
        writeTo << inventory.getACtr() << endl;
    }
    else
    {
        writeTo << -1 << endl; // writes -1 if no armour is saved
    }

    writeTo.close();
    system("pause");
    system("cls");
}

ostream &operator<<(ostream &os, GunsNArmour &g)
{
    Narrative nar;
    os << g.getName();
    if (g.getTier() == ItemTier::Gun)
    {
        nar.typingText(" - Ammo: ", 1);
        os << g.getAmmo();
        if (g.getAmmo() == 1)
            nar.typingText(" round; damage: ", 1);
        else
            nar.typingText(" rounds; damage: ", 1);
        os << g.getDamage();
        nar.typingText(".", 1);
        os << endl;
    }
    else
    {
        nar.typingText(" - Bonus HP: ", 1);
        os << g.getBonusHp();
        nar.typingText(".", 1);
        os << endl;
    }
    return os;
}