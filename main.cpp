/**
 * C++ Final Project
 * MAIN Driver class for UFC Fighter Simulation Game
 * Josiah M., Srijan K., Ben R.
 */

#include <cstdlib>
#include <ctime>

#include "GameManager.h"
using namespace std;

int main() {
    srand(static_cast<unsigned>(time(nullptr)));  // allow for RANDOM SIMULATION each time

    // Creates Game Manager to run the game.
    GameManager UFC_GAME = GameManager();
    UFC_GAME.run();  // STARTS MENU Loop for game to run

    return 0;
}