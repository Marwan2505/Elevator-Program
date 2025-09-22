#include "ECS.h"
#include "Elevator.h"
#include <iostream>
#include <QTime>

using namespace std;

ECS::ECS(int elevators, int floors){ //Constructor, Takes a number of elevators and max floors. 1 ECS for everyone

    for (int i = 0; i < elevators; i++) {
            ElevatorArray[i] = new Elevator(i+1, this, floors); //Elevator array, adds an elevator to each index
            ElevatorTracker++; //To check for the size of it.
            cout << "Elevator " << i+1 << " initialized." << endl; // Initialized just for checking
        }

}

void ECS::ECS_Send_Signal(string signal, int i) {//This takes a string but also an int i so we know which elevator to call. Edit: Apparently we just move all floors so this is unused.
    if (signal == "PowerOut") {//Power out, do the stuff and go to
        cout << "ECS: Power Outage detected. Executing emergency procedures" << endl;
        for (int x=0; x < getElevatorTracker(); x++){
            ElevatorArray[x]->getAudio().Play("There is a Power Outage. Moving to safe floor");
            ElevatorArray[x]->getDisplay().Update_Display("There is a Power Outage. Moving to safe floor");
            ElevatorArray[x]->UpdateDestination(1);
            ElevatorArray[x]->CheckFloorSensor(1);
        }
    } else if (signal == "Fire") {
        cout << "ECS: Fire alarm triggered. Activating fire response protocol" << endl;
        for (int x=0; x < getElevatorTracker(); x++){
            ElevatorArray[x]->getAudio().Play("The fire alarm has been triggered. Moving to safe floor");
            ElevatorArray[x]->getDisplay().Update_Display("There fire alarm has been triggered. Moving to safe floor");
            ElevatorArray[x]->UpdateDestination(1);
            ElevatorArray[x]->CheckFloorSensor(1);
        }
    } else if (signal == "Help") {
        cout << "ECS: Help requested from an elevator. Contacting emergency services..." << endl;
        Connect();
        delay(5);
        cout << "ECS: No respone..." << endl;
        Call_911();
    } else {
        cout << "ECS: Unknown signal received: " << signal << endl;
    }
}

void ECS::Connect() {
    cout << "ECS: Establishing connections with Emergency Services." << endl;
}

void ECS::Call_911() {
    cout << "ECS: Dialing 911 for emergency assistance." << endl;
}

void ECS::Floor_Inform(int floor, int i) {// This just informs the elevators where to go.

    cout << "ECS: Elevator " << ElevatorArray[i]->getElevatorNumber() <<" is currently on floor " << ElevatorArray[i]->GetCurrentFloor() << "." << endl;
    cout << "ECS: Instructing to move elevator to: " << floor << endl;
    ElevatorArray[i]->UpdateDestination(floor);
    ElevatorArray[i]->CheckFloorSensor(floor);
}

Elevator* ECS::getElevator(int index) {
  if (index < 0 || index >= ElevatorTracker) {
    return nullptr;
  }

  return ElevatorArray[index];
}


Elevator* ECS::closestElevator(int floor){// This is my closest elevator function, it basically takes the absolute distance from the passenger floor and then the closest is returned

    Elevator* closest = nullptr;
    int closestDistance = INT_MAX;

    for (int i = 0; i < ElevatorTracker; i++){
        Elevator* elevator = ElevatorArray[i];
        int distance = abs(elevator->GetCurrentFloor() - floor);

        if (distance < closestDistance) {
              closestDistance = distance;
              closest = elevator;
            }

    }

    return closest;
}

int ECS::getElevatorTracker(){

    return ElevatorTracker;// For the size of the elevator array
}

void ECS::delay(int sec) //This is the Qtimer stuff for the delays to make it seem more realistic
{
    QTime dieTime= QTime::currentTime().addSecs(sec);
    while (QTime::currentTime() < dieTime)
        QCoreApplication::processEvents(QEventLoop::AllEvents, 100);

}
