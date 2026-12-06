#pragma once

#include <iostream>
#include <string>
#include <windows.h>
#include <conio.h>
#include <fstream>

#include "narrative.h"
#include "loot.h"
#include "AtkBar.h"
#include "PlaceManager.h"
#include "Player.h"

enum GameState
{
    MENU,
    Play,
    Settings,
    Instructions,
    Exit,
    DEVSKIPPER,
};

class Game
{
private:
    GameState currentState;

    // game objects
    Narrative story;      // creates a narrative object belonging to game
    PlaceManager manager; // creates a placemanager object belonging to game
    Player plr;

    bool g_isRunning;

    bool Initl();

    void ProcInpts();
    void Update();
    void Draw();
    void devSkip(Player& player, Inventory& inventory);

    // starts the game
    // void startAdventure(); // controls the progression through the locations // DK

    // area functions - this will hold each areas dialogue functions and event functions
    void home(Inventory& inv, Player& player);
    void bar(Inventory& inv, Player& player);
    void shticks(Inventory& inv, Player& player);
    void church(Inventory& inv, Player& player);
    void cave(Inventory& inv, Player& player);

public:

    Game();
    ~Game();

    void Run();
};
