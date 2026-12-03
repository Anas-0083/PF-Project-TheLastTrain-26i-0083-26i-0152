#include <iostream>
#include "../../include/config.h"
#include "../../include/state.h"
#include "../../include/level.h"
#include "../../include/physics.h"
#include "../../include/switches.h"
using namespace std;

extern bool roomHasItem[6][5];
extern int roomItemId[6][5];
extern bool roomLocked[6][5];

bool powerRestored = false;
bool dispatchUnlocked = false;
bool terminalActivated = false;

// this function initializes switches and items.
void initSwitches() {
    powerRestored = false;
    dispatchUnlocked = false;
    terminalActivated = false;

    for (int f = 1; f <= 5; f++) {
        for (int r = 1; r <= 4; r++) {
            roomHasItem[f][r] = false;
            roomItemId[f][r] = -1;
            roomLocked[f][r] = false;
        }
    }

    roomHasItem[1][2] = true; roomItemId[1][2] = 0;
    roomHasItem[3][2] = true; roomItemId[3][2] = 1;
    roomHasItem[3][4] = true; roomItemId[3][4] = 2;
    roomHasItem[4][2] = true; roomItemId[4][2] = 3;
    roomHasItem[5][3] = true; roomItemId[5][3] = 6;

    roomLocked[3][2] = true;
    roomLocked[5][1] = true;
}

// this function handles item pickup in the current room.
void pickupRoomItem() {
    if (currentFloor == 1 && currentRoom == 4) {
        if (energyPacksRemaining > 0) {
            energyPacksRemaining--;
            applyEnergyCost(-25);
            applyEnergyCost(1);
            applyTimeCost(1);
            cout << "Picked up an Energy Pack ())! Restored +25 Energy ("
                 << energyPacksRemaining << " pack(s) remaining)." << endl;
        } else {
            cout << "No Energy Packs remaining in F1-R4." << endl;
        }
        return;
    }
    if (currentFloor == 2 && currentRoom == 3) {
        if (!objectiveCompleted[5]) {
            objectiveCompleted[5] = true;
            applyEnergyCost(-15);
            applyEnergyCost(1);
            applyTimeCost(1);
            cout << "Collected Emergency Toolkit (\\)! Restored +15 Energy." << endl;
        } else {
            cout << "You already collected the Emergency Toolkit here." << endl;
        }
        return;
    }
    if (currentFloor == 5 && currentRoom == 4) {
        if (!objectiveCompleted[6]) {
            objectiveCompleted[6] = true;
            applyTimeCost(-15);
            applyEnergyCost(1);
            applyTimeCost(1);
            cout << "Collected Observation Token (&)! Restored +15 Time." << endl;
        } else {
            cout << "You already collected the Observation Token here." << endl;
        }
        return;
    }
    if (!roomHasItem[currentFloor][currentRoom]) {
        cout << "There are no items to pick up in F" << currentFloor << "-R" << currentRoom << "." << endl;
        return;
    }

    int id = roomItemId[currentFloor][currentRoom];
    addItemToInventory(id);
    roomHasItem[currentFloor][currentRoom] = false;
    roomItemId[currentFloor][currentRoom] = -1;

    applyEnergyCost(1);
    applyTimeCost(1);

    if (id == 0) {
        score += 10;
        cout << "Picked up Master Key (<)! Unlocks F3-R1 <-> F3-R2. (+10 pts)" << endl;
    } else if (id == 1) {
        cout << "Picked up Fuse (*)! Install it at the Control Panel in F3-R4." << endl;
    } else if (id == 2) {
        score += 20;
        cout << "Picked up Lift Pass (()! Authorizes normal transit on Lift 2. (+20 pts)" << endl;
    } else if (id == 3) {
        addItemToInventory(4); // F4-R2 also contains the Emergency Access Card ($)
        cout << "Picked up Medical Kit (%) and Emergency Access Card ($)! (Grants 3 Lift 2 emergency trips)" << endl;
    } else if (id == 6) {
        cout << "Picked up Cat Carrier (@)! Use it to rescue the Cat in F3-R3." << endl;
    }
}

