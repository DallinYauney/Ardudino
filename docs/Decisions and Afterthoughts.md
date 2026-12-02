
## Game design

- The character should fall when you let go of the button
- The score should appear on the end screen, since you probably aren't paying attention to it until you die
- The game should get faster over time - otherwise it's really boring
- The character should be in the second column, otherwise it sometimes looks like you ran into an obstacle when you actually narrowly avoided it
- The character should fall faster when you let go of the button. Otherwise the jumps are too long-lasting
- The sprites depicting the character's height contribute to the quality-of-life of the game more than I ever predicted. Additionally, showing direction (up/down velocity in the way it slants) was a spur-of-the-moment decision that turned out extremely well
- The game becomes stale much faster with large inter-obstacle gaps, but is too hard when they're consistently small. The ideal range seems to be 2-5 spaces between obstacles

## Technical stuff

- The LCD seems to have a hard time when you write to it too fast, so I show a welcome screen at the beginning
- We didn't have access to the C++ standard library, therefore we had to rely on more difficult implementations for arrays, strings, and pointers.
- C-style arrays don't work very well with elements of different classes (of a shared superclass), but the obstacles only differ in attributes (not methods) so we just assign the attributes through a series of methods (eg `becomeTree()` and `becomeDownwardNeedle()`)
- The built-in `pow` function, for calculating exponents, can be off by a few percent, so we built our own. This is important because `pow` is required for displaying multi-digit numbers - which we wrote our own algorithm for - and we often display numbers for debugging purposes.
- While casting a float to an int rounds it down if it's positive, it rounds up if it's negative. We switched to the `floor` function upon realizing this was messing with obstacle positions as they reach the left side of the screen.