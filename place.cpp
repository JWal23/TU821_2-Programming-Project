#include "narrative.h"
#include "Place.h"

Place::Place()
{
    PlaceName = "N/A";
    PlaceDescription = "N/A";
}

Place::Place(string name, string desc)
{
    PlaceName = name;
    PlaceDescription = desc;
}

void Place::displayPlace() // displays name and desc
{
    cout << "\n\nYou have entered: " << PlaceName << " - " << PlaceDescription << "\n\n" << endl;
}

string Place::getPlaceName() // returns place name
{
    return PlaceName;
}

string Place::getPLaceDescription() // returns place desc
{
    return PlaceDescription;
}

Place::~Place() = default;

