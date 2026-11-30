#include "../Display.h"
#include "../Character.h"
#include "ObstacleComponent.cpp"

class Obstacle {
    protected:
    bool isEmpty;
    double position;
    int col;
    int constructorIndex;
    ObstacleComponent components[12];

    public:
    Obstacle() :
    isEmpty(true)
    // col(-1),
    // position(-1)
    {
        // becomeDoubleBox();
    }

    // Obstacle(int row, ObstacleComponent componentList[12]) :
    // row(row),
    // position(row * 100),
    // components(componentList)
    // {}

    /**
     * Displays its contents onto the screen 
     */
    void display(Display display) {
        // update(500);
        if(isEmpty) {
            // display.writeCharAt(0, 1, 'e');
            return;
        }

        for(ObstacleComponent &component : components) {
            if(component.getIsEmpty()) {
                // display.writeCharAt(
                //     component.getDRow(),
                //     col + component.getDCol(),
                //     'a' + countNonEmptyComponents() - 1
                // );

                continue;
            }

            display.writeCharAt(
                component.getDRow(),
                col + component.getDCol(),
                // 'y'
                component.getChar()
            );
        }
    }

    /**
     * Called every frame. Moves the obstacle's components.
     */
    void update(int deltaTime) {
        if(isEmpty) return;
        position -= 0.13 * deltaTime; // scroll left at set speed
        col = (int)(position / 100);
    }

    bool hasCollision(CharacterPosition *player) {
        for(ObstacleComponent component : components) {
            if(component.getIsEmpty()) continue;

            int globalRow = component.getDRow();
            int globalCol = col + component.getDCol();
            if(
                player->getRow() == globalRow &&
                player->getCol() == globalCol
            ) {
                return true;
            }
        }
        return false;
    }
    bool getIsEmpty() {
        return isEmpty;
    }

    int getLeftBound() {
        int min = components[0].getDCol();
        for(ObstacleComponent component : components) {
            if(component.getIsEmpty()) {
                continue;
            }

            if(component.getDCol() < min) {
                min = component.getDCol();
            }
        }
        return col + min;
    }

    int getRightBound() {
        int max = components[0].getDCol();
        for(ObstacleComponent component : components) {
            if(component.getIsEmpty()) {
                continue;
            }

            if(component.getDCol() > max) {
                max = component.getDCol();
            }
        }
        return col + max;
    }

    /**
     * Calculates whether the whole obstacle has moved off
     * the left side of the screen.
     */
    bool isOffscreenLeft() {
        return getRightBound() < 0;
    }

    void bodgeReset() {
        position = 13*100;
        col = 13;
    }

    int countNonEmptyComponents() {
        int sum = 0;
        for(ObstacleComponent component : components) {
            if(!component.getIsEmpty()) {
                sum++;
            }
        }
        return sum;
    }

    void reset(int col) {
        becomeRandom();
        col = col;
        position = col*100;
    }


    void becomeRandom() {
        // list of each "become" function, to be randomly chosen and called
        // void (Obstacle::*possibleObstacles[])() = {
        //     becomeSingleTree,
        //     becomeDoubleBox,
        //     becomeBasicNeedle,
        // };

        // int numObstacles = sizeof(possibleObstacles)/sizeof(possibleObstacles[0]);
        // auto targetObstacle = possibleObstacles[rand() % numObstacles];
        // auto targetObstacle = testFunc;

        // auto targetObstacle = &becomeSingleTree;

        // &targetObstacle;

        // becomeSingleTree();
        becomeDoubleBox();
    }

    int testFunc() {
        return 5;
    }

    void becomeGeneric() {
        isEmpty = false;
        constructorIndex = 0;
        // col = 17;
        // position = col * 100;
    }

    void becomeSingleTree() {
        becomeGeneric();
        // col = 17;
        // position = col * 100;
        // components[constructorIndex++].becomeTree(0);
        components[0].becomeTree(0);
    }

    void becomeDoubleBox() {
        becomeGeneric();
        components[constructorIndex++].becomeBox(-5);
        components[constructorIndex++].becomeBox(1);
    }

    void becomeBasicNeedle() {
        becomeGeneric();
        components[constructorIndex++].becomeBird(0);
        components[constructorIndex++].becomeTree(3);
    }

};