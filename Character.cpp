#include "Character.h"
#include "Display.h"

// TODO: make different sprites for jump stuff
char charCode = 0b10111100;

// Implement methods for the CharacterPosition class
CharacterPosition::CharacterPosition() :
row(1),
col(0)
{}

void CharacterPosition::set(int newRow, int newCol) {
   row = newRow;
   col = newCol;
}

int CharacterPosition::getRow() { return row; }
int CharacterPosition::getCol() { return col; }


Character::Character() :
velocity(0),
height(0)
   { }

/**
 * Takes the button state and calculates whether a jump should be started.
 * We don't have button functionality yet so this is just a placeholder.
 */
void Character::handleJump(Button &button) {
   if(button.justPressed() && height <=10) {
      height = 50;
      velocity = 50;
   }
}

/**
 * Updates the position of the character on the display.
 * TODO: Set custom sprites for intermediate heights.
 */
void Character::updatePosition() {
   if(height < 100) {
      position.set( 1, position.getCol() );
   } else {
      position.set( 0, position.getCol() );
   }
}

const float velocityDampen = 100;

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

   updatePosition();
}

void Character::display(Display display) {
   display.writeCharAt(
      position.getRow(),
      position.getCol(),
      charCode
   );
}

int Character::getCol() { return position.getCol(); }
int Character::getRow() { return position.getRow(); }
float Character::getHeight() { return height + 0; }
CharacterPosition Character::getPosition() { return position; }
float Character::getVelocity() { return velocity * 1; }