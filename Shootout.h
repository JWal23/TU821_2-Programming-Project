#pragma once
#include <string>
#include <conio.h>

#include "Player.h"
#include "Narrative.h"
#include "Publican.h"

class Shootout
{
    private:
    void dialogue();

    public:
    void strangerDialogue();
    void reasonForVisit();
    void typingText(std::string text, int delay);

};