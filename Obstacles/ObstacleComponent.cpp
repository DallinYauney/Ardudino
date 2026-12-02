class ObstacleComponent {
    protected:
    bool isEmpty;
    int dRow;
    int dCol;
    // char characterCode;

    public:
    char characterCode;

    ObstacleComponent() :
    isEmpty(true),
    dRow(0),
    dCol(0),
    // characterCode(0b00100000)
    // characterCode(0)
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

    void becomeTree(int pos) {
        isEmpty = false;
        dRow = 1;
        dCol = pos;
        // characterCode = 0b11001000;
        characterCode = 0b01011100;
    }

    void becomeBird(int pos) {
        isEmpty = false;
        dRow = 0;
        dCol = pos;
        // characterCode = 0b11011010;
        characterCode = 0b11001101;
    }

    void becomeBox(int pos) {
        isEmpty = false;
        dRow = 1;
        dCol = pos;
        characterCode = 0b11011011;
    }
};
