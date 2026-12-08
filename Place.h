#pragma once

#include <iostream>
#include <string>

using namespace std;

// Place.h defines what and indivual location containes
// stores the location's names and descriptions

class Place
{
private:
    string PlaceName;        // stores name of the location
    string PlaceDescription; // stores the description of place
    int placeCtr = 0;

public:
    Place();                         // default constructor
    Place(string name, string desc); // overloaded constructor:initialises name and description of place

    ~Place();                        // destructor

    // functions
    void displayPlace(); // function to display place's name and description

    string getPlacename();        // returns place name
    string getPLaceDescription(); // returns place description
    int getPlaceCtr() { return placeCtr; }
    void setPlaceCtr(int ctr) { placeCtr = ctr; }
};
