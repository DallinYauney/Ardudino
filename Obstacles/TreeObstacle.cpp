#include "Obstacles.cpp"
#include "ObstacleComponent.cpp"
#include "TreeComponent.cpp"

class TreeObstacle : public Obstacle {
    public:
    TreeObstacle() :
    Obstacle(
        17,
        {TreeComponent(0)}
    )
    {}

};