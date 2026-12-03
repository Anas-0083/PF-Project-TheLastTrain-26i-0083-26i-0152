#include <iostream>
#include "../../include/config.h"
#include "../../include/state.h"
#include "../../include/level.h"
#include "../../include/physics.h"
using namespace std;

// this function applies energy usage.
void applyEnergyCost(int cost) {
    energy -= cost;
    if (energy > maxEnergy) {
        energy = maxEnergy;
    }
    if (energy <= 0) {
        energy = 0;
        isGameOver = true;
        cout << "\n[EXHAUSTED] You ran out of energy and collapsed before catching the last train!" << endl;
    }
}

// this function applies time usage.
void applyTimeCost(int cost) {
    timeLeft -= cost;
    if (timeLeft > maxTime) {
        timeLeft = maxTime;
    }
    if (timeLeft <= 0) {
        timeLeft = 0;
        isGameOver = true;
        cout << "\n[TIME'S UP] You hear the last train's horn echo in the distance. You missed it!" << endl;
    }
}

// this function handles player movement between rooms and floors.
bool movePlayer(int targetFloor, int targetRoom) {
    if (targetFloor < 1 || targetFloor > 5 || targetRoom < 1 || targetRoom > 4) {
        cout << "Cannot move outside building bounds." << endl;
        return false;
    }

    int f = currentFloor;
    int r = currentRoom;

    if ((f == 4 && r == 2 && targetFloor == 4 && targetRoom == 3) ||
        (f == 4 && r == 3 && targetFloor == 4 && targetRoom == 2)) {
        cout << "Blocked by an impassable solid wall (#) between F4-R2 and F4-R3!" << endl;
        return false;
    }

    if ((f == 3 && r == 1 && targetFloor == 3 && targetRoom == 2) ||
        (f == 3 && r == 2 && targetFloor == 3 && targetRoom == 1)) {
        if (!inventory[0]) {
            cout << "Locked Door (L)! You need the Master Key from F1-R2 in your inventory." << endl;
            return false;
        }
        currentFloor = targetFloor;
        currentRoom = targetRoom;
        applyEnergyCost(2);
        applyTimeCost(1);
        cout << "Unlocked door with Master Key and moved to F" << currentFloor << "-R" << currentRoom << " (-2E, -1T)." << endl;
        return true;
    }

    bool isDoor =
        (f == targetFloor) &&
        ((f == 1 && ((r == 3 && targetRoom == 4) || (r == 4 && targetRoom == 3))) ||
         (f == 2 && ((r == 1 && targetRoom == 2) || (r == 2 && targetRoom == 1) ||
                     (r == 3 && targetRoom == 4) || (r == 4 && targetRoom == 3))) ||
         (f == 3 && ((r == 3 && targetRoom == 4) || (r == 4 && targetRoom == 3))) ||
         (f == 4 && ((r == 3 && targetRoom == 4) || (r == 4 && targetRoom == 3))) ||
         (f == 5 && ((r == 1 && targetRoom == 2) || (r == 2 && targetRoom == 1) ||
                     (r == 2 && targetRoom == 3) || (r == 3 && targetRoom == 2))));

    if (isDoor) {
        currentFloor = targetFloor;
        currentRoom = targetRoom;
        applyEnergyCost(2);
        applyTimeCost(1);
        cout << "Moved through door to F" << currentFloor << "-R" << currentRoom << " (-2E, -1T)." << endl;
        return true;
    }

    bool isStair =
        (r == 1 && targetRoom == 1) &&
        ((f == 1 && targetFloor == 2) || (f == 2 && targetFloor == 1) ||
         (f == 2 && targetFloor == 3) || (f == 3 && targetFloor == 2) ||
         (f == 4 && targetFloor == 5) || (f == 5 && targetFloor == 4));

    if (isStair) {
        currentFloor = targetFloor;
        currentRoom = targetRoom;
        applyEnergyCost(2);
        applyTimeCost(1);
        cout << "Took staircase to F" << currentFloor << "-R" << currentRoom << " (-2E, -1T)." << endl;
        return true;
    }

    cout << "No direct door or staircase connects F" << f << "-R" << r
         << " to F" << targetFloor << "-R" << targetRoom << "." << endl;
    return false;
}

// this function lets you vault through a window to another room.
bool performWindowVault(int targetFloor, int targetRoom) {
    int f = currentFloor;
    int r = currentRoom;

    bool validWindow =
        (f == targetFloor) &&
        ((f == 1 && ((r == 1 && targetRoom == 2) || (r == 2 && targetRoom == 1))) ||
         (f == 3 && ((r == 2 && targetRoom == 3) || (r == 3 && targetRoom == 2))) ||
         (f == 4 && ((r == 1 && targetRoom == 2) || (r == 2 && targetRoom == 1))) ||
         (f == 5 && ((r == 3 && targetRoom == 4) || (r == 4 && targetRoom == 3))));

    if (!validWindow) {
        cout << "There is no window connecting F" << f << "-R" << r
             << " to F" << targetFloor << "-R" << targetRoom << "." << endl;
        return false;
    }

    currentRoom = targetRoom;
    applyEnergyCost(3);
    applyTimeCost(2);
    cout << "Vaulted through window to F" << currentFloor << "-R" << currentRoom << " (-3E, -2T)." << endl;
    return true;
}

// this function lets you use a lift to move between floors.
bool useLift(int targetFloor) {
    if (targetFloor < 1 || targetFloor > 5 || targetFloor == currentFloor) {
        cout << "Invalid lift destination floor." << endl;
        return false;
    }

    if ((currentFloor == 1 || currentFloor == 2) && (currentRoom == 2 || currentRoom == 3)) {
        if (targetFloor != 1 && targetFloor != 2) {
            cout << "Lift 1 only operates between Floor 1 and Floor 2." << endl;
            return false;
        }
        currentFloor = targetFloor;
        applyEnergyCost(4);
        applyTimeCost(3);
        cout << "Rode Lift 1 to F" << currentFloor << "-R" << currentRoom << " (-4E, -3T)." << endl;
        return true;
    }

    if (currentRoom == 4 && (currentFloor == 2 || currentFloor == 4 || currentFloor == 5)) {
        if (targetFloor != 2 && targetFloor != 4 && targetFloor != 5) {
            cout << "Lift 2 only stops at Floors 2, 4, and 5 (Room 4)." << endl;
            return false;
        }

        if (objectiveCompleted[0] && inventory[2]) {
            currentFloor = targetFloor;
            applyEnergyCost(4);
            applyTimeCost(3);
            cout << "Rode Lift 2 to F" << currentFloor << "-R4 (-4E, -3T)." << endl;
            return true;
        }

        if (inventory[4] && emergencyTrips > 0) {
            emergencyTrips--;
            currentFloor = targetFloor;
            applyEnergyCost(4);
            applyTimeCost(3);
            cout << "Used Emergency Access Card on Lift 2! Remaining emergency trips: "
                 << emergencyTrips << " (-4E, -3T)." << endl;
            return true;
        }

        cout << "Lift 2 is offline! Install Fuse at F3-R4 & carry Lift Pass, or use Emergency Card." << endl;
        return false;
    }

    cout << "There is no lift available in F" << currentFloor << "-R" << currentRoom << "." << endl;
    return false;
}

