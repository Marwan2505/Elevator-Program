#include "Elevator.h"
#include "ECS.h"
#include "Display.h"
#include "Audio.h"
#include <iostream>
#define MAX_FLOORS 4

using namespace std;

//Many constructors for testing yes, but this is the one where I can manipulate all variables
Elevator::Elevator(int number, int floor, float weight, int destination, bool passenger)
    : Elevator_Number(number), currentFloor(floor), Overload_Weight(weight), destination(destination), passenger(passenger) {

    max_floor = 4;
}

//This was a default constructor
Elevator::Elevator(): Elevator_Number(1), currentFloor(1), Overload_Weight(1000), destination(1), passenger(false){

    max_floor = 4;
}

//This is the one we use for ECS and this assignment, everything is set as default but the elevator number and max floor can be manipulated by the ECS
Elevator::Elevator(int number, ECS* ecs, int max_floor): Elevator_Number(number), ecs(ecs), max_floor(max_floor) {

    this->currentFloor = 4;//Current floor it is at
    this->Overload_Weight = 1000;//The overload MAX
    this->destination = 4;//The destination it tries to get to
    this->passenger = false;//If a passenger is inside or not
}

void Elevator::Elevator_Send_Signal(string signal) {
    if (signal == "Help") {
        cout << "Elevator " << getElevatorNumber() << " is sending a 'Help' signal to ECS." << endl;// Sends a help signal to the ECS, passes in the index too
        ecs->ECS_Send_Signal(signal, Elevator_Number-1);//The index is just the number of the elevator-1
    }
}

int Elevator::Move_Up() {
    if (currentFloor < max_floor) {//This basically moves up by 1 and we just increment
        currentFloor++;
        cout << "Elevator " << Elevator_Number << " moving up to floor " << currentFloor << endl;
        delay(5);
        ElevatorDisplay.Update_Display("Currently at floor: ", currentFloor);
    } else {
        cout << "Elevator " << Elevator_Number << " is already at the top floor." << endl;
    }
    return currentFloor;
}

int Elevator::Move_Down() {
    if (currentFloor > 1) {//This is to move down by 1 and we decrement
        currentFloor--;
        cout << "Elevator " << Elevator_Number << " moving down to floor " << currentFloor << endl;
        delay(5);
        ElevatorDisplay.Update_Display("Currently at floor: ", currentFloor);
    } else {
        cout << "Elevator " << Elevator_Number << " is already at the ground floor." << endl;
    }
    return currentFloor;
}

void Elevator::Open() {
    cout << "Elevator " << Elevator_Number << " doors opening." << endl; //Self explanatory
}

void Elevator::Close(bool obstacle) {//We have a bool in case of an obstacle, for testing purposes too.
    if (ElevatorSensor.Obstruction(obstacle) == true){
            ElevatorAudio.Play("WARNING. Remove obstacle");
            ElevatorDisplay.Update_Display("Please remove the obstacle from the door");
            return;
    }
    cout << "Elevator " << Elevator_Number << " doors closing." << endl;
}

void Elevator::CheckFloorSensor(int destination) {
    if (currentFloor == destination){
        cout << "We are already at floor " << currentFloor << endl;//This is the meat and potatoes, this basically simulates the Elevator moving
        return;
    }
    Close(false);//Close Doors
    ElevatorAudio.Play();//Play bells
    this->currentFloor = GetCurrentFloor();//ge tthe current floor
    cout << "Elevator " << Elevator_Number << " is now at floor " << currentFloor << endl;
    while (destination != currentFloor){//Loop until we reach destination
        if (currentFloor < destination){
            Move_Up();
        }
        else if (currentFloor > destination){
            Move_Down();
        }
    }
    ElevatorAudio.Play();//Play bells
    cout << "Elevator " << getElevatorNumber() << " has arrived at floor " << destination << endl;
    Open();//Open doors

}

bool Elevator::AddWeight(float passengerWeight) {
    if (ElevatorSensor.Overload(currentWeight + passengerWeight) == false) {
        currentWeight += passengerWeight; //Adding weight, return true if not overloaded
        passenger = true;
        return true;
    } else {
        ElevatorAudio.Play("The Elevator is overloaded. Please lighten the weight load");
        ElevatorDisplay.Update_Display("The Elevator is overloaded. Please lighten the weight load");//Overloaded error.
        return false;
    }
}

bool Elevator::RemoveWeight(float passengerWeight) {
    if (currentWeight - passengerWeight >= 0) {
        currentWeight -= passengerWeight;
        if (currentWeight == 0){//Like above but opposite
            passenger = false;
        }
        return true;
    } else {
        return false;
    }
}

int Elevator::GetCurrentFloor(){
    return currentFloor;
}

void Elevator::UpdateCurrentFloor(int floor){

    currentFloor = floor;
}

void Elevator::UpdateDestination(int floor){

    destination = floor;
}

int Elevator::getDestination(){

    return this->destination;
}

int Elevator::getElevatorNumber(){

    return this->Elevator_Number;
}

void Elevator::SetECS(ECS& ecsSys){

    ecs = &ecsSys;
}

void Elevator::SetMaxFloor(int max){

    this->max_floor = max;
}

void Elevator::delay(int sec)//Delay by 5 seconds
{
    QTime dieTime= QTime::currentTime().addSecs(sec);
    while (QTime::currentTime() < dieTime)
        QCoreApplication::processEvents(QEventLoop::AllEvents, 100);

}

Audio Elevator::getAudio(){

    return ElevatorAudio;
}


Display Elevator::getDisplay(){

    return ElevatorDisplay;
}

Sensor Elevator::getSensor(){

    return ElevatorSensor;
}

int Elevator::getO_Weight(){

    return this->Overload_Weight;
}
