#include "Audio.h"
#include <iostream>

using namespace std;

void Audio::Play(string message) {
    cout << "Audio playing: " << message << endl; //This is in case I want to play a specific message for emergency cases
}

void Audio::Play() {

    cout <<"Audio: Bell Ringing" << endl; //This is just for the default bell rings.
}
