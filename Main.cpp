#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <limits>

using namespace std;
//constants declared
const int max = 50;
const int winm = 36;
const string SAVE_FILE = "arksave.txt";
//a animal class allows for easy cataloging
class Animal {
private:
    string species;
    char gender;
    int age;
    string name;

public:
    Animal() {
        species = "cat";
        gender = 'M';
        age = 0;
        name = "Unnamed";
    }

    Animal(string animalSpecies, char animalSex,
           int animalAge, string animalName) {
        species = animalSpecies;
        gender = animalSex;
        age = animalAge;
        name = animalName;
    }

    string getSpecies() const {
        return species;
    }

    char getGender() const {
        return gender;
    }

    int getAge() const {
        return age;
    }

    string getName() const {
        return name;
    }

    void ageOneMonth() {
        age++;
    }

    void display(int number) const {
        cout << "Animal #" << number << ": "
             << name << " is a "
             << (gender == 'F' ? "female " : "male ")
             << species << ", "
             << age << " months old." << endl;
    }
};

// function to generate a random animal name based on a quick google search for animal nams for each catagory

string generateAnimalName(const string& species,
                          int& nextNameNumber) {
    vector<string> firstNames;
    vector<string> secondNames;

    if (species == "cat") {
        firstNames = {"Mochi", "Patches", "Clover", "Mittens",
                      "Jasper", "Pepper", "Maple", "Tigger"};
        secondNames = {"Moonbeam", "Whiskers", "Pebble", "Sprout",
                       "Buttons", "Comet", "Muffin", "Shadow"};
    }
    else if (species == "dog") {
        firstNames = {"Baxter", "Daisy", "Waffles", "Scout",
                      "Rosie", "Copper", "Archie", "Hazel"};
        secondNames = {"Biscuit", "Ranger", "Puddles", "Sunny",
                       "Bandit", "Pickles", "Rocket", "Doodle"};
    }
    else if (species == "goldfish") {
        firstNames = {"Coral", "Bubbles", "Nemo", "Marina",
                      "Guppy", "Pearl", "Splash", "Finley"};
        secondNames = {"Seashell", "Ripple", "Treasure", "Kelp",
                       "Tidepool", "Sparkle", "Drift", "Reef"};
    }
    else if (species == "shark") {
        firstNames = {"Jaws", "Mako", "Riptide", "Tsunami",
                      "Chomper", "Deepblue", "Breaker", "Saber"};
        secondNames = {"Storm", "Wave", "Shadow", "Tooth",
                       "Thunder", "Current", "Surge", "Reef"};
    }
    else if (species == "eagle") {
        firstNames = {"Apollo", "Freedom", "Talons", "Summit",
                      "Aquila", "Flare", "Sierra", "Atlas"};
        secondNames = {"Skywatcher", "Thunderwing", "Glider", "Ember",
                       "Highwind", "Cloudrunner", "Dawn", "Stormfeather"};
    }
    else {
        firstNames = {"Kiwi", "Peaches", "Pip", "Lime",
                      "Mango", "Tiki", "Chirpy", "Bluebell"};
        secondNames = {"Songbird", "Feather", "Sunshine", "Melody",
                       "Sprinkles", "Breezy", "Jingles", "Skittles"};
    }

    int firstIndex = rand() % firstNames.size();
    int secondIndex = rand() % secondNames.size();

    string fullName = firstNames[firstIndex] + "-" +
                      secondNames[secondIndex] + "-" +
                      to_string(nextNameNumber);

    nextNameNumber++;

    return fullName;
}


//chcks to see when the animals can reproduce 
int reproductionInterval(const string& species) {
    if (species == "cat" || species == "dog")
        return 12;

    if (species == "goldfish" || species == "shark")
        return 6;

    if (species == "eagle" || species == "parakeet")
        return 9;

    return 0;
}

//I guess this was needed in order to allow the can spsecieces reproduce function to work
vector<string> list_example() {
    vector<string> species;

    species.push_back("cat");
    species.push_back("dog");
    species.push_back("goldfish");
    species.push_back("shark");
    species.push_back("eagle");
    species.push_back("parakeet");

    return species;
}

// checks for oboth male and female to make a baby
bool reproducecheck(const vector<Animal>& animals,
                         const string& speciesName) {
    bool hm = false;
    bool hf = false;

    for (int i = 0; i < animals.size(); i++) {
        if (animals[i].getSpecies() == speciesName) {
            if (animals[i].getGender() == 'M')
                hm = true;
            else
                hf = true;
        }
    }

    return hm && hf;
}

