/**
 * Game Manager class file to implement methods to run UFC game.
 * Josiah M
 */

#include <algorithm>
#include <iomanip>
#include <iostream>

#include "GameManager.h"
#include "FightSimulator.h"
#include "Grappler.h"
#include "SaveManager.h"
#include "Striker.h"

using namespace std;

/**
 * Create game instance to run UFC game and load preloaded Fighter roster!
 */
GameManager::GameManager() {
    loadDefaultRoster();
}

/**
 * Runs UFC Game menu loop until graceful exit through manager instance.
 */
void GameManager::run() {
    cout << "WELCOME to UFC Fight Simulator!" << endl;

    bool running = true;
    while (running) {
        int choice = getMenuChoice();
        running = handleMenuChoice(choice);
    }
}

/**
 * Loads Preset Fighter we designed into oru availabel roster!
 * Yes we are aware of the Magic Numbers here. We found it justified due to the mass amount of detail in the loaded
 * component for the game. This is a limitation that will hopefully be reworked in a FUTURE Addition
 * (hopefully CSV easy import/export functionality).
 */
void GameManager::loadDefaultRoster() {
    fighters_.clear();
    fighters_.push_back(make_unique<Striker>("Alex Pereira", 95, 90, 89));
    fighters_.push_back(make_unique<Fighter>("Jon Jones", 98, 95, 93));
    fighters_.push_back(make_unique<Fighter>("GSP", 95, 92, 94));
    fighters_.push_back(make_unique<Fighter>("Joshua Van", 95, 85, 80));
    fighters_.push_back(make_unique<Fighter>("Dustin Poirier", 94, 90, 92));
    fighters_.push_back(make_unique<Grappler>("Charles Oliveira", 90, 97, 89));
    fighters_.push_back(make_unique<Striker>("Ilia Topuria", 97, 95, 95));
    fighters_.push_back(make_unique<Grappler>("Islam Makhachev", 85, 98, 95));
}

/**
 * Universal method to get valid choice from user.
 * @param prompt Output word prompt
 * @param minVal min int
 * @param maxVal max int
 * @return VALID int chosen
 */
int GameManager::getValidNumber(const string& prompt, int minVal, int maxVal) {
    int value = 0;
    bool valid = false;

    while (!valid) {
        cout << prompt;

        string input;
        getline(cin, input);

        bool isDigits = !input.empty();
        for (char c : input) {
            if (c < '0' || c > '9') {
                isDigits = false;
            }
        }

        if (!isDigits) {
            cout << "Error: Please enter a valid number." << endl;
        } else {
            try {
                value = stoi(input);
                if (value < minVal || value > maxVal) {
                    cout << "Invalid choice. Please enter a number between "
                         << minVal << " and " << maxVal << "." << endl;
                } else {
                    valid = true;
                }
            } catch (const out_of_range&) {
                cout << "Invalid choice. Please enter a number between "
                     << minVal << " and " << maxVal << "." << endl;
            }
        }
    }

    return value;
}

/**
 * Uses Save Manager static helpers to get valid fromatted file path from user.
 * Otherwise will default to preset SAVE FILE .txt path we set.
 * @param action SAVE or LOAD
 * @return string of File path validated or empty string when invalid path.
 */
string GameManager::promptFilePath(const string& action) {
    string filePath;
    bool valid = false;

    while (!valid) {
        cout << "Enter filename or full path to " << action
             << " (press Enter for " << DEFAULT_SAVE_FILE << "): ";

        string input;
        getline(cin, input);

        string formatted = SaveManager::formatFilePath(input);
        if (formatted.empty()) {
            filePath = DEFAULT_SAVE_FILE;
            valid = true;
        } else if (!SaveManager::isValidFilePath(formatted)) {
            cout << "Invalid filename or path. Please include a valid file name." << endl;
        } else {
            filePath = formatted;
            valid = true;
        }
    }

    return filePath;
}

/**
 * Displays available fighters in nice table format.
 */
