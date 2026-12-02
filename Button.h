#ifndef BUTTON_H
#define BUTTON_H

#include <Arduino.h>
#include "Display.h"

class Button {

    private:
    int pin;
    bool currState;
    bool prevState;

    public:
    Button(int pin);
    void update(int deltaTime);
    bool getState();
    bool isOn();
    bool justChanged();
    bool justPressed();
    void debug(Display display);
};




#endif