#include "Display.h"
#include "Button.h"
// #include <string>

class Popup {
    public:
    // std::string firstLine;
    // std::string secondLine;
    // Display &lcd;
    String firstLine;
    String secondLine;
    bool gameGoodSoFar;
    int timer;

    // Popup(Display lcd) :
    // lcd(lcd),
    Popup():
    gameGoodSoFar(true)
    {}

    void display(Display display) {
        if(secondLine.length() != 0) {
            showLineCentered(display, secondLine, 1);
        }
        if(firstLine.length() != 0) {
            showLineCentered(display, firstLine, 0);
        }
    }

    bool update(int deltaTime, bool gameStillGoing, Button &button, Display display) {
        if(!gameStillGoing && gameGoodSoFar) {
            // Game just ended
            firstLine  = "Game Over!";
            secondLine = "Press To Restart";

            display.clear();

            gameGoodSoFar = false;

            // return true;
            return button.justPressed();
        }

        if(!gameStillGoing) {
            return button.justPressed();
        }

        return false;
    }

    void beginGame(Display display) {
        showLineCentered(display, "Welcome!", 0);
        showLineCentered(display, "Button to Jump!", 1);
    }

    private:
    // void showLineCentered(Display display, std::string text, int row) {
    void showLineCentered(Display display, String text, int row) {
        int blanks = 16 - text.length();
        int startOffset = blanks / 2;
        display.writeTextAt(row, startOffset, text);
    }
};