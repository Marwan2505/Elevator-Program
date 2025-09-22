#ifndef AUDIO_H
#define AUDIO_H


#include<string>
using namespace std;

class Audio{

    public:

    void Play(string message);
    void Play();

    private:

    string message;

};

#endif