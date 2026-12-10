// main.cpp
// Noah's Ark Inventory Application
// Keeps track of the animals on the ark as months pass.

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Animal.h"
using namespace std;

const int MAX_ANIMALS = 50;       // ark capacity
const int WIN_MONTH = 36;         // reach this month to win
const string SAVE_FILE = "ark_save.txt";

// The six species on the ark
const int NUM_SPECIES = 6;
const string SPECIES_LIST[NUM_SPECIES] = {"cat", "dog", "goldfish", "shark", "eagle", "parakeet"};

// Function prototypes
void startNewGame(vector<Animal>& ark, int& months);
void passMonth(vector<Animal>& ark, int& months);
void showInventory(vector<Animal>& ark);
bool checkGameOver(vector<Animal>& ark);
void saveGame(vector<Animal>& ark, int months);
bool loadGame(vector<Animal>& ark, int& months);

int main()
{
    srand(time(0)); // seed the random number generator

    vector<Animal> ark; // every animal on the ark
    int months = 0;     // months spent on the ark
    char answer;

    // Ask if the player wants to load a saved game
    cout << "Load saved game? (y/n): ";
    cin >> answer;

    if (answer == 'y' || answer == 'Y')
    {
        if (loadGame(ark, months) == false)
        {
            cout << "No saved game found. Starting a new game." << endl;
            startNewGame(ark, months);
        }
    }
    else
    {
        startNewGame(ark, months);
    }

    int choice = 0;
    bool gameOver = false;

    while (choice != 4 && gameOver == false)
    {
        cout << endl;
        cout << "You have been on the ark for " << months << " months. Would you like to:" << endl;
        cout << "1 - Let another month pass" << endl;
        cout << "2 - Check inventory" << endl;
        cout << "3 - Save game" << endl;
        cout << "4 - Quit" << endl;
        cout << "Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                passMonth(ark, months);
                gameOver = checkGameOver(ark);

                // Win if the player reaches month 36 and the game is not over
                if (gameOver == false && months >= WIN_MONTH)
                {
                    cout << endl << "You made it to " << WIN_MONTH
                        << " months with every species alive. You win!" << endl;
                    gameOver = true;
                }
                break;
            case 2:
                showInventory(ark);
                break;
            case 3:
                saveGame(ark, months);
                break;
            case 4:
                cout << "Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice. Enter 1, 2, 3, or 4." << endl;
        }
    }

    return 0;
}

// Fills the ark with one male and one female of each species, all age 0
void startNewGame(vector<Animal>& ark, int& months)
{
    ark.clear();
    months = 0;

    for (int i = 0; i < NUM_SPECIES; i++)
    {
        ark.push_back(Animal(SPECIES_LIST[i], "male", 0));
        ark.push_back(Animal(SPECIES_LIST[i], "female", 0));
    }
}

// Moves the game forward one month: aging, deaths, then births
void passMonth(vector<Animal>& ark, int& months)
{
    months++;

    // 1. Age every animal by one month
    for (int i = 0; i < (int) ark.size(); i++)
    {
        ark[i].ageOneMonth();
    }

    // 2. Animals that reach their lifespan die of old age.
    //    Loop backward so erasing an animal does not skip the next one.
    for (int i = (int) ark.size() - 1; i >= 0; i--)
    {
        if (ark[i].getAge() >= ark[i].getLifespan())
        {
            cout << "A " << ark[i].getGender() << " " << ark[i].getSpecies()
                << " died of old age." << endl;
            ark.erase(ark.begin() + i);
        }
    }

    // 3. Each female in heat gives birth to one baby of the same species.
    //    Save the count first so newborns added this month are not checked.
    int count = (int) ark.size();
    for (int i = 0; i < count; i++)
    {
        if (ark[i].isInHeat())
        {
            if ((int) ark.size() >= MAX_ANIMALS)
            {
                cout << "The ark is full. A " << ark[i].getSpecies()
                    << " could not give birth." << endl;
            }
            else
            {
                // Baby is randomly male or female
                string babyGender;
                if (rand() % 2 == 0)
                {
                    babyGender = "male";
                }
                else
                {
                    babyGender = "female";
                }

                ark.push_back(Animal(ark[i].getSpecies(), babyGender, 0));
                cout << "A " << babyGender << " " << ark[i].getSpecies()
                    << " was born." << endl;
            }
        }
    }
}

// Prints every animal on the ark
void showInventory(vector<Animal>& ark)
{
    cout << endl;
    for (int i = 0; i < (int) ark.size(); i++)
    {
        cout << "Animal #" << (i + 1) << ": " << ark[i].describe() << endl;
    }
    cout << "Total animals: " << ark.size() << " / " << MAX_ANIMALS << endl;
}

// Returns true if any species is extinct or cannot reproduce
// (cannot reproduce = no male or no female left)
bool checkGameOver(vector<Animal>& ark)
{
    for (int s = 0; s < NUM_SPECIES; s++)
    {
        int males = 0;
        int females = 0;

        // Count males and females of this species
        for (int i = 0; i < (int) ark.size(); i++)
        {
            if (ark[i].getSpecies() == SPECIES_LIST[s])
            {
                if (ark[i].getGender() == "male")
                {
                    males++;
                }
                else
                {
                    females++;
                }
            }
        }

        if (males == 0 && females == 0)
        {
            cout << endl << "GAME OVER: the " << SPECIES_LIST[s] << " is extinct." << endl;
            return true;
        }
        if (males == 0 || females == 0)
        {
            cout << endl << "GAME OVER: the " << SPECIES_LIST[s]
                << " can no longer reproduce." << endl;
            return true;
        }
    }
    return false;
}

// Writes the game to a text file.
// Format: first line is months, second line is number of animals,
// then one line per animal: species gender age
void saveGame(vector<Animal>& ark, int months)
{
    ofstream outFile(SAVE_FILE);

    if (!outFile)
    {
        cout << "Error: could not save the game." << endl;
        return;
    }

    outFile << months << endl;
    outFile << ark.size() << endl;
    for (int i = 0; i < (int) ark.size(); i++)
    {
        outFile << ark[i].getSpecies() << " " << ark[i].getGender() << " "
            << ark[i].getAge() << endl;
    }

    outFile.close();
    cout << "Game saved." << endl;
}

// Reads the game from the text file. Returns false if no file exists.
bool loadGame(vector<Animal>& ark, int& months)
{
    ifstream inFile(SAVE_FILE);

    if (!inFile)
    {
        return false;
    }

    int count;
    string species, gender;
    int age;

    ark.clear();
    inFile >> months;
    inFile >> count;
    for (int i = 0; i < count; i++)
    {
        inFile >> species >> gender >> age;
        ark.push_back(Animal(species, gender, age));
    }

    inFile.close();
    cout << "Game loaded." << endl;
    return true;
}