void GameManager::displayFighters() const {
    cout << endl << "===== AVAILABLE FIGHTERS =====" << endl;
    cout << left << setw(COL_INDEX_WIDTH) << "#"
         << setw(COL_NAME_WIDTH) << "Name"
         << setw(COL_TYPE_WIDTH) << "Type"
         << setw(COL_STAT_WIDTH) << "STR"
         << setw(COL_STAT_WIDTH) << "GRP"
         << setw(COL_STAT_WIDTH) << "DEF"
         << setw(COL_WIN_PCT_WIDTH) << "Win %"
         << "Record" << endl;
    cout << string(TABLE_DIVIDER_WIDTH, '-') << endl;

    for (int i = 0; i < static_cast<int>(fighters_.size()); i++) {
        const Fighter& f = *fighters_[i];
        cout << left << setw(COL_INDEX_WIDTH) << (i + 1)
             << setw(COL_NAME_WIDTH) << f.getName()
             << setw(COL_TYPE_WIDTH) << f.getType()
             << setw(COL_STAT_WIDTH) << f.getStriking()
             << setw(COL_STAT_WIDTH) << f.getGrappling()
             << setw(COL_STAT_WIDTH) << f.getDefense()
             << setw(COL_WIN_PCT_WIDTH) << fixed << setprecision(PERCENT_DECIMALS) << f.getWinPercentage()
             << f.getWins() << "-" << f.getLosses() << endl;
    }
    cout << endl;
}

/**
 * Displays fight history with Fighters, winner, result, and round!
 */
void GameManager::displayFightHistory() const {
    cout << endl << "===== FIGHT HISTORY =====" << endl;

    if (fightHistory_.empty()) {
        cout << "No fights have been simulated yet." << endl;
        return;
    }

    for (int i = 0; i < static_cast<int>(fightHistory_.size()); i++) {
        const Fight& fight = fightHistory_[i];

        string name1 = fighters_[fight.getFighter1Id()]->getName();
        string name2 = fighters_[fight.getFighter2Id()]->getName();
        string winnerName = fighters_[fight.getWinnerId()]->getName();

        cout << (i + 1) << ". " << name1 << " vs. " << name2
             << " | Winner: " << winnerName
             << " | Result: " << fight.getResult()
             << " | Round: " << fight.getRound() << endl;
    }
}

/**
 * Used by std::sort to order fighter rankings by Win-Loss records.
 * @param a Fighter ptr
 * @param b other Fighter ptr to compare
 * @return bool of comparisons below
 */
bool GameManager::compareByRecord(const Fighter* a, const Fighter* b) {
    if (a->getWins() != b->getWins()) {
        return a->getWins() > b->getWins();       // More wins ranks higher
    }
    if (a->getLosses() != b->getLosses()) {
        return a->getLosses() < b->getLosses();   // Fewer losses breaks ties
    }
    return a->getName() < b->getName();           // Alphabetical tie-breaker
}

/**
 * Display rankings of sorted Fighters by record^.
 */
void GameManager::displayRankings() const {
    // Sort raw pointers in a temporary list so original fighter IDs stay intact
    vector<const Fighter*> ranked;
    for (const unique_ptr<Fighter>& fighter : fighters_) {
        ranked.push_back(fighter.get());
    }

    sort(ranked.begin(), ranked.end(), compareByRecord); // std::sort using comperator above

    cout << endl << "===== FIGHTER RANKINGS =====" << endl;
    for (int i = 0; i < ranked.size(); i++) {
        const Fighter* f = ranked[i];
        cout << (i + 1) << ". " << left << setw(COL_NAME_WIDTH) << f->getName()
             << f->getWins() << "-" << f->getLosses()
             << " (" << fixed << setprecision(PERCENT_DECIMALS) << f->getWinPercentage() << "%)" << endl;
    }
}

/**
 * Select two different Fighters for simulation fight.
 * @return pair of int ID# of two fighters chosen (not the same)
 */
pair<int, int> GameManager::selectFighters() const {
    displayFighters();
    int rosterSize = fighters_.size();

    while (true) {
        int choice1 = getValidNumber("Select Fighter 1: ", 1, rosterSize);
        int choice2 = getValidNumber("Select Fighter 2: ", 1, rosterSize);

        if (choice1 == choice2) {
            cout << "You cannot select the same fighter twice. Try again." << endl;
            continue;
        }

        int id1 = choice1 - 1;
        int id2 = choice2 - 1;

        cout << endl << "Selected Matchup: " << fighters_[id1]->getName()
             << " vs. " << fighters_[id2]->getName() << endl;
        return {id1, id2};  // returns PAIR of
    }
}

/**
 * 3 or 5 rounds
 * @return int of rounds
 */
