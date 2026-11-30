#include "Game.h"

int dinoPos = 0;
int cactusPos = 17;
const int dinoChar = 0b10111100;
const int cactusChar = 0b11000001;
const int screenWidth = 40;

//track score, increase speed vars
int score = 0;
// int gameSpeed = 3500; // Started slower than original 350ms
bool obstacleActive = false;

Game game;

void setup(){
  game = Game();
  game.begin();
  delay(100);
}

void loop(){
  bool result = game.update();

  if(result == true) {
    setup();
  }

  // delay(gameSpeed); // Uses dynamic speed variable
  delay(5);
}
