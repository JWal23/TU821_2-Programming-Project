#pragma once

#include <iostream>
#include <conio.h>

#include "tiers.h"
#include "place.h"

using namespace std;

const int MAXGARRAY = 16; // number can change idk how many guns we will need.

class Inventory;

class Player
{
private:
    Inventory *inventory;
    string password;
    string userName;

    int hp;
    int xtraHp;

public:
    Player();
    ~Player();

    int getHp() { return hp; }
    void setHp(int hlth) { hp = hlth; }

    int getXtraHp() { return xtraHp; }
    void setXtraHp(int xtr) { xtraHp = xtr; }
    void addXtraHp(int xtr) { xtraHp += xtr; } // unused in final version

    string getUser() { return userName; }

    void characterCreator();
    bool loadCharacter(Inventory &inventory, Place &place);
    void saveState(Inventory &inventory, Place &place);
};

class GunsNArmour
{
private:
    ItemTier tier;
    int damage;
    int ammo;
    int bonusHp;
    string gunName;

public:
    GunsNArmour(string gName, ItemTier tierValue, int damageValue, int ammoValue, int bonusHPValue)
    {
        gunName = gName;
        tier = tierValue;
        damage = damageValue;
        ammo = ammoValue;
        bonusHp = bonusHPValue;
    }
    int getDamage() { return damage; }
    int getAmmo() { return ammo; }
    int getBonusHp() { return bonusHp; }
    string getName() { return gunName; }
    ItemTier getTier() { return tier; }
    friend ostream &operator<<(ostream &, GunsNArmour &);
};

class Inventory
{
private:
    GunsNArmour *allGunsNArmour[MAXGARRAY];
    int counter;

public:
    Inventory();
    ~Inventory();
    void take(int gunTake, int gOrA);
    GunsNArmour *items[2];
    GunsNArmour *getItem(int index);
    int gCtr = -1;
    int aCtr = -1;
    void changeGCtr(int x) { gCtr = x; }
    void changeACtr(int x) { aCtr = x; }
};