#ifndef CHARACTER_H
#define CHARACTER_H

#include "Utils.h"
#include "Display.h"
#include "Button.h"

// Concrete implementation of IPositionable for character coordinates
// class CharacterPosition : public IPositionable {
class CharacterPosition {
private:
   int row;
   int col;

public:
   CharacterPosition();
   void set(int newRow, int newCol);
   void setRow(int newRow);
   void setCol(int newCol);
   // void next();
   int getRow();
   int getCol();
};

class Character {
private:
   CharacterPosition position;
   int jumpTimer; //integer tracker
   void handleJump(Button &button);
   void updatePosition();
   double velocity;
   double height;
   char LCDCharCode;
   int runSprite;
   int runTimer;
   // char groundSprites[2];
   // char jumpSprites[5];
   // Button &button;


public:
   // Character(Button &button);
   Character();


   void update(int deltaTime, Button &button);
   void display(Display display);
   int getCol();
   int getRow();
   float getHeight();
   void jump();
   CharacterPosition getPosition();
   float getVelocity();
};

#endif
