#include "Passenger.h"
#include "Elevator.h"
#include "Button.h"
#include <iostream>

using namespace std;

//This is the specific constructor for Passenger for testing purposes
Passenger::Passenger(int initFloor, float initWeight, int initDestination, Elevator* initElevator, ECS& initEcs, bool inside, int id)
    : destination(initDestination), weight(initWeight), floor(initFloor), elevator(initElevator), ecs(initEcs), inside(inside), id(id) {
}

//This is the constructor we use.
Passenger::Passenger(ECS& ecs, int id): ecs(ecs), id(id){ //Each passenger gets an ECS and an ID.

    this->destination = 1; //Destination for the places they want to go to
    this->weight = 70; //Weight which is a float
    this->floor = 1; //Floor they are currently in
    this->elevator = nullptr; //The elevator they are assigned in when calling for it. Initialyy null
    this->inside = false; //A bool if they're inside or not/

}

//Simple enter. It takes an int so we know which elevator we need to enter
void Passenger::Enter(int i) {
    if (ecs.getElevator(i) == nullptr){
            cout << "Passenger " << id << " has no assigned elevator" << endl; //If null, just return an error. Never happens anyways
            return;
    }
    cout << "Passenger " << id << " enters the elevator." << endl;
    if (!elevator->AddWeight(this->weight)) {
            cout << "Cannot enter. Elevator is overloaded." << endl; //Add weight so passenger is inside
            return;
        }
    elevator->AddWeight(weight);
    inside = true; //Set inside as true so we can't press other buttons


}

//Simple exit
void Passenger::Exit() {
    if (floor != destination){
        return; //If not at the destination don't exit. This is because of the case if multiple passengers are in the elevator and they leave at different floors
    }
    cout << "Passenger " << id << " exits the elevator." << endl;
    elevator->RemoveWeight(this->weight); //Remove weight to exit
    inside = false; //Set inside as false
    elevator->Close(false); //Close false because of obstacle
    SetElevator(nullptr); //Remove the elevator pointer assosciated to the passenger

}

//This is the first kind of press, for up and down only
void Passenger::Press(int floor, string To, int index) {
    if (inside == true){
        cout << "You can't press this button. You're inside an elevator" << endl; //Can't call this if we're inside an elevator
        return;
    }
    if (elevator == nullptr){
        cout << "No elevator exists for some reason" << endl; //Just for error checking, never happens
        return;
    }
    cout << "Passenger " << id << " presses " << To << " button from floor " << floor << "." << endl;
    if (To == "up") {
            Button upButton(ecs);
            upButton.Button_Pressed(floor, "up", getElevatorIndexForPassenger());
            this->destination = floor; //Might seem confusing but since my elevators are in a list I need to check which index is assosciated with the passenger
            Enter(index); //Enter that index
        } else if (To == "down") {
            Button downButton(ecs);
            downButton.Button_Pressed(floor, "down", getElevatorIndexForPassenger());
            this->destination = floor;
            Enter(index);
        }

}

//This is for the floor buttons
void Passenger::Press(int destination) {
    if (inside == false){
        cout << "You can't press this button. You're not inside an elevator" << endl; //If we're not inside then we can't press it
        return;
}
    cout << "Passenger " << id << " inside the elevator presses the button for floor " << destination << "." << endl;
    Button FloorButton(ecs);
    FloorButton.Button_Pressed(destination, getElevatorIndexForPassenger()); //Same as Above in the other press
    if (elevator->GetCurrentFloor() != destination){
        return; //This is to make sure that the passenger doesn't leave if the destination of the passenger is not the same as the floor of the elevator. I do this twice for some reason.
    }
    Exit();
    this->floor = destination;

}

//Self explanatory
void Passenger::Press_Help() {
    if (inside == false){
        cout << "You can't press this button. You're not inside an elevator" << endl;
        return;
}
    cout << "Passenger " << id << " presses the help button." << endl;
    Button HelpButton(ecs);
    HelpButton.Button_Pressed("Help");
}


//Self explanatory
void Passenger::Press_Open() {
    if (inside == false){
        cout << "You can't press this button. You're not inside an elevator" << endl;
        return;
}
    cout << "Passenger " << id << " presses the button to open the doors." << endl;
    Button OpenButton(ecs);
    OpenButton.Button_Pressed("Open");
}

//Self explanatory
void Passenger::Press_Close() {
    if (inside == false){
        cout << "You can't press this button. You're not inside an elevator" << endl;
        return;
}
    cout << "Passenger " << id << " presses the button to close the doors." << endl;
    Button CloseButton(ecs);
    CloseButton.Button_Pressed("Close");
}

void Passenger::SetElevator(Elevator* el){

    this->elevator = el;
}

int Passenger::getFloor(){

    return this->floor;
}

ECS& Passenger::getECS(){

    return this->ecs;
}

//This is a bit weird, check lines for comments
int Passenger::getElevatorIndexForPassenger() {
  if (elevator != nullptr){
      return elevator->getElevatorNumber()-1; //If I already have an elevator allocated then just return the number-1 since the number is always 1 higher than the index
  }
  SetElevator(ecs.closestElevator(getFloor()));//Set elevator as the closest to the passenger
  for (int i = 0; i < ecs.getElevatorTracker(); i++) {
    if (this->elevator == ecs.getElevator(i)) { //Then get the specific index of whatever we set
      return i;
    }
  }

  return -1; //For error checking
}
