#ifndef ECS_H
#define ECS_H

#include<string>
#include "Elevator.h"
//#include "Passenger.h"
using namespace std;

class Elevator;

class ECS{

    public:

    ECS(int Elevators, int floors);

    void ECS_Send_Signal(string signal, int i);
    void Connect();
    void Call_911();
    void Floor_Inform(int floor, int i);
    Elevator* getElevator(int i);
    Elevator* closestElevator(int floor);
    int getElevatorTracker();
    void delay(int sec);

    private:

    int ElevatorTracker;
    Elevator* ElevatorArray[];

};


#endif
