#ifndef LEVEL_H
#define LEVEL_H
#include <string>
using namespace std;

// this part manages the map, movement validation and info on levels/rooms
bool loadBuildingMap(const string& filepath);
bool isValidMove(int fromFloor, int fromRoom, int toFloor, int toRoom);
bool isLockedDoor(int floor, int room);
void displayCurrentRoomInfo();

#endif