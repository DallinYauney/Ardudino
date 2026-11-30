#include "Display.h"
// #include <string>

class Popup {
    public:
    // std::string firstLine;
    // std::string secondLine;
    Display lcd;
    String firstLine;
    String secondLine;
    int timer;

    Popup(Display lcd) :
    lcd(lcd)
    {}

    void display() {
        if(firstLine.length() != 0) {
            showLineCentered(lcd, firstLine, 1);
        }
        if(secondLine.length() != 0) {
            showLineCentered(lcd, secondLine, 2);
        }
    }

    void update(int deltaTime, bool gameStillGoing) {
        if(!gameStillGoing) {
            firstLine  = "You Died!";
            secondLine = "Game Over";
        }
    }

    void beginGame() {
        showLineCentered(lcd, "Welcome!", 1);
    }

    private:
    // void showLineCentered(Display display, std::string text, int row) {
    void showLineCentered(Display display, String text, int row) {
        int blanks = 16 - text.length();
        int startOffset = blanks / 2;
        display.writeTextAt(row, startOffset, text);
    }
};