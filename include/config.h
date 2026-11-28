#ifndef CONFIG_H
#define CONFIG_H
using namespace std;

// here we have stored all global constants and dimensions
const int totalFloors = 5;
const int roomsperFloor = 4;
const int maxEnergy = 100;
const int maxTime = 100;

extern int currentFloor;
extern int currentRoom;
extern int energy;
extern int timeLeft;
extern int score;
extern int emergencyTrips;

extern bool inventory[10];
extern bool itemCollected[6][5];
extern bool objectiveCompleted[10];

#endif