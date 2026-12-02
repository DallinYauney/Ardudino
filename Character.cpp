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


// Character::Character()
Character::Character() :
// position(CharacterPosition())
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

void Character::update(int deltaTime, Button &button) {
   /// VELOCITY ///
   velocity -= 0.05 * deltaTime; // apply gravity (down is negative)
   handleJump(button);
   height += velocity; // apply velocity

   // TODO: do cool velocity things like having the gravity be less when button is pushed and what not.

   // Check for edge cases (after movement has finished)
   if(height <= 0) {
      height = 0;

      // prevent speed accumulating on the ground
      velocity = 0;
      height += velocity;
      // height += velocity * deltaTime;

      // prevent character from falling through the ground
   }

   if(velocity < -1000) {
      velocity = 0;
      height = 0;
   }
   
   // height = 0;
   updatePosition();
}

void Character::display(Display display) {
   display.writeCharAt(
      position.getRow(),
      position.getCol(),
      // getPosition().getRow(),
      // getPosition().getCol(),
      charCode
   );
}

int Character::getCol() { return position.getCol(); }
int Character::getRow() { return position.getRow(); }
float Character::getHeight() { return height + 0; }
CharacterPosition Character::getPosition() {
   return position;

   // CharacterPosition &output = position;
   // return output;
}
float Character::getVelocity() {
   return velocity * 1;
}