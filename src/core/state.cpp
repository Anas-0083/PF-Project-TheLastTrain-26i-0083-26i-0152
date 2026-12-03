#include <iostream>
#include <fstream>
#include "../../include/config.h"
#include "../../include/state.h"
#include "../../include/logger.h"
using namespace std;

int currentFloor = 1;
int currentRoom = 1;
int energy = 100;
int timeLeft = 60;
int score = 0;
int emergencyTrips = 0;
int energyPacksRemaining = 0;
bool isGameOver = false;
bool hasWon = false;
bool inventory[10] = {false};
bool clueFound[3] = {false};
bool objectiveCompleted[10] = {false};
bool itemCollected[6][5] = {};

// this function initializes the game state, including player stats, inventory etc.
void initGameState() {
    currentFloor = 1;
    currentRoom = 1;
    energy = 100;
    timeLeft = 60;
    score = 0;
    emergencyTrips = 0;
    energyPacksRemaining = 0;
    isGameOver = false;
    hasWon = false;
    for (int i = 0; i < 10; i++) {
        inventory[i] = false;
    }
    for (int i = 0; i < 3; i++) {
        clueFound[i] = false;
    }
    for (int i = 0; i < 10; i++) {
        objectiveCompleted[i] = false;
    }
    for (int f = 0; f < 6; f++) {
        for (int r = 0; r < 5; r++) {
            itemCollected[f][r] = false;
        }
    }
}

// this function adds an item to the player's inventory and updates the score.
void addItemToInventory(int itemId) {
    if (itemId >= 0 && itemId < 10) {
        inventory[itemId] = true;
        score += 10;
    }
}

// this function is for checking if player has an item in their inventory.
bool hasItem(int itemId) {
    if (itemId >= 0 && itemId < 10) {
        return inventory[itemId];
    }
    return false;
}

// this function saves the current game state to a file.
bool saveGameStateToFile(const string& filepath) {
    ofstream outFile(filepath);
    if (!outFile.is_open()) {
        cout << "Error: Could not open " << filepath << " for saving. Make sure the /out folder exists." << endl;
        return false;
    }
    // these are player stats and coords.
    outFile << currentFloor << " " << currentRoom << endl;
    outFile << energy << " " << timeLeft << " " << score << " " << emergencyTrips << " " << energyPacksRemaining << endl;
    // this is inventory.
    for (int i = 0; i < 10; i++) {
        outFile << inventory[i] << " ";
    }
    outFile << endl;
    // these are clues.
    for (int i = 0; i < 3; i++) {
        outFile << clueFound[i] << " ";
    }
    outFile << endl;
    // these are objectives.
    for (int i = 0; i < 10; i++) {
        outFile << objectiveCompleted[i] << " ";
    }
    outFile << endl;
    // these are items collected in rooms.
    for (int f = 1; f <= 5; f++) {
        for (int r = 1; r <= 4; r++) {
            outFile << itemCollected[f][r] << " ";
        }
        outFile << endl;
    }
    outFile.close();
    logEvent("Saved game state to " + filepath);
    cout << "Game saved successfully to " << filepath << endl;
    return true;
}

// this function loads the game state from a file.
bool loadGameStateFromFile(const string& filepath) {
    ifstream inFile(filepath);
    if (!inFile.is_open()) {
        cout << "Error: No save file found at " << filepath << endl;
        return false;
    }
    inFile >> currentFloor >> currentRoom;
    inFile >> energy >> timeLeft >> score >> emergencyTrips >> energyPacksRemaining;
    for (int i = 0; i < 10; i++) {
        inFile >> inventory[i];
    }
    for (int i = 0; i < 3; i++) {
        inFile >> clueFound[i];
    }
    for (int i = 0; i < 10; i++) {
        inFile >> objectiveCompleted[i];
    }
    for (int f = 1; f <= 5; f++) {
        for (int r = 1; r <= 4; r++) {
            inFile >> itemCollected[f][r];
        }
    }
    inFile.close();
    logEvent("Loaded game state from " + filepath);
    cout << "Game loaded successfully from " << filepath << endl;
    return true;
}

