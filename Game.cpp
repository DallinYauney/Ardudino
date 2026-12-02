#include "Game.h"
// #include "Character.h"

Game::Game() :
   // prevTimestamp(0),
   gameSpeed(100),
   // display(Display()),
   button(Button(7)),
   // character(Character()),
   // obstacleManager(ObstacleManager(&character.getPosition())),
   // obstacleManager(),
   // score(Score()),
   // popup(display),
   gameActive(true)
   {}



void Game::begin() {
   display.begin();

   prevTimestamp = millis();
   randomSeed(analogRead(A0)); // Seed randomizer using background static voltage noise (random.seed())

   popup.beginGame(display);
   // display.writeTextAt(1,1,"Test");
   delay(1500);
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
      bool restart = popup.update(deltaTime, false, button, display);
      popup.display(display);

      // score.setScore(deltaTime);
      // score.display(display);

      return restart;
   }
   // Handle physics frame updates
   button.update(deltaTime);
   character.update(deltaTime, button);

   // gameActive = !obstacleManager.update(deltaTime);
   gameActive = !obstacleManager.update(deltaTime, character.getPosition());
   // obstacleManager.update(300, character.getPosition());
   // character.getPosition();
   // obstacleManager.update(300);

   // score.update(deltaTime);
   // score.setScore(obstacleManager.getFirst().getPosition());
   score.setScore(character.getVelocity());
   // score.setScore(character.getHeight());
   // score.setScore(character.getPosition().getRow());

   // score.setScore(234);
   // popup.update(deltaTime);
   
   /// DISPLAY ///
   display.clear();

   // display.clearCharAt(0,0);
   // display.clearCharAt(1,0);

   // Have each component render their contents to the display
   character.display(display);
   obstacleManager.display(display);
   score.display(display); // Display renders on top of obstacles, so it gets called after

   // popup.display(display); // Popup shows over everything, so it's very last
   // button.debug(display);

   // display.writeCharAt(0, 4, 
   //    // digitToLCDChar(character.getRow())
   //    48 + character.getRow()
   // );
   // display.writeCharAt(0, 5, 
   //    // digitToLCDChar(character.getPosition().getRow())
   //    48 + character.getPosition().getRow()
   // );

   // return result;
   return false;
}