#ifndef PHYSICS_H
#define PHYSICS_H
using namespace std;

// here are all the movement rules which also have time and energy usage
bool movePlayer(int targetFloor, int targetRoom);
bool performWindowVault(int targetFloor, int targetRoom);
bool useLift(int targetFloor);
void applyEnergyCost(int cost);
void applyTimeCost(int cost);

#endif