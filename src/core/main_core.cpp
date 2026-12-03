#include <iostream>
#include "../../include/simulator.h"
#include "../../include/util.h"
using namespace std;

// main program.
int main() {
    printDivider('=', 62);
    cout << "                 WELCOME TO THE LAST TRAIN                    " << endl;
    cout << "        Reach Floor 5, Room 4 Before Time Runs Out!           " << endl;
    printDivider('=', 62);
    runSimulation();
    return 0;
}

