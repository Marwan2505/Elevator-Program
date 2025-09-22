#include<string>
using namespace std;

#include "Elevator.h"
#include "Button.h"

class Passenger{

    public:

    Passenger(int initFloor, float initWeight, int initDestination, Elevator* elevator, ECS& ecs, bool inside, int id);
    Passenger(ECS& ecs, int id);

    void SetElevator(Elevator* elevator);
    void Enter(int i);
    void Exit();
    void Press(int floor, string To, int index);
    void Press(int destination);
    void Press_Help();
    void Press_Open();
    void Press_Close();
    int getFloor();
    ECS& getECS();
    int getElevatorIndexForPassenger();

    private:

    int destination;
    float weight;
    int floor;
    Elevator* elevator;
    ECS& ecs;
    bool inside;
    int id;

};
