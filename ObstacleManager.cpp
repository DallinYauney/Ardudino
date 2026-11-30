// #include <array>
#include "Display.h"
#include "Character.h"
#include "Obstacles/Obstacles.cpp"
// #include "Obstacles/TreeObstacle.cpp"

class ObstacleManager {
    private:
    // std::array<Obstacle, 4> obstacles;
    CharacterPosition *characterPosition;
    Obstacle obstacles[1];

    public:
    ObstacleManager(CharacterPosition* characterPosition) :
        characterPosition(characterPosition)
        {
            obstacles[0].becomeSingleTree();
            // obstacles[0].reset(10);
        }

    /**
     * called every frame. returns true if the game should end, else false
     */
    bool update(int deltaTime) {
        for(Obstacle &obstacle : obstacles) {
            // TODO: if an obstacle isOffscreenLeft, remove it and generate a new
            //   one in offscreen right in its place.
            if(obstacle.isOffscreenLeft()) {
                // obstacle.bodgeReset();

                int spawnLocation = max(13, getRightBound() + 2);
                obstacle.reset(spawnLocation);
            }

            // loop through each obstacle and modify their position
            obstacle.update(deltaTime);

            // if an obstacle is colliding with the player, return `true`
            if(obstacle.hasCollision(characterPosition)) return true;
        }

        return false;
    }

    void display(Display display) {
        // for(int i=0; i<4; i++) {
        //     obstacles[i].display(display);
        // }

        for(Obstacle &obstacle : obstacles) {
            obstacle.display(display);
        }
    }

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
};