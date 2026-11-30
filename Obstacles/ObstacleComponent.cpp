class ObstacleComponent {
    protected:
    bool isEmpty;
    int dRow;
    int dCol;
    // char characterCode;

    public:
    char characterCode;
    // ObstacleComponent() {
    //     isEmpty = true;
    //     dRow = 0;
    //     dCol = 0;
    //     characterCode = 0;
    // }
    
    // ObstacleComponent(bool isEmpty, int dRow, int dCol, char characterCode) {
    //     isEmpty = isEmpty;
    //     dRow = dRow;
    //     dCol = dCol;
    //     characterCode = characterCode;
    // }

    ObstacleComponent() :
    // isEmpty(true)
    isEmpty(true),
    dRow(0),
    dCol(0),
    // characterCode(0b00100000)
    // characterCode(0)
    characterCode(0b00101111)
    {}

    // ObstacleComponent(bool isEmpty, int dRow, int dCol, char characterCode) :
    // isEmpty(isEmpty),
    // dRow(dRow),
    // dCol(dCol),
    // characterCode(characterCode)
    // {}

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

    void becomeTree(int dCol) {
        isEmpty = false;
        dRow = 1;
        dCol = dCol;
        characterCode = 0b11001000;
    }

    void becomeBird(int dCol) {
        isEmpty = false;
        dRow = 0;
        dCol = dCol;
        characterCode = 0b11011010;
    }

    void becomeBox(int dCol) {
        isEmpty = false;
        dRow = 1;
        dCol = dCol;
        characterCode = 0b11011011;
    }
};
