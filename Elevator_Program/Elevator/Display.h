#ifndef DISPLAY_H
#define DISPLAY_H

#include<string>
using namespace std;

class Display{

    public:

    void Update_Display(string display, int floor);
    void Update_Display(string display);

    private:

    string display;

};

#endif
