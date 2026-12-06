#pragma once

#include <string>
#include <iostream>


class Narrative
{
private:
    
    // functions of dialogue/events to fit into the main areas

    // home functions 
    int outside_house();
    int minidialogue();
    void ranAway();
   
    // bar functions
    void goToBar();
    void investigateOutside();
    void gambling();

    // church functions
    void unlockTheVault();
    void graveDigging();
    bool hasMap = false;
    
    // cave functions
    void mapRoute();
    void normalRoute();
    void riddle();
    void bossFight();
    
public:
    Narrative();
    ~Narrative();

    void typingText(std::string text, int delay);
    void intro();
    void cont_clr();

    // area dialogue - public so we can call them
    int homeDialogue(); // needs to be int so that it can return a value to then decide whether to go bar or shticks
    void barDialogue();
    void shticksDialogue();
    void churchDialogue();
    void caveDialogue();
};