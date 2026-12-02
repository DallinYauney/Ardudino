// #include <array>
#include "Display.h"
#include "Character.h"
#include "Obstacles/Obstacles.cpp"
// #include "Obstacles/TreeObstacle.cpp"

class ObstacleManager {
    private:
    CharacterPosition *characterPosition;
    Obstacle obstacles[2];

    public:
    // ObstacleManager(CharacterPosition *characterPosition) :
    // characterPosition(characterPosition)
    ObstacleManager()
    {
        // obstacles[0].becomeSingleTree();
        obstacles[0].reset(17);
        obstacles[1].reset(25);
    }

    /**
     * called every frame. returns true if the game should end, else false
     */
    bool update(int deltaTime, CharacterPosition testPos) {
        for(Obstacle &obstacle : obstacles) {
            if(obstacle.isOffscreenLeft()) {
                int spawnLocation = max(17, getRightBound() + 7);
                obstacle.reset(spawnLocation);
            }

            // loop through each obstacle and modify their position
            obstacle.update(deltaTime);

            // if an obstacle is colliding with the player, return `true`
            if(obstacle.hasCollision(testPos)) {
                return true;
            }
        }

        return false;
    }

    bool update(int deltaTime) {
        for(Obstacle &obstacle : obstacles) {
            obstacle.update(deltaTime);
        }
    }

    void display(Display display) {
        for(Obstacle &obstacle : obstacles) {
            obstacle.display(display);
        }

        // display.writeCharAt(0, 0, 'f');
    }

    // char getCharacterRow() {
    //     if(characterPosition.getRow() == 0) {
    //         return 'T';
    //     }
    //     return 'B';
    // }

    int getRightBound() {
        int max = obstacles[0].getRightBound();
        for(Obstacle obstacle : obstacles) {
            if(obstacle.getIsEmpty()) {
                continue;
            }
            if(obstacle.getRightBound() > max) {
                max = obstacle.getRightBound();
            }
        }
        return max;
    }

    Obstacle getFirst() {
        return obstacles[0];
    }
};