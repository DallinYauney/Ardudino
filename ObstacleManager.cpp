// #include <array>
#include "Display.h"
#include "Character.h"
#include "Obstacles/Obstacles.cpp"

class ObstacleManager {
    private:
    CharacterPosition *characterPosition;
    Obstacle obstacles[4];

    public:
    ObstacleManager()
    {
        for(Obstacle &obstacle : obstacles) {
            int spawnLocation = max(17, getRightBound() + 4);
            obstacle.reset(spawnLocation);
        }
    }

    /**
     * called every frame. returns true if the game should end, else false
     */
    bool update(int deltaTime, CharacterPosition testPos) {
        for(Obstacle &obstacle : obstacles) {
            if(obstacle.isOffscreenLeft()) {
                int spawnLocation = max(17, getRightBound() + getRandomSpacing());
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

    void display(Display display) {
        for(Obstacle &obstacle : obstacles) {
            obstacle.display(display);
        }
    }

    int getRandomSpacing() {
        // minimum 4 because 2 for off-by-one errors on both sides, plus one
        // space to land on and another to jump from
        return 4 + (rand() % 4);
    }

    int getRightBound() {
        int max = INT8_MIN;
        // int max = 17;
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