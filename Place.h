#pragma once

#include <iostream>
#include <string>

using namespace std;

// Place.h defines what and indivual location containes
// stores the location's names and descriptions

// other headers that are needed;
// #include "Enemy.h"
// #include "Loot.h"
// #include "Armour.h"

class Place
{
private:
    string PlaceName;        // stores name of the location
    string PlaceDescription; // stores the description of place

public:
    Place();                         // default constructor
    Place(string name, string desc); // overloaded constructor:initialises name and description of place
    ~Place();                        // destructor

    // functions
    void displayPlace(); // function to display place's name and description

    string getPlaceName();        // returns place name
    string getPLaceDescription(); // returns place description
};

