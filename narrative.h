#pragma once

#include <string>
#include <iostream>

class Inventory;
class Player;

class Narrative
{
private:
    // functions of dialogue/events to fit into the main areas

    // home functions
    int outside_house(Inventory &inv, Player &player);
    int minidialogue();
    void ranAway();

    // bar functions
    void goToBar(Inventory &inv, Player &player);
    void investigateOutside(Inventory &inv, Player &player);
    void gambling(Inventory &inv, Player &player);

    //shtick functions
    void reasonForVisit(Inventory &inv);
    void shootoutGame(Inventory &inv);

    // church functions
    void unlockTheVault(Inventory &inv, Player &player);
    void graveDigging(Inventory &inv, Player &player);
    bool hasMap = false;

    // cave functions
    void mapRoute(Inventory &inv, Player &player);
    void normalRoute(Inventory &inv, Player &player);
    void riddle(Inventory &inv, Player &player);
    void bossFight(Inventory &inv, Player &player);

public:
    Narrative();
    ~Narrative();

    void typingText(std::string text, int delay);
    void intro(Inventory &inv);
    void cont_clr();

    // area dialogue - public so we can call them
    int homeDialogue(Inventory &inv, Player &player); // needs to be int so that it can return a value to then decide whether to go bar or shticks
    void barDialogue(Inventory &inv, Player &player);
    void shticksDialogue(Inventory &inv, Player &player);
    void churchDialogue(Inventory &inv, Player &player);
    void caveDialogue(Inventory &inv, Player &player);
};