#include "Display.h"
#include "Animations/sprites.cpp"
// #include <string>

// Implement methods for the DisplayCursor positioner class
// double colon "::" is the scope resolution operator.
// belongs to "def __init__(self):" context, telling C++ which class these functions belong to.
DisplayCursor::DisplayCursor() : row(0), col(0) {}

void DisplayCursor::set(int newRow, int newCol) {
   row = newRow;
   col = newCol;
}

void DisplayCursor::next() {
   col = (col + 1); // Matrix dimensions
}

int DisplayCursor::getRow() const { return row; }
int DisplayCursor::getCol() const { return col; }


// Implement Display logic methods
Display::Display()
   : cursor(),
   //   lcd(12, 11, 5, 4, 3, 2)
   lcd(12, 8, 11, 5, 4, 3, 2)
   {  // Pin mappings
   // delay(3);
      begin();
      writeCustomSprites();
   }

void Display::begin() {
   lcd.begin(16, 2);
   // delay(3);
}

const void Display::writeCharAt(int row, int col, char character) {
   lcd.setCursor(col, row);
   lcd.write(character);
   // cursor.set(row, col);
   // delay(3);
}

// void Display::writeTextAt(int row, int col, const std::string text) {
const void Display::writeTextAt(int row, int col, String text) {
   // lcd.setCursor(col, row);
   // lcd.setCursor(0,1);
   for(char letter : text) {
      // lcd.write(letter);
      writeCharAt(row, col++, letter);
   }
   // lcd.print(text);
   // delay(3);
}

void Display::writeIntAt(int row, int col, int value) {
   lcd.setCursor(col, row);
   lcd.print(value);
   // delay(3);
}

void Display::clear() {
   lcd.clear();
   cursor.set(0, 0);
   // delay(3);
}

void Display::clearRow(int row) {
   lcd.setCursor(0, row);
   for (int i = 0; i < 16; i++) {
      clearCharAt(row, i); //
   }
   // delay(3);
}

void Display::clearCharAt(int row, int col) {
   lcd.setCursor(col, row);
   // F() macro: stores constant string literals directly in flash memory
   lcd.write(' ');  // Saves SRAM (dynamic memory), overwrite exactly 1 character
   // delay(3);
}

void Display::writeCustomSprites() {
   lcd.createChar(0, ground1);
   lcd.createChar(1, ground2);

   lcd.createChar(2, jumpUp1);
   lcd.createChar(3, jumpDown1);

   lcd.createChar(4, jumpUp2);
   lcd.createChar(5, jumpDown2);

   lcd.createChar(7, jumpTop);
}
