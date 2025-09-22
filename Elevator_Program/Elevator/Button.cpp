#include "Button.h"
#include "Elevator.h"
#include "ECS.h"
#include <iostream>
#include<string>
using namespace std;

Button::Button(ECS& ecs) : ecs(ecs) { //Every button needs to connect to an ECS since I call for ECS functions here
}

void Button::Button_Pressed(int floor, int index) {

    ecs.Floor_Inform(floor, index); //Here I need the index of the elevator being used and the floor we go to. The functions are explained at those functions
}

void Button::Button_Pressed(int floor, string To, int index){

    cout << "Calling ECS to move to the passenger at floor: " << floor << endl;
    cout << "The passenger wants to move: " << To << endl; //This is meant for the up and down buttons only
    ecs.Floor_Inform(floor, index);
}

void Button::Button_Pressed(string OpenCloseHelp){

    if (OpenCloseHelp == "Help"){
        elevator->Elevator_Send_Signal(OpenCloseHelp); //This is for the emergency case of Help and the Open and Close buttons.
    }

    else if (OpenCloseHelp == "Open"){
            cout << "Passenger pressed the open door button" << endl; //This is for open
    }

    else if (OpenCloseHelp == "Close"){
                cout << "Passenger pressed the close door button" << endl; //This is for close
            }
}

