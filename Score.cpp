#include "Display.h"
// #include <string>

class Score {
    private:
    int score;

    public:
    void display(Display display) {
        // int digits = log10(score);
        // display.writeTextAt(0, 16 - digits, std::to_string(score));
        // for(char character : )
        // display.writeTextAt(0, 16-5, "SCORE");
        
        writeNumberTo(score, 0, 15, display);
    }

    void update(int deltaTime) {
        score += deltaTime / 5;
    }

    void setScore(int value) {
        score = value;
    }

    char digitToLCDChar(int digit) {
        return digit + 0b00110010; // code for `0`, after which the digits occur sequentially
    }

    void writeNumberFrom(int number, int row, int col, Display display) {
        int digits = log10(number)+1;
        for(int i=digits-1; i>=0; i++) {
            int magnitude = pow(10, i);
            int firstDigit = number / magnitude;

            display.writeCharAt(
                row,
                col,
                digitToLCDChar(firstDigit)
            );

            number -= (magnitude * firstDigit);
            col++;
        }
    }

    void writeNumberTo(int number, int row, int col, Display display) {
        int digits = log10(number)+1;
        writeNumberFrom(
            number,
            row,
            col - digits + 1,
            display
        );
    }
};