#ifndef SIMULATOR_H
#define SIMULATOR_H
#include <string>
using namespace std;

// here we use game functions to simulate the entire game
bool initSimulation();
void processCommand(const string& rawInput);
void runSimulation();

#endif