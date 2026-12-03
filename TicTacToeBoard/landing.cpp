#include "landing.h"
#include "statistics.h"
#include "Board.h"
#include <iostream>
#include <limits>
using namespace std;

// read an int, loop until user gives real number
static int readInt(const string& prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
// eat leftover newline so next read is clean
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
// bad input: clear state, drop the junk line, try again
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Not a number, try again." << endl;
    }
}

void landing::main_menu() {
    Board game;
    Statistics stats;

    while (true) {
        cout << "1. Play the game\n2. Statistics\n3. Exit" << endl;
        int user_choice = readInt("Your choice: ");

        if (user_choice == 1) {
            game.game();
// after the game ends, come back to the menu
        }
        else if (user_choice == 2) {
            stats.statistics_menu();
// after stats, come back to the menu
        }
        else if (user_choice == 3) {
            return;
        }
        else {
            cout << "You write wrong number! Choose between 1, 2 or 3" << endl;
        }
    }
}