// this function unlocks a room if the correct passcode is provided.
bool unlockRoom(int targetFloor, int targetRoom, int passcode) {
    if (targetFloor < 1 || targetFloor > 5 || targetRoom < 1 || targetRoom > 4) {
        cout << "Invalid target room." << endl;
        return false;
    }
    if (targetFloor == 3 && (targetRoom == 1 || targetRoom == 2)) {
        if (!roomLocked[3][2]) {
            cout << "The F3 security door is already unlocked." << endl;
            return false;
        }
        if (hasItem(0)) {
            roomLocked[3][2] = false;
            score += 15;
            cout << "Unlocked F3-R1 <-> F3-R2 door using Master Key (<)! (+15 pts)" << endl;
            return true;
        } else {
            cout << "Locked! Requires Master Key (<) from F1-R2." << endl;
            return false;
        }
    }
    if (targetFloor == 5 && targetRoom == 1) {
        if (currentFloor != 5 || currentRoom != 1) {
            cout << "Move to F5-R1 to access the Security Cabinet." << endl;
            return false;
        }
        if (objectiveCompleted[3]) {
            cout << "The Security Cabinet is already unlocked." << endl;
            return false;
        }
        applyEnergyCost(1);
        applyTimeCost(1);
        if (passcode == 427) {
            roomLocked[5][1] = false;
            objectiveCompleted[3] = true;
            dispatchUnlocked = true;
            addItemToInventory(5);
            score += 40;
            cout << "ACCESS GRANTED (427)! Security Cabinet unlocked and Train Key acquired! (+40 pts)" << endl;
            return true;
        } else {
            cout << "Access Denied! Incorrect 3-digit passcode (inspect F3-R2, F4-R3, and F5-R1 for clues)." << endl;
            return false;
        }
    }

    cout << "There is nothing to unlock at F" << targetFloor << "-R" << targetRoom << "." << endl;
    return false;
}

// this function activates switches or terminals in the current room.
void activateRoomSwitch() {
    if (currentFloor == 3 && currentRoom == 4) {
        if (objectiveCompleted[0]) {
            cout << "The Fuse is already installed and Lift 2 is active." << endl;
            return;
        }
        if (hasItem(1)) {
            objectiveCompleted[0] = true;
            powerRestored = true;
            score += 20;
            applyEnergyCost(1);
            applyTimeCost(1);
            cout << "[CONTROL PANEL] Fuse (*) installed! Lift 2 is now operational! (+20 pts)" << endl;
        } else {
            cout << "Control Panel requires the Fuse (*) from F3-R2." << endl;
        }
        return;
    }
    if (currentFloor == 3 && currentRoom == 3) {
        if (objectiveCompleted[1]) {
            cout << "You have already secured the Cat in the Cat Carrier." << endl;
            return;
        }
        if (hasItem(6)) {
            objectiveCompleted[1] = true;
            score += 100;
            applyEnergyCost(1);
            applyTimeCost(1);
            cout << "[RESCUE] Safely secured the Cat (~) in the Cat Carrier! (+100 pts)" << endl;
        } else {
            cout << "The frightened Cat (~) won't come with you without the Cat Carrier (@) from F5-R3!" << endl;
        }
        return;
    }
    if (currentFloor == 4 && currentRoom == 1) {
        if (objectiveCompleted[2]) {
            cout << "You have already treated and rescued the Injured Passenger." << endl;
            return;
        }
        if (hasItem(3)) {
            objectiveCompleted[2] = true;
            score += 100;
            applyEnergyCost(1);
            applyTimeCost(1);
            cout << "[RESCUE] Treated and rescued the Injured Passenger (!) using the Medical Kit! (+100 pts)" << endl;
        } else {
            cout << "The Injured Passenger (!) needs treatment with the Medical Kit (%) from F4-R2!" << endl;
        }
        return;
    }
    if (currentFloor == 5 && currentRoom == 2) {
        if (hasItem(5)) {
            objectiveCompleted[4] = true;
            terminalActivated = true;
            score += 100;
            if (objectiveCompleted[1] && objectiveCompleted[2]) {
                score += 100;
            }
            hasWon = true;
            isGameOver = true;
            cout << "\n[VICTORY] Used Train Key to start and board The Last Train at F5-R2!" << endl;
        } else {
            cout << "The train controls are locked! Unlock the Security Cabinet in F5-R1 (code 427) to get the Train Key." << endl;
        }
        return;
    }

    cout << "There are no active switches, terminals, or rescue targets in F"
         << currentFloor << "-R" << currentRoom << "." << endl;
}

