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
        // reset(17);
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
            display.writeCharAt(0, 2, 'E');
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

            if(globalCol(component) < 0) {
                component.becomeEmpty();
                continue;
            }

            display.writeCharAt(
                globalRow(component),
                globalCol(component),

                // 0,2,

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
        position -= 0.25 * deltaTime; // scroll left at set speed
        col = (int)(position / 100);
    }

    int getPosition() {
        return position;
    }

    int globalRow(ObstacleComponent component) {
        return component.getDRow();
    }

    int globalCol(ObstacleComponent component) {
        return component.getDCol() + col;
    }

    bool isOnScreen(ObstacleComponent component) {
        int componentRow = globalRow(component);

        if(componentRow < 0) return false;
        if(componentRow >=16) return false;

        return true;
    }

    bool hasCollision(CharacterPosition &player) {
        for(ObstacleComponent &component : components) {
            if(component.getIsEmpty()) continue;

            if(
                player.getRow() == globalRow(component) && 
                player.getCol() == globalCol(component)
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

    // void bodgeReset() {
    //     position = 13*100;
    //     col = 13;
    // }

    int countNonEmptyComponents() {
        int sum = 0;
        for(ObstacleComponent component : components) {
            if(!component.getIsEmpty()) {
                sum++;
            }
        }
        return sum;
    }

    void reset(int pos) {
        col = pos;
        position = col*100;
        isEmpty = false;
        constructorIndex = 0;

        becomeRandom();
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

        // becomeBird();
        becomeBasicNeedle();
        // becomeSingleTree();
        // becomeDoubleBox();

        // auto targetObstacle = &becomeSingleTree;

        // &targetObstacle;

    }

    int testFunc() {
        return 5;
    }

    /**
     * TODO: remove/deprecate this function in lieu of reset()
     */
    void becomeGeneric() {
        for(ObstacleComponent &component : components) {
            component.becomeEmpty();
        }

        // isEmpty = false;
        // constructorIndex = 0;
    }

    void becomeSingleTree() {
        becomeGeneric();
        components[constructorIndex++].becomeTree(0);
    }

    void becomeDoubleBox() {
        becomeGeneric();
        components[constructorIndex++].becomeBox(0);
        components[constructorIndex++].becomeBox(1);
    }

    void becomeBasicNeedle() {
        becomeGeneric();
        // components[constructorIndex++].becomeBird(-2);
        components[constructorIndex++].becomeBird(0);
        components[constructorIndex++].becomeTree(3);
    }
    
    void becomeBird() {
        becomeGeneric();
        components[constructorIndex++].becomeBird(0);
    }

};