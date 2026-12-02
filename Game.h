#ifndef GAME_H
#define GAME_H

#include <Arduino.h>
#include "Character.h"
#include "Display.h"
#include "ObstacleManager.cpp"
// #include "Button.cpp"
#include "Score.cpp"
#include "Popup.cpp"

class Game {
private:
   Display display;
   Character character;
   ObstacleManager obstacleManager;
   Button button;
   Score score;
   Popup popup;

   bool gameActive;
   unsigned long prevTimestamp;
   int gameSpeed;
   double acceleration;

   // int cactusCol;
   // int score;
   // bool obstacleActive;

   // change binary literals
   // const char dinoChar = (char)0b10111100;
   // const char cactusChar = (char)0b11000001;

public:
   Game();

   void begin();
   bool update();
};

#endif
