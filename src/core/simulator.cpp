#include <iostream>
#include <sstream>
#include <string>
#include "../../include/config.h"
#include "../../include/state.h"
#include "../../include/level.h"
#include "../../include/physics.h"
#include "../../include/switches.h"
#include "../../include/logger.h"
#include "../../include/util.h"
#include "../../include/viewer_iface.h"
#include "../../include/simulator.h"
using namespace std;

// this function initializes the simulation, including game state, switches, logger, map.
bool initSimulation() {
    initGameState();
    initSwitches();
    initLogger();

    if (!loadBuildingMap("data/building.txt")) {
        cout << "Fatal Error: Unable to load building map data." << endl;
        return false;
    }
    logEvent("Simulation initialized. Player started at Floor 1, Room 1.");
    return true;
}

// this function reads input commands and performs the actions.
void processCommand(const string& rawInput) {
    string cleaned = toLowerCase(rawInput);
    if (cleaned.empty()) {
        return;
    }
    stringstream ss(cleaned);
    string cmd;
    ss >> cmd;

    if (cmd == "left") {
        if (movePlayer(currentFloor, currentRoom - 1)) {
            logEvent("Moved left to Floor " + to_string(currentFloor) + ", Room " + to_string(currentRoom));
        }
    } 
    else if (cmd == "right") {
        if (movePlayer(currentFloor, currentRoom + 1)) {
            logEvent("Moved right to Floor " + to_string(currentFloor) + ", Room " + to_string(currentRoom));
        }
    } 
    else if (cmd == "up") {
        if (movePlayer(currentFloor + 1, currentRoom)) {
            logEvent("Moved up to Floor " + to_string(currentFloor) + ", Room " + to_string(currentRoom));
        }
    } 
    else if (cmd == "down") {
        if (movePlayer(currentFloor - 1, currentRoom)) {
            logEvent("Moved down to Floor " + to_string(currentFloor) + ", Room " + to_string(currentRoom));
        }
    } 
    else if (cmd == "vault") {
        int targetF, targetR;
        if (ss >> targetF >> targetR) {
            if (performWindowVault(targetF, targetR)) {
                logEvent("Vaulted to Floor " + to_string(currentFloor) + ", Room " + to_string(currentRoom));
            }
        } else {
            cout << "Usage: vault <floor> <room>" << endl;
        }
    }
    else if (cmd == "lift") {
        int targetF;
        if (ss >> targetF) {
            if (useLift(targetF)) {
                logEvent("Used lift to Floor " + to_string(currentFloor) + ", Room " + to_string(currentRoom));
            }
        } else {
            cout << "Usage: lift <target_floor>" << endl;
        }
    }
    else if (cmd == "pickup") {
        pickupRoomItem();
        logEvent("Attempted item pickup in Floor " + to_string(currentFloor) + ", Room " + to_string(currentRoom));
    } 
    else if (cmd == "unlock") {
        int targetF, targetR, passcode = -1;
        if (ss >> targetF >> targetR) {
            ss >> passcode; // this is optional passcode parameter
            if (unlockRoom(targetF, targetR, passcode)) {
                logEvent("Unlocked Floor " + to_string(targetF) + ", Room " + to_string(targetR));
            }
        } else {
            cout << "Usage: unlock <floor> <room> [optional_passcode]" << endl;
        }
    } 
    else if (cmd == "use") {
        activateRoomSwitch();
        logEvent("Used terminal/switch in Floor " + to_string(currentFloor) + ", Room " + to_string(currentRoom));
    } 
    else if (cmd == "map" || cmd == "look") {
        renderGameScreen();
    } 
    else if (cmd == "help") {
        displayHelpMenu();
    }
    else if (cmd == "save") {
        saveGameStateToFile("./out/savegame.txt");
    }
    else if (cmd == "load") {
        loadGameStateFromFile("./out/savegame.txt");
    }
    else if (cmd == "quit" || cmd == "exit") {
        isGameOver = true;
        logEvent("Player quit the simulation manually.");
        cout << "Exiting simulation..." << endl;
    } 
    else {
        cout << "Unknown command '" << cmd << "'. Type 'help' to see available commands." << endl;
    }
}

// this function runs the main simulation loop, handling user input and game state updates.
void runSimulation() {
    if (!initSimulation()) {
        return;
    }
    displayHelpMenu();
    renderGameScreen();
    string userInput;
    while (!isGameOver) {
        cout << "\n> Enter command: ";
        if (!getline(cin, userInput)) {
            break;
        }
        processCommand(userInput);
        if (!isGameOver) {
            renderStatusHud();
            displayCurrentRoomInfo();
        }
    }

    // win/loss condition and result.
    printDivider('=', 62);
    if (hasWon) {
        cout << " CONGRATULATIONS! You caught THE LAST TRAIN!" << endl;
    } else {
        cout << " GAME OVER! Better luck next time." << endl;
    }
    cout << " Final Score: " << score << endl;
    printDivider('=', 62);

    if (writeGameSummary("data/game_summary.txt")) {
        cout << "Session summary saved to data/game_summary.txt" << endl;
    }
}

