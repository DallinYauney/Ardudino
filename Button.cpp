#include "Button.h"

Button::Button(int pin) :
    pin(pin)
    {
        pinMode(pin, INPUT);
    }

void Button::update(int deltaTime) {
    prevState = currState;
    currState = getState();
}

bool Button::getState() {
    return digitalRead(pin);
}

bool Button::isOn() {
    return digitalRead(pin);
}

bool Button::justChanged() {
    return (currState != prevState);
}

bool Button::justPressed() {
    return (isOn() && justChanged());
}

bool Button::justReleased() {
    return (!isOn() && justChanged());
}

void Button::debug(Display display) {
    char output;
    if(isOn()) {
        output = 'y';
    } else {
        output = 'n';
    }

    display.writeCharAt(0,1,output);

    if(justChanged()) {
        output = 'y';
    } else {
        output = 'n';
    }

    display.writeCharAt(0,0,output);
}