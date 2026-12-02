#include "Game.h"
// #include "Character.h"

Game::Game() :
   // prevTimestamp(0),
   gameSpeed(75),
   // display(Display()),
   button(Button(7)),
   // character(Character()),
   // obstacleManager(ObstacleManager(&character.getPosition())),
   // obstacleManager(),
   // score(Score()),
   acceleration(1),
   popup(&display),
   gameActive(true)
   {}



void Game::begin() {
   prevTimestamp = millis();
   randomSeed(analogRead(A0)); // Seed randomizer using background static voltage noise (random.seed())

   popup.beginGame();
   delay(1000);
   score.setScore(0);
}

bool Game::update() {
   unsigned long currentTimestamp = millis();

   if (currentTimestamp - prevTimestamp < (unsigned long)gameSpeed) {
      return false;
   }

   int deltaTime = currentTimestamp - prevTimestamp;
   prevTimestamp = currentTimestamp;

   if(!gameActive) {
      button.update(deltaTime);
      bool restart = popup.update(deltaTime, false, button);
      popup.display();
      score.display(display);

      return restart;
   }

   acceleration += 0.000015 * deltaTime;

   deltaTime *= acceleration;

   // Handle physics frame updates
   button.update(deltaTime);
   character.update(deltaTime, button);

   gameActive = !obstacleManager.update(deltaTime, character.getPosition());

   score.update(deltaTime);
   
   /// DISPLAY ///
   display.clear();

   // Have each component render their contents to the display
   character.display(display);
   obstacleManager.display(display);
   score.display(display); // Display renders on top of obstacles, so it gets called after

   return false;
}