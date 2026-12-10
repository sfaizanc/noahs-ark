# Noah's Ark Inventory Application

This program keeps track of the animals on Noah's ark as the months go by.

## Files

- Animal.h - the Animal class
- Animal.cpp - the Animal class functions
- main.cpp - the menu and the game

## How it works

The ark starts with a male and a female of 6 animals: cat, dog, goldfish, shark, eagle, and parakeet. All of them start at 0 months old.

Every time a month passes, all the animals get one month older. Female mammals have a baby every 12 months, female fish every 6 months, and female birds every 9 months. Babies are randomly male or female. The ark can only hold 50 animals, so no more babies are born once it is full.

Animals die of old age. Fish die at 24 months, birds at 30 months, and mammals at 48 months. I used old age instead of random deaths because random deaths ended the game too early almost every time.

You win if you make it to 36 months. You lose if any animal goes extinct or if any animal has no males or no females left, since it can't have babies anymore.

## Saving

Pick option 3 on the menu to save. The game is saved to ark_save.txt. When the program starts it asks if you want to load your saved game.
