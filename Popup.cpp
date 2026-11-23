#include "Display.h"
#include <string>

class Popup {
    public:
    std::string firstLine;
    std::string secondLine;


    void display(Display display) {
        showLineCentered(display, firstLine, 1);
        showLineCentered(display, secondLine, 2);
    }

    void update(int deltaTime, bool gameStillGoing) {
        if(!gameStillGoing) {
            secondLine = "Game Over";
        }
    }

    private:
    void showLineCentered(Display display, std::string text, int row) {
        int blanks = 16 - text.length();
        int startOffset = blanks / 2;
        display.writeTextAt(row, startOffset, text);
    }
};