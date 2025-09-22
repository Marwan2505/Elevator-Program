#ifndef BUTTON_H
#define BUTTON_H

#include<string>
using namespace std;
#include "ECS.h"

class Button{

    public:

    Button(ECS& ecs);

    void Button_Pressed(int floor, string To, int index);
    void Button_Pressed(string OpenCloseHelp);
    void Button_Pressed(int floor, int index);

    private:

    ECS& ecs;
    Elevator* elevator;

};


#endif
