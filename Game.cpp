#include "Game.h"
// #include "Character.h"

Game::Game() :
   prevTimestamp(0),
   gameSpeed(350),
   display(Display()),
   character(Character()),
   obstacleManager(ObstacleManager(character.getPosition())),
   score(Score()),
   popup(display)
   {}



void Game::begin() {
   display.begin();

   // display.writeTextAt(0,0, "Interesting..");
   // delay(2000);

   prevTimestamp = millis();
   randomSeed(analogRead(A0)); // Seed randomizer using background static voltage noise (random.seed())

   // display.writeTextAt(0,0, "Second text");
   // delay(2000);

   popup.beginGame();
   delay(2000);

}

bool Game::update() {
   unsigned long currentTimestamp = millis();

   if (currentTimestamp - prevTimestamp < (unsigned long)gameSpeed) {
      return false;
   }

   int deltaTime = currentTimestamp - prevTimestamp;
   prevTimestamp = currentTimestamp;

   // Handle physics frame updates
   character.update(deltaTime);
   bool result = obstacleManager.update(deltaTime);

   // score.update(deltaTime);
   // score.setScore(character.getHeight());
   score.setScore(567);

   // popup.update(deltaTime);
   
   /// DISPLAY ///
   display.clear();

   // Have each component render their contents to the display
   character.display(display);
   obstacleManager.display(display);

   // score.display(display); // Display renders on top of obstacles, so it gets called after

   // popup.display(display); // Popup shows over everything, so it's very last

   return result;
}