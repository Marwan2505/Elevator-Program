#include "Sensor.h"
#include <iostream>
using namespace std;

bool Sensor::Overload(float weight) {
    float OverloadThreshold = 1000; //The threshold here is 1000kg, return the bool
    return weight > OverloadThreshold;
}

bool Sensor::Obstruction(bool obstacle){

    if (obstacle == true){
        cout << "Can't close door. Please remove the obstacle from the door" << endl; //This is in case of an obstacle. Sensor would return true
        return true;
    }

    return false;
}