int GameManager::selectRounds() {
    while (true) {
        int rounds = getValidNumber("Select fight length (3 or 5 rounds): ",
                                    STANDARD_ROUNDS, TITLE_ROUNDS);
        if (rounds == STANDARD_ROUNDS || rounds == TITLE_ROUNDS) {
            return rounds;
        }
        cout << "Invalid choice. Fights must be either "
             << STANDARD_ROUNDS << " or " << TITLE_ROUNDS << " rounds." << endl;
    }
}

/**
 * Simulates fight via Fight Simulator between two fighters.
 */
void GameManager::runFight() {
    if (static_cast<int>(fighters_.size()) < MIN_FIGHTERS_TO_FIGHT) {
        cout << "Need at least " << MIN_FIGHTERS_TO_FIGHT
             << " fighters in the roster to start a fight." << endl;
        return;
    }

    pair<int, int> selected = selectFighters();
    int id1 = selected.first;
    int id2 = selected.second;
    int rounds = selectRounds();

    Fighter& firstFighter = *fighters_[id1];
    Fighter& secondFighter = *fighters_[id2];

    firstFighter.resetHealth();
    firstFighter.resetStamina();
    secondFighter.resetHealth();
    secondFighter.resetStamina();

    Fight currentFight(id1, id2);
    FightSimulator simulator(currentFight, firstFighter, secondFighter, rounds);
    simulator.simulateFight();

    int winnerId = currentFight.getWinnerId();
    bool fighter1Won = (winnerId == id1);
    firstFighter.updateRecord(fighter1Won);
    secondFighter.updateRecord(!fighter1Won);
    fightHistory_.push_back(currentFight);

    cout << endl << "Official Winner: " << fighters_[winnerId]->getName()
         << " (" << currentFight.getResult()
         << ", Round " << currentFight.getRound() << ")" << endl;
    cout << "Updated Records -> "
         << firstFighter.getName() << " (" << firstFighter.getWins() << "-" << firstFighter.getLosses() << ") | "
         << secondFighter.getName() << " (" << secondFighter.getWins() << "-" << secondFighter.getLosses() << ")" << endl;
}

/**
 * Save game out to file.
 */
void GameManager::handleSaveGame() const {
    string filePath = promptFilePath("save");
    if (SaveManager::saveGame(filePath, fighters_, fightHistory_)) {
        cout << "Game successfully saved to: " << SaveManager::getAbsolutePath(filePath) << endl;
    } else {
        cout << "Error: Could not save game to " << filePath << "." << endl;
    }
}
/**
 * Import saved game for .txt file.
 */
void GameManager::handleLoadGame() {
    string filePath = promptFilePath("load");
    if (SaveManager::loadSaveFile(filePath, fighters_, fightHistory_)) {
        cout << "Game successfully loaded from: " << SaveManager::getAbsolutePath(filePath) << endl;
    } else {
        cout << "Error: Could not load " << filePath << " (file missing or corrupted). Current data kept." << endl;
    }
}

/**
 * Get choice.
 * @return int of valid menu option
 */
int GameManager::getMenuChoice() {
    const string MENU = "===== UFC FIGHT SIMULATOR MENU =====\n"
                        "1. View Available Fighters\n"
                        "2. Start a New Fight\n"
                        "3. View Fight History\n"
                        "4. View Fighter Rankings\n"
                        "5. Save Game File\n"
                        "6. Load Game File\n"
                        "7. Exit";
    cout << endl << MENU << endl;

    return getValidNumber("Choose an option (1-7): ", MIN_MENU_OPTION, MAX_MENU_OPTION);
}

/**
 * Determines where to route user from loop!
 * @param choice int of user input
 * @return True to keep running menu loop, False when to STOP/QUIT game loop
 */
bool GameManager::handleMenuChoice(int choice) {
    switch (choice) {
        case 1:
            displayFighters();
            return true;
        case 2:
            runFight();
            return true;
        case 3:
            displayFightHistory();
            return true;
        case 4:
            displayRankings();
            return true;
        case 5:
            handleSaveGame();
            return true;
        case 6:
            handleLoadGame();
            return true;
        case 7:
            cout << "Exiting UFC Fight Simulator. Goodbye!" << endl;
            return false;
        default:
            cout << "Invalid option." << endl;
            return true;
    }
}