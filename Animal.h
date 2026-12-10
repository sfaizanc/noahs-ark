// Animal.h
// Declares the Animal class. Each Animal object is one animal on the ark.

#ifndef ANIMAL_H
#define ANIMAL_H

#include <string>
using namespace std;

class Animal
{
private:
    string species;   // cat, dog, goldfish, shark, eagle, parakeet
    string category;  // mammal, fish, or bird (figured out from species)
    string gender;    // male or female
    int age;          // age in months

public:
    // Constructor
    Animal(string newSpecies, string newGender, int newAge);

    // Getters
    string getSpecies();
    string getCategory();
    string getGender();
    int getAge();

    // Adds one month to the animal's age
    void ageOneMonth();

    // Returns how many months between births for this animal's category
    int getBirthInterval();

    // Returns how many months this animal lives before dying of old age
    int getLifespan();

    // Returns true if this animal is a female that gives birth this month
    bool isInHeat();

    // Returns a sentence like "I am a female cat, 12 months old"
    string describe();
};

#endif