// checks to see if any animals are extinct
// also checks if species can no longer reproduce
bool check(const vector<Animal>& animals) {
    vector<string> species = list_example();

    for (int i = 0; i < species.size(); i++) {
        bool hasSpecies = false;

        for (int j = 0; j < animals.size(); j++) {
            if (animals[j].getSpecies() == species[i]) {
                hasSpecies = true;
                break;
            }
        }

        if (!hasSpecies) {
            cout << "\nGAME OVER: The "
                 << species[i]
                 << " species has become extinct."
                 << endl;
            return false;
        }

        if (!reproducecheck(animals, species[i])) {
            cout << "\nGAME OVER: The "
                 << species[i]
                 << " species can no longer reproduce."
                 << endl;
            return false;
        }
    }

    return true;
}

// reads the inventory
void showInventory(const vector<Animal>& animals,
                   int month) {
    cout << "\n+============INVENTORY ============+"
         << endl;

    cout << "Month: " << month << endl;

    cout << "Total animals: "
         << animals.size() << " / "
         << ::max << endl << endl;

    if (animals.empty()) {
        cout << "There are no more animals on the ark."
             << endl;
    }

    for (int i = 0; i < animals.size(); i++) {
        animals[i].display(i + 1);
    }

    cout << "=====================================+"
         << endl;
}


void advanceMonth(vector<Animal>& animals,
                  int& month,
                  int& nextNameNumber) {
                      
    //advanced the game by a month
    month++;

    cout << "\nMonth " << month << " begins."
         << endl;

    //age animals
    for (int i = 0; i < animals.size(); i++) {
        animals[i].ageOneMonth();
    }

    // random deaths
    // also added deaths for old age
    int deaths = 0;

    for (int i = animals.size() - 1; i >= 0; i--) {
        bool olddeath = animals[i].getAge() >= 60;

        bool randomDeath = (rand() % 1000) < 10;

        if (olddeath || randomDeath) {
            cout << animals[i].getName()
                 << " has died." << endl;

            animals.erase(animals.begin() + i);
            deaths++;
        }
    }

    if (deaths == 0)
        cout << "No animals died this month." << endl;

    if (!check(animals))
        return;

    vector<Animal> baby;
//realized that babys are diffretn from the breeding population so I spereated them
    for (int i = 0; i < animals.size(); i++) {
        if (animals[i].getGender() == 'F') {
            int interval =
                reproductionInterval(
                    animals[i].getSpecies()
                );

            if (interval > 0 &&
                animals[i].getAge() % interval == 0) {

                if (animals.size() + baby.size()
                    < ::max) {

                    char babySex =
                        (rand() % 2 == 0) ? 'M' : 'F';

                    string babyName =
                        generateAnimalName(
                            animals[i].getSpecies(),
                            nextNameNumber
                        );

                    baby.push_back(
                        Animal(
                            animals[i].getSpecies(),
                            babySex,
                            0,
                            babyName
                        )
                    );

                    cout << "A baby "
                         << animals[i].getSpecies()
                         << " named " << babyName
                         << " was born!  " << endl;
                }
                else {
                    cout << "The ark is full. "
                         << "No more animals can be born."
                         << endl;
                }
            }
        }
    }

   
    for (int i = 0; i < baby.size(); i++) {
        animals.push_back(baby[i]);
    }

    cout << baby.size()
         << " animals were born this month."
         << endl;

    cout << "The ark now has "
         << animals.size() << " animals."
         << endl;
}

//this took the longest to get working
// basically it lists out basic game info like month and the amount of animals and nextNameNumber
// adds it to file and then also goes through for each animal and cataloges name and age
bool saveGame(const vector<Animal>& animals,
              int month,
              int nextNameNumber) {
    ofstream outputFile(SAVE_FILE.c_str());

    if (!outputFile) {
        cout << "Could not save the game."
             << endl;
        return false;
    }

    outputFile << month << endl;
    outputFile << animals.size() << endl;
    outputFile << nextNameNumber << endl;

    for (int i = 0; i < animals.size(); i++) {
        outputFile << animals[i].getSpecies() << " "
                   << animals[i].getGender() << " "
                   << animals[i].getAge() << " "
                   << animals[i].getName() << endl;
    }

    outputFile.close();

    cout << "Game saved successfully." << endl;

    return true;
}

