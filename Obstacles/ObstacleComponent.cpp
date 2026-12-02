const char groundChars[] = {
    0b01011100, // yen
    0b11010111, // power line
    0b01111011, // left curly brace
    0b11001110, // newton
    0b01111111, // left arrow
};

const char birdChars[] = {
    0b11001101,
    0b11011111,
    0b01011110,
    0b01100000,
    0b11101011,
};


class ObstacleComponent {
    protected:
    bool isEmpty;
    int dRow;
    int dCol;

    public:
    char characterCode;

    ObstacleComponent() :
    isEmpty(true),
    dRow(0),
    dCol(0),
    characterCode(0b00101111)
    {}

    int getDRow() {
        return dRow;
    }

    int getDCol() {
        return dCol;
    }

    char getChar() {
        return characterCode;
    }

    bool getIsEmpty() {
        return isEmpty;
    }

    void becomeEmpty() {
        isEmpty = true;
        dRow = 0;
        dCol = 0;
        characterCode = 'q';
    }

    void becomeGround(int pos) {
        isEmpty = false;
        dRow = 1;
        dCol = pos;

        int numObstacles = sizeof(groundChars)/sizeof(groundChars[0]);
        char targetChar = groundChars[rand() % numObstacles];

        characterCode = targetChar;
    }

    void becomeBird(int pos) {
        isEmpty = false;
        dRow = 0;
        dCol = pos;

        int numObstacles = sizeof(birdChars)/sizeof(birdChars[0]);
        char targetChar = birdChars[rand() % numObstacles];

        characterCode = targetChar;
    }

    void becomeBox(int pos) {
        isEmpty = false;
        dRow = 1;
        dCol = pos;
        characterCode = 0b11011011;
    }
};
