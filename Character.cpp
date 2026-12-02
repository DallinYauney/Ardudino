#include "Character.h"
#include "Display.h"

// Implement methods for the CharacterPosition class
CharacterPosition::CharacterPosition() :
row(1),
col(1)
{}

void CharacterPosition::set(int newRow, int newCol) {
   row = newRow;
   col = newCol;
}

void CharacterPosition::setRow(int newRow) { row = newRow; }
void CharacterPosition::setCol(int newCol) { col = newCol; }

int CharacterPosition::getRow() { return row; }
int CharacterPosition::getCol() { return col; }


Character::Character() :
LCDCharCode(0),
runSprite(0),
runTimer(0),
velocity(0),
height(0)
   { }

/**
 * Takes the button state and calculates whether a jump should be started.
 * We don't have button functionality yet so this is just a placeholder.
 */
void Character::handleJump(Button &button) {
   if(button.justPressed() && height <=30) {
      height = 30;
      velocity = 50;
   } else if(button.justReleased() && velocity > -10) {
      velocity = -10;
   }
}

/**
 * Updates the position of the character on the display.
 */
void Character::updatePosition() {
   if(height < 30) {
      position.setRow(1);
      LCDCharCode = runSprite;
      if(runTimer >= 300) {
         runTimer = 0;
         runSprite = ++runSprite % 2;
      }
   } else if(height < 100) {
      position.setRow(1);
      if(velocity > 0) {
         LCDCharCode = 2; // Jump 1
      } else {
         LCDCharCode = 3; // Jump 1 reverse
      }
   } else if(height < 145) {
      position.setRow(0);
      if(velocity > 0) {
         LCDCharCode = 4; // Jump 2
      } else {
         LCDCharCode = 5; // Jump 2 reverse
      }
   } else {
      position.setRow(0);
      LCDCharCode = 7;
   }
}

const float velocityDampen = 120;

void Character::update(int deltaTime, Button &button) {
   // increase gravity if button not pressed
   double gravity;
   if(!button.isOn()) {
      gravity = 0.18;
   } else {
      gravity = 0.06;
   }

   velocity -= gravity * deltaTime; // apply gravity (down is negative)


   handleJump(button);
   // height += velocity; // apply velocity
   height += velocity * (deltaTime / velocityDampen);

   // Check for edge cases (after movement has finished)
   if(height <= 0) {
      // prevent character from falling through the ground
      height = 0;

      // prevent speed accumulating on the ground
      velocity = 0;
   }

   runTimer += deltaTime;
   updatePosition();
}

void Character::display(Display display) {
   display.writeCharAt(
      position.getRow(),
      position.getCol(),
      LCDCharCode
      // byte(0)
   );
}

int Character::getCol() { return position.getCol(); }
int Character::getRow() { return position.getRow(); }
float Character::getHeight() { return height + 0; }
CharacterPosition Character::getPosition() { return position; }
float Character::getVelocity() { return velocity * 1; }