// when loading it reads this info listed out and then sets the game to that information.
//there is probably a way to code this(like store each name and number through some sort of code) so people cant check
bool loadGame(vector<Animal>& animals,
              int& month,
              int& nextNameNumber) {
    ifstream inputFile(SAVE_FILE.c_str());

    if (!inputFile) {
        cout << "No saved game was found."
             << endl;
        return false;
    }

    int savedMonth;
    int animalCount;
    int savedNextNameNumber;

    if (!(inputFile >> savedMonth >> animalCount) ||
        animalCount < 0 || animalCount > ::max) {
        cout << "The save file is not valid."
             << endl;
        return false;
    }

    if (!(inputFile >> savedNextNameNumber) ||
        savedNextNameNumber < 1) {
        cout << "The save file is not valid."
             << endl;
        return false;
    }

    vector<Animal> loadedAnimals;

    for (int i = 0; i < animalCount; i++) {
        string species;
        char gender;
        int age;
        string name;

        if (!(inputFile >> species >> gender >> age >> name) ||
            (gender != 'M' && gender != 'F') || age < 0) {
            cout << "The save file is not valid."
                 << endl;
            return false;
        }

        loadedAnimals.push_back(
            Animal(species, gender, age, name)
        );
    }

    animals = loadedAnimals;
    month = savedMonth;
    nextNameNumber = savedNextNameNumber;

    inputFile.close();

    cout << "Saved game loaded successfully."
         << endl;

    return true;
}

//this creates the starting 12 animals
void startNewGame(vector<Animal>& animals,
                  int& month,
                  int& nextNameNumber) {
    animals.clear();

    month = 0;
    nextNameNumber = 1;

    vector<string> species = list_example();

    for (int i = 0; i < species.size(); i++) {
        animals.push_back(
            Animal(
                species[i],
                'M',
                0,
                generateAnimalName(
                    species[i], nextNameNumber
                )
            )
        );

        animals.push_back(
            Animal(
                species[i],
                'F',
                0,
                generateAnimalName(
                    species[i], nextNameNumber
                )
            )
        );
    }
}

int main() {
    srand(static_cast<unsigned int>(time(0)));

    vector<Animal> animals;

    int month = 0;
    int nextNameNumber = 1;

    cout << "+======================================+"
         << endl;

    cout << "       NOAH'S ARK GAME"
         << endl;

    cout << "+======================================+"
         << endl;

    char loadChoice;

    cout << "Would you like to load a saved game? (y/n): ";
    cin >> loadChoice;

    if (loadChoice == 'y' || loadChoice == 'Y') {
        if (!loadGame(animals, month, nextNameNumber)) {
            cout << "Starting a new game instead."
                 << endl;

            startNewGame(animals, month, nextNameNumber);
        }
    }
    else {
        startNewGame(animals, month, nextNameNumber);
    }

    bool gameRunning = true;

    while (gameRunning) {
        if (!check(animals))
            break;

        if (month >= winm) {
            cout << "\nCONGRATULATIONS! You reached month "
                 << winm
                 << " with all six species still able to reproduce!"
                 << endl;
            break;
        }

        cout << "\nYou have been on the ark for "
             << month << " months."
             << endl;

        cout << "1 - Let another month pass" << endl;
        cout << "2 - Check inventory" << endl;
        cout << "3 - Quit" << endl;
        cout << "4 - Save game" << endl;
        cout << "5 - Load saved game" << endl;

        cout << "Enter your choice: ";

        int choice;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            cout << "Please enter a number from 1 to 5."
                 << endl;

            continue;
        }

        switch (choice) {
            case 1:
                advanceMonth(
                    animals, month, nextNameNumber
                );

                saveGame(
                    animals, month, nextNameNumber
                );
                break;

            case 2:
                showInventory(animals, month);
                break;

            case 3:
                saveGame(
                    animals, month, nextNameNumber
                );

                cout << "Thanks for playing Noah's Ark Inventory!"
                     << endl;

                gameRunning = false;
                break;

            case 4:
                saveGame(
                    animals, month, nextNameNumber
                );
                break;

            case 5:
                if (loadGame(
                    animals, month, nextNameNumber
                )) {
                    cout << "Your saved game is ready."
                         << endl;
                }
                break;

            default:
                cout << "Invalid choice. "
                     << "Please choose 1, 2, 3, 4, or 5."
                     << endl;
        }
    }

    return 0;
}
