#include "Display.h"
#include <math.h>

class Score {
    private:
    double score;

    public:
    void display(Display display) {
        writeNumberTo(score, 0, 15, display);
    }

    void update(int deltaTime) {
        score += deltaTime / 44.0;
    }

    void setScore(long value) {
        score = value;
    }

    char digitToLCDChar(int digit) {
        return digit + 0b00110000; // code for `0`, after which the digits occur sequentially
    }

    long pow10(int exp) {
        long output = 1;
        for(int i=0; i<exp; i++) {
            output *= 10;
        }
        return output;
    }

    void writeNumberFrom(long number, int row, int col, Display display) {
        int digits = log10(number) + 1;
        for(int i=digits-1; i>=0; i--) {
            long firstDigit;
            long magnitude;

            magnitude = pow10(i);
            firstDigit = floor(number / magnitude);

            display.writeCharAt(
                row,
                col,
                digitToLCDChar(firstDigit)
            );

            number -= magnitude * firstDigit;
            col++;
        }
    }

    void writeNumberTo(long number, int row, int col, Display display) {
        int digits = log10(number)+1;
        writeNumberFrom(
            number,
            row,
            col - digits + 1,
            display
        );
    }
};