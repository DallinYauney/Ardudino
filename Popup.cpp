#include "Display.h"
#include "Button.h"
// #include <string>

class Popup {
    public:
    // std::string firstLine;
    // std::string secondLine;
    Display *lcd;
    String firstLine;
    String secondLine;
    bool gameGoodSoFar;
    int timer;

    Popup(Display *lcd) :
    lcd(lcd),
    // Popup():
    gameGoodSoFar(true)
    {}

    void display() {
        if(secondLine.length() != 0) {
            showLineCentered(secondLine, 1);
        }
        if(firstLine.length() != 0) {
            showLineCentered(firstLine, 0);
        }
    }

    bool update(int deltaTime, bool gameStillGoing, Button &button) {
        if(!gameStillGoing && gameGoodSoFar) {
            // Game just ended
            firstLine  = "Game Over!";
            secondLine = "Press To Restart";

            // display.clear();
            lcd->clear();

            gameGoodSoFar = false;

            // return true;
            return button.justPressed();
        }

        if(!gameStillGoing) {
            return button.justPressed();
        }

        return false;
    }

    void beginGame() {
        showLineCentered("Welcome!", 0);
        // showLineCentered("WW", 1);
        showLineCentered("Button to Jump!", 1);
    }

    private:
    // void showLineCentered(Display display, std::string text, int row) {
    void showLineCentered(String text, int row) {
        int blanks = 16 - text.length();
        int startOffset = blanks / 2;
        lcd->writeTextAt(row, startOffset, text);
    }
};