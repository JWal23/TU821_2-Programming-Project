#pragma once
#include <string>
#include <conio.h>
#include <chrono>

#include "Player.h"
#include "Narrative.h"
#include "Publican.h"

class Shootout
{
    private:
    void dialogue();
    double reactionTime = 0;

    public:
    void strangerDialogue();
    void reasonForVisit();
    void typingText(std::string text, int delay);
    void shootoutGame();
};
