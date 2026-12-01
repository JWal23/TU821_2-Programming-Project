#pragma once

#include "HealthBar.h"
#include "Player.h"

class Inventory;

class Enemy
{
private:
    int eCtr = 0;
    int difclty;
    int turnBasedCombat(Inventory &inventory, Player& player);
    int baddyHp;
    std::string baddysName;
    void setBaddyHp(int hp) { baddyHp = hp; }
    void setBaddyName(std::string name) { baddysName = name; }
    void baddysGo(int dif, Inventory &inventory, Player& player, GunsNArmour *armour);
public:
    void setDifficulty(int dif){difclty = dif;} // lower number is harder!, 1 will mean baddy will always damage...
    int getDifficulty(){return difclty;}

    Enemy(int eHp, std::string name, int difficulty, Inventory &inventory, Player &player);
    
    int getBaddyHp() { return baddyHp; }
    std::string getBaddyName() { return baddysName; }
    void reload(int *ammos, int maxAmmos);
};