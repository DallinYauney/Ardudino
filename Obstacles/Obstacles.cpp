#include "../Display.h"
#include "../Character.h"
#include "ObstacleComponent.cpp"

    // void becomeSingleTree(Obstacle& obstacle) {
    //     // becomeGeneric();
    //     obstacle.components[obstacle.constructorIndex].becomeTree(0);
    // }


    // void becomeRandom(Obstacle obstacle) {
    // // void becomeRandom() {
    //     // list of each "become" function, to be randomly chosen and called
    //     // void (Obstacle::*possibleObstacles[])() = {
    //     //     becomeSingleTree,
    //     //     becomeDoubleBox,
    //     //     becomeBasicNeedle,
    //     // };

    //     // int numObstacles = sizeof(possibleObstacles)/sizeof(possibleObstacles[0]);
    //     // auto targetObstacle = possibleObstacles[rand() % numObstacles];
    //     // auto targetObstacle = testFunc;

    //     // becomeBird();
    //     // becomeBasicNeedle();
    //     // becomeSingleTree();
    //     // becomeDoubleBox();

    //     auto targetObstacle = becomeSingleTree;

    //     targetObstacle(obstacle);

    //     // void (Obstacle::*first)() = becomeSingleTree;

    //     // *targetObstacle ();

    // }

class Obstacle {
    protected:
    bool isEmpty;
    double position;
    int col;

    public:
    int constructorIndex;
    ObstacleComponent components[12];
    Obstacle() :
    isEmpty(true)
    {
    }

    /**
     * Displays its contents onto the screen 
     */
    void display(Display display) {
        if(isEmpty) {
            display.writeCharAt(0, 2, 'E'); // keep for now since nothing should actually be empty
            return;
        }

        for(ObstacleComponent &component : components) {
            if(component.getIsEmpty()) {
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
        col = (int)floor(position / 100);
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

    int countNonEmptyComponents() {
        int sum = 0;
        for(ObstacleComponent component : components) {
            if(!component.getIsEmpty()) {
                sum++;
            }
        }
        return sum;
    }

    /// Obstacle identity management ///

    void reset(int pos) {
        col = pos;
        position = col*100;
        isEmpty = false;
        constructorIndex = 0;

        becomeRandom(*this);
    }

    void becomeRandom(Obstacle obstacle) {
        void (Obstacle::*possibleObstacles[])() {
            &becomeBasicNeedle,
            &becomeSingleTree,
            &becomeBird,
            &becomeTripleBox,
        };

        int numObstacles = sizeof(possibleObstacles)/sizeof(possibleObstacles[0]);
        auto targetObstacle = &possibleObstacles[rand() % numObstacles];
        
        (this->*targetObstacle[0])();
    }

    /**
     * TODO: remove/deprecate this function in lieu of reset()
     */
    void becomeGeneric() {
        for(ObstacleComponent &component : components) {
            component.becomeEmpty();
        }
    }

    void becomeSingleTree() {
        becomeGeneric();
        components[constructorIndex++].becomeTree(0);
    }

    void becomeTripleBox() {
        becomeGeneric();
        components[constructorIndex++].becomeBox(0);
        components[constructorIndex++].becomeBox(1);
        components[constructorIndex++].becomeBox(2);
    }

    void becomeBasicNeedle() {
        becomeGeneric();
        components[constructorIndex++].becomeBird(0);
        components[constructorIndex++].becomeTree(2);
    }
    
    void becomeBird() {
        becomeGeneric();
        components[constructorIndex++].becomeBird(0);
    }

};