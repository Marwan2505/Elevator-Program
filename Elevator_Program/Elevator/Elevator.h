#ifndef ELEVATOR_H
#define ELEVATOR_H

#include "Sensor.h"
#include "Display.h"
#include "Audio.h"
#include "ECS.h"
#include<QTime>
#include<QEventLoop>
#include<QCoreApplication>
#include <string>

class ECS;

class Elevator {

public:
    Elevator(int number, int floor, float weight, int destination, bool passenger);
    Elevator();
    Elevator(int number, ECS* ecs, int max_floor);

    void Elevator_Send_Signal(string signal);
    int Move_Up();
    int Move_Down();
    void Open();
    void Close(bool obstacle);
    void CheckFloorSensor(int destination);
    bool AddWeight(float passengerWeight);
    bool RemoveWeight(float passengerWeight);
    int GetCurrentFloor();
    void UpdateCurrentFloor(int floor);
    void UpdateDestination(int floor);
    int getDestination();
    int getElevatorNumber();
    void SetECS(ECS& ecsSys);
    void SetMaxFloor(int max);
    void delay(int sec);
    float getOverload_Weight();
    Audio getAudio();
    Display getDisplay();
    Sensor getSensor();
    int getO_Weight();

private:

    int Elevator_Number;
    int currentFloor;
    float Overload_Weight;
    float currentWeight;
    int destination;
    Sensor ElevatorSensor;
    Display ElevatorDisplay;
    Audio ElevatorAudio;
    ECS* ecs;
    bool passenger;
    int max_floor;

};

#endif
