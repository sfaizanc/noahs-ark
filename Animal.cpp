// Animal.cpp
// Defines the functions declared in Animal.h

#include "Animal.h"

Animal::Animal(string newSpecies, string newGender, int newAge)
{
    species = newSpecies;
    gender = newGender;
    age = newAge;

    // Decide the category from the species name
    if (species == "cat" || species == "dog")
    {
        category = "mammal";
    }
    else if (species == "goldfish" || species == "shark")
    {
        category = "fish";
    }
    else
    {
        category = "bird";
    }
}

string Animal::getSpecies()
{
    return species;
}

string Animal::getCategory()
{
    return category;
}

string Animal::getGender()
{
    return gender;
}

int Animal::getAge()
{
    return age;
}

void Animal::ageOneMonth()
{
    age = age + 1;
}

int Animal::getBirthInterval()
{
    // Mammals every 12 months, fish every 6, birds every 9
    if (category == "mammal")
    {
        return 12;
    }
    else if (category == "fish")
    {
        return 6;
    }
    else
    {
        return 9;
    }
}

int Animal::getLifespan()
{
    // Fish die at 24 months, birds at 30, mammals at 48
    if (category == "mammal")
    {
        return 48;
    }
    else if (category == "fish")
    {
        return 24;
    }
    else
    {
        return 30;
    }
}

bool Animal::isInHeat()
{
    // Only females give birth.
    // age > 0 so a newborn (age 0) does not count.
    // age % interval == 0 means the age is an exact multiple of the interval,
    // e.g. a female cat gives birth at 12, 24, 36 months.
    if (gender == "female" && age > 0 && age % getBirthInterval() == 0)
    {
        return true;
    }
    return false;
}

string Animal::describe()
{
    return "I am a " + gender + " " + species + ", " + to_string(age) + " months old";
}
