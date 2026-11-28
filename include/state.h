#ifndef STATE_H
#define STATE_H
#include <string>
#include "config.h"
using namespace std;

// this part stores player stats like your inventory etc, current exact location etc.
extern int currentFloor;
extern int currentRoom;
extern int energy;
extern int timeLeft;
extern int score;
extern int emergencyTrips;
extern bool isGameOver;
extern bool hasWon;

extern bool inventory[10];
extern bool clueFound[3]; // we will store 427 in this array because 427 is the code to unlock the door to final room
extern bool objectiveCompleted[10];
extern int energyPacksRemaining;

void initGameState();
void addItemToInventory(int itemId);
bool hasItem(int itemId);
bool saveGameStateToFile(const string& filepath);
bool loadGameStateFromFile(const string& filepath);

#endif