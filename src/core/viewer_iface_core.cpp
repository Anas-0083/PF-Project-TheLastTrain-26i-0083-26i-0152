#include <iostream>
#include <iomanip>
#include <string>
#include "../../include/config.h"
#include "../../include/state.h"
#include "../../include/level.h"
#include "../../include/util.h"
#include "../../include/viewer_iface.h"
using namespace std;

extern bool roomHasItem[6][5];
extern bool roomLocked[6][5];
extern string roomDescription[6][5];

// this function displays the HUD with energy, time, score, and inventory.
void renderStatusHud() {
    printDivider('=', 62);
    cout << " THE LAST TRAIN  |  Energy: " << setw(3) << energy
         << "  |  Time: " << setw(2) << timeLeft << "m"
         << "  |  Score: " << setw(3) << score << endl;
    printDivider('-', 62);
    cout << " Inventory IDs: ";
    bool anyItem = false;
    for (int i = 0; i < 10; i++) {
        if (inventory[i]) {
            cout << "[#" << i << "] ";
            anyItem = true;
        }
    }
    if (!anyItem) {
        cout << "(Empty)";
    }
    cout << endl;
    printDivider('=', 62);
}

// this function displays a map of the game area.
void displayAsciiMap() {
    cout << "\n [ BUILDING MAP ]  (@ = You, [X] = Locked, * = Item, [T] = Train)\n" << endl;
    for (int f = 5; f >= 1; f--) {
        cout << " Floor " << f << " |";
        for (int r = 1; r <= 4; r++) {
            string marker = " ";
            if (f == currentFloor && r == currentRoom) {
                marker = "  @  ";
            } else if (f == 5 && r == 4) {
                marker = " [T] ";
            } else if (roomLocked[f][r]) {
                marker = " [X] ";
            } else if (roomHasItem[f][r]) {
                marker = "  *  ";
            } else {
                marker = "  .  ";
            }
            cout << " R" << r << ":" << marker << "|";
        }
        cout << endl;
    }
    cout << endl;
}

// this function displays help menu when you type "help" command.
void displayHelpMenu() {
    printDivider('-', 62);
    cout << " COMMANDS:" << endl;
    cout << "   left / right       - Move to adjacent room on current floor" << endl;
    cout << "   up / down          - Take stairs/lift between floors" << endl;
    cout << "   vault <floor> <rm> - Vault across to target room (15 Energy)" << endl;
    cout << "   lift <floor>       - Use lift to target floor (15 Energy)" << endl;
    cout << "   pickup             - Collect item in current room" << endl;
    cout << "   unlock <f> <r> [c] - Unlock room (optional 3-digit passcode)" << endl;
    cout << "   use                - Activate switch/terminal or board train" << endl;
    cout << "   map                - View building map & current room info" << endl;
    cout << "   help               - Show this help menu" << endl;
    cout << "   save               - Save current game state to file" << endl;
    cout << "   load               - Load game state from file" << endl;
    cout << "   quit               - Exit game and save summary" << endl;
    printDivider('-', 62);
}



// this function renders the entire game screen including HUD, map, and room info.
void renderGameScreen() {
    renderStatusHud();
    displayAsciiMap();
    displayCurrentRoomInfo();
}
