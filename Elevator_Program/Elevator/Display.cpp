#include "Display.h"
#include <iostream>

using namespace std;

void Display::Update_Display(string display, int floor) {
    cout << "Display updated: " << display << " " << floor << endl; //This is for the floor messages when a floor button is pressed
}

void Display::Update_Display(string display) {

    cout << "Display: " << display << "." << endl; //This is for emergency cases and other things
}

