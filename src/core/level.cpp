#include <iostream>
#include <fstream>
#include <sstream>
#include "../../include/config.h"
#include "../../include/state.h"
#include "../../include/level.h"
using namespace std;

int roomType[6][5] = {0};
bool roomHasItem[6][5] = {false};
int roomItemId[6][5] = {-1};
bool roomLocked[6][5] = {false};
string roomDescription[6][5] = {""};

// this function renders the map.
bool loadBuildingMap(const string& filepath) {
    ifstream file(filepath);
    if (!file.is_open()) {
        cout << "Error: Could not open map file " << filepath << endl;
        return false;
    }
    string line;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }
        stringstream ss(line);
        int floor, room, type, hasItem, itemId, locked;
        string description;
        if (ss >> floor >> room >> type >> hasItem >> itemId >> locked >> description) {
            if (floor >= 1 && floor <= 5 && room >= 1 && room <= 4) {
                roomType[floor][room] = type;
                roomHasItem[floor][room] = (hasItem == 1);
                roomItemId[floor][room] = itemId;
                roomLocked[floor][room] = (locked == 1);
                roomDescription[floor][room] = description;
            }
        }
    }
    file.close();
    return true;
}

// this functions checks if the player's move is valid or not.
bool isValidMove(int fromFloor, int fromRoom, int toFloor, int toRoom) {
    if (toFloor < 1 || toFloor > 5 || toRoom < 1 || toRoom > 4) {
        return false;
    }
    bool sameFloorAdjacent = (toFloor == fromFloor && (toRoom == fromRoom + 1 || toRoom == fromRoom - 1));
    bool floorTransition = (toRoom == fromRoom && (toFloor == fromFloor + 1 || toFloor == fromFloor - 1));

    return sameFloorAdjacent || floorTransition;
}

// this function checks if a room is locked.
bool isLockedDoor(int floor, int room) {
    if (floor < 1 || floor > 5 || room < 1 || room > 4) {
        return true;
    }
    return roomLocked[floor][room];
}

// this function displlays the info of the room you are in.
void displayCurrentRoomInfo() {
    if (currentFloor < 1 || currentFloor > 5 || currentRoom < 1 || currentRoom > 4) {
        cout << "\n[Error: Invalid Location]" << endl;
        return;
    }
    cout << " FLOOR " << currentFloor << " - ROOM " << currentRoom << endl;
    cout << "----------------------------------------" << endl;
    cout << " Location: " << roomDescription[currentFloor][currentRoom] << endl;
    cout << " Room Type: " << roomType[currentFloor][currentRoom] << endl;
    if (roomLocked[currentFloor][currentRoom]) {
        cout << " Status: [LOCKED]" << endl;
    } else {
        cout << " Status: [UNLOCKED]" << endl;
    }
    if (roomHasItem[currentFloor][currentRoom]) {
        cout << " Notice: An item is present in this room (ID: " << roomItemId[currentFloor][currentRoom] << ")." << endl;
    }
}

