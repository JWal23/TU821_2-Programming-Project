#pragma once

#include <string>
#include <iostream>

class Narrative
{
private:
    // smaller functions of dialogue to fit into the main areas.
    void outside_house();
    void dialogueOneA();
    void dialogueTwoA();
    int minidialogue();
    void ranAway();
   
    // bar functions
    void goToBar();
    void investigateOutside();
    void gambling();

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