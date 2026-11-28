#ifndef SWITCHES_H
#define SWITCHES_H
using namespace std;

// here we use the logic for collecting items, codes, and solving puzzles
void initSwitches();
void pickupRoomItem();
bool unlockRoom(int targetFloor, int targetRoom, int passcode = -1);
void activateRoomSwitch();

#endif