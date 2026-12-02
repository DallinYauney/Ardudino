#include "Display.h"
#include "Button.h"

enum Alignment {
    LEFT,
    CENTER,
    RIGHT
};

class Popup {
    public:
    Display *lcd;
    String firstLine;
    String secondLine;
    Alignment firstAlign;
    Alignment secondAlign;
    bool gameGoodSoFar;
    int timer;

    Popup(Display *lcd) :
    lcd(lcd),
    firstAlign(CENTER),
    secondAlign(CENTER),
    gameGoodSoFar(true)
    {}

    void display() {
        if(firstLine.length() != 0) {
            showAligned(firstLine, 0, firstAlign);
        }
        if(secondLine.length() != 0) {
            showAligned(secondLine, 1, secondAlign);
        }
    }

    bool update(int deltaTime, bool gameStillGoing, Button &button) {
        if(!gameStillGoing && gameGoodSoFar) {
            // Game just ended
            firstLine   = "Game Over";
            firstAlign  = LEFT;
            secondLine  = "Press To Restart";
            secondAlign = CENTER;

            lcd->clear();

            gameGoodSoFar = false;

            return button.justPressed();
        }

        if(!gameStillGoing) {
            return button.justPressed();
        }

        return false;
    }

    void beginGame() {
        showAligned("Welcome!", 0, CENTER);
        showAligned("Button to Jump", 1, CENTER);
    }

    private:
    void showAligned(String text, int row, Alignment alignment) {
        int blanks = 16 - text.length();
        int startOffset;

        switch (alignment) {
        case LEFT:
            startOffset = 0;
            break;
        case CENTER:
            startOffset = blanks / 2;
            break;
        case RIGHT:
            startOffset = 16 - blanks;
            break;
        
        default:
            break;
        }

        lcd->writeTextAt(row, startOffset, text);
    }
};