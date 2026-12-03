#include <iostream>
#include <fstream>
#include <string>
#include "../../include/config.h"
#include "../../include/state.h"
#include "../../include/logger.h"
using namespace std;

const int maxLog = 100;
string eventLog[maxLog];
int logCount = 0;

// this function initializes the logging.
void initLogger() {
    logCount = 0;
    for (int i = 0; i < maxLog; i++) {
        eventLog[i] = "";
    }
}

// this function logs an event with a timestamp.
void logEvent(const string& message) {
    if (logCount < maxLog) {
        eventLog[logCount] = "[Turn " + to_string(logCount + 1) + "] " + message;
        logCount++;
    }
}

// this function writes the game summary to a file.
bool writeGameSummary(const string& filepath) {
    ofstream outFile(filepath);
    if (!outFile.is_open()) {
        cout << "Warning: Could not save game summary to " << filepath << endl;
        return false;
    }

    outFile << "==========================================" << endl;
    outFile << "       THE LAST TRAIN - GAME SUMMARY      " << endl;
    outFile << "==========================================" << endl;
    outFile << "Outcome       : " << (hasWon ? "ESCAPED (VICTORY)" : "STRANDED (GAME OVER)") << endl;
    outFile << "Final Location: Floor " << currentFloor << ", Room " << currentRoom << endl;
    outFile << "Final Score   : " << score << endl;
    outFile << "Energy Left   : " << energy << endl;
    outFile << "Time Left     : " << timeLeft << " mins" << endl;
    outFile << "------------------------------------------" << endl;
    outFile << "SESSION ACTION LOG:" << endl;

    if (logCount == 0) {
        outFile << "  No actions recorded." << endl;
    } else {
        for (int i = 0; i < logCount; i++) {
            outFile << "  " << eventLog[i] << endl;
        }
    }
    outFile << "==========================================" << endl;
    outFile.close();
    return true;
}

