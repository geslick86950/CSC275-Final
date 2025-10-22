// Gage Eslick

// Libraries
// I wanted to create an adventure game similar to Destiny 2 because that is one of my favorite games

#include <iostream>
#include <string>
#include <thread>
#include <fstream>
#include <vector>
#include <memory>
#include <exception>

// Functions
void showOpeningScreen(); // Function to display the opening screen with instructions
void showMenu();          // Function to display the main menu
void startMission();      // Function to start a mission
void viewStats();         // Function to view player stats
void saveProgress(const std::string& playerName, int level, int kills); // Save progress
void loadProgress(std::string& playerName, int& level, int& kills);     // Load progress

// Abstract Base Class Weapon
// Max explained that abstract classes help create a common place for similar items
class Weapon {
protected:
    std::string name; // Name of the weapon
    int damage;       // How much damage the weapon will do
public:
    Weapon(const std::string& weaponName, int dmg) : name(weaponName), damage(dmg) {}
    virtual void attack() = 0; // virtual function - Mason showed me how this makes the subclasses work
    virtual ~Weapon() {}       // Virtual destructor Max and mason told me that this is important when using polymorphism
};

// Derived Class RangedWeapon
// Max walked me through how to inherit from a base class and add specific behavior
class RangedWeapon : public Weapon {
    int range; // How far the weapon can shoot
public:
    RangedWeapon(const std::string& weaponName, int dmg, int rng)
        : Weapon(weaponName, dmg), range(rng) {}
    void attack() override {
        std::cout << name << " fires, dealing " << damage << " damage within " << range << " meters.\n";
    }
};

// Derived Class: MeleeWeapon
// This is for any melee weapons
class MeleeWeapon : public Weapon {
public:
    MeleeWeapon(const std::string& weaponName, int dmg)
        : Weapon(weaponName, dmg) {}
    void attack() override {
        std::cout << name << " strikes, dealing " << damage << " damage.\n";
    }
};

// Base Class: Character
// Mason explained how this is useful for creating a base for players and enemies
class Character {
protected:
    std::string name; // Name of the character
    int health;       // HP of the characters
public:
    Character(const std::string& charName, int hp) : name(charName), health(hp) {}
    virtual void attack() = 0; // Abstract function to force classes to implement the HP
    virtual ~Character() {}
};

// Derived Class: Guardian
// Max suggested using a smart pointer here to manage the weapons
class Guardian : public Character {
    std::unique_ptr<Weapon> weapon; // Unique pointer ensures only one Guardian owns the weapon
public:
    Guardian(const std::string& guardianName, int hp, std::unique_ptr<Weapon> wp)
        : Character(guardianName, hp), weapon(std::move(wp)) {}
    void attack() override {
        std::cout << name << " attacks!\n";
        weapon->attack(); // Calls the weapon's attack function
    }
};

// Derived Class: Enemy
// Mason thought it would be fun to have a simple enemy for now
class Enemy : public Character {
public:
    Enemy(const std::string& enemyName, int hp)
        : Character(enemyName, hp) {}
    void attack() override {
        std::cout << name << " lunges at you with its claws.\n";
    }
};

// Multithreading Function
// Max helped make sure that I knew how threads can be used to simulate things happening at the same time
void simulateEnemyWaves() {
    for (int i = 1; i <= 3; ++i) {
        std::cout << "Enemy wave " << i << " approaching...\n";
        std::this_thread::sleep_for(std::chrono::seconds(2)); // Simulates a delay in between the waves
    }
}

// Main Function
int main() {
    showOpeningScreen();
    showMenu();
    return 0;
}

// Function Definitions
void showOpeningScreen() {
    std::cout << "=== Destiny-inspired Adventure Game ===\n";
    std::cout << "Welcome, Guardian I have been waiting for you.\n";
    std::cout << "Instructions: Navigate through the menu to start missions, view stats, and more.\n\n";
}

void showMenu() {
    int choice; // Variable to store the users choice
    do {
        std::cout << "=== Main Menu ===\n";
        std::cout << "1. Start Mission\n";
        std::cout << "2. View Stats\n";
        std::cout << "3. Exit\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        try {
            if (std::cin.fail()) throw std::runtime_error("Invalid input, Please enter a number."); // Checks for invalid input

            switch (choice) {
            case 1: startMission(); break;
            case 2: viewStats(); break;
            case 3: std::cout << "Exiting game. See you next time, Guardian.\n"; break;
            default: std::cout << "Invalid choice. Try again.\n";
            }
        }
        catch (const std::exception& e) {
            // Mason taught me how exceptions can be used to handle errors
            std::cin.clear(); // Clear the error state
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Ignore bad input
            std::cout << "Error: " << e.what() << "\n";
        }
    } while (choice != 3);
}

void startMission() {
    std::cout << "Starting mission...\n";
    std::thread enemyWaves(simulateEnemyWaves); // Multithreading to simulate enemy waves
    enemyWaves.join(); // Wait for the thread to finish
    std::cout << "Mission completed great job Guardian enjoy your light.\n";
}
// This is the code for showing what level you are and how many kills you are at
void viewStats() {
    std::string playerName;
    int level = 0, kills = 0;
    try {
        loadProgress(playerName, level, kills);
        std::cout << "Player Name: " << playerName << "\n";
        std::cout << "Level: " << level << "\n";
        std::cout << "Kills: " << kills << "\n";
    }
    catch (const std::exception& e) {
        std::cout << "Error loading stats: " << e.what() << "\n";
    }
}

void saveProgress(const std::string& playerName, int level, int kills) {
    std::ofstream saveFile("progress.txt");
    if (!saveFile) throw std::ios_base::failure("Error opening file for saving.");
    saveFile << playerName << "\n" << level << "\n" << kills << "\n";
}

void loadProgress(std::string& playerName, int& level, int& kills) {
    std::ifstream loadFile("progress.txt");
    if (!loadFile) throw std::ios_base::failure("Error opening file for loading.");
    getline(loadFile, playerName);
    loadFile >> level >> kills;
}