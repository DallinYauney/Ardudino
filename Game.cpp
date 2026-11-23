#include "Game.h"
// #include "Character.h"

Game::Game() :
   prevTimestamp(0),
   gameSpeed(500),
   display(Display()),
   character(Character()),
   score(Score()),
   obstacleManager(ObstacleManager(character.getPosition()))
   {}



void Game::begin() {
   display.begin();
   prevTimestamp = millis();
   randomSeed(analogRead(A0)); // Seed randomizer using background static voltage noise (random.seed())
}

bool Game::update() {
   unsigned long currentTimestamp = millis();

   if (currentTimestamp - prevTimestamp < (unsigned long)gameSpeed) {
      return;
   }

   int deltaTime = currentTimestamp - prevTimestamp;
   prevTimestamp = currentTimestamp;

   // Handle physics frame updates
   character.update(deltaTime);
   bool result = obstacleManager.update(deltaTime);
   score.update(deltaTime);
   // popup.update(deltaTime);
   
   // Have each component render their contents to the display
   character.display(display);
   obstacleManager.display(display);
   score.display(display); // Display renders on top of obstacles, so it gets called after
   // popup.display(display); // Popup shows over everything, so it's very last

   return result;
}