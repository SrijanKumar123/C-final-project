/**
 * Game Manager header class file to indicate methods to run UFC game from MAIN.
 * Josiah M
 */

#ifndef C_FINAL_PROJECT_GAMEMANAGER_H
#define C_FINAL_PROJECT_GAMEMANAGER_H
#include <memory>
#include <vector>

#include "Fight.h"
#include "Fighter.h"

class GameManager {
private:
    // CONSTANTS replacing magic nums
    static constexpr int MIN_MENU_OPTION = 1;
    static constexpr int MAX_MENU_OPTION = 7;
    static constexpr int MIN_FIGHTERS_TO_FIGHT = 2;
    static constexpr int STANDARD_ROUNDS = 3;
    static constexpr int TITLE_ROUNDS = 5;

    static constexpr int COL_INDEX_WIDTH = 4;
    static constexpr int COL_NAME_WIDTH = 20;
    static constexpr int COL_TYPE_WIDTH = 12;
    static constexpr int COL_STAT_WIDTH = 6;
    static constexpr int COL_WIN_PCT_WIDTH = 12;
    static constexpr int TABLE_DIVIDER_WIDTH = 75;
    static constexpr int PERCENT_DECIMALS = 2;

    inline static const string DEFAULT_SAVE_FILE = "savegame.txt";

    vector<unique_ptr<Fighter>> fighters_;   // unique ptr for POLYMORPHISM
    vector<Fight> fightHistory_;

    // Helpers
    void loadDefaultRoster();
    static int getValidNumber(const string& prompt, int minVal, int maxVal);
    static string promptFilePath(const string& action);

    // Display & ranking helpers
    void displayFighters() const;
    void displayFightHistory() const;
    void displayRankings() const;
    static bool compareByRecord(const Fighter* a, const Fighter* b);

    // Fight execution helpers
    pair<int, int> selectFighters() const;
    static int selectRounds();
    void runFight();

    // Save/load & menu routing
    void handleSaveGame() const;
    void handleLoadGame();
    static int getMenuChoice();
    bool handleMenuChoice(int choice);

public:
    GameManager();  // create running instance
    void run(); // runs game
};

#endif //C_FINAL_PROJECT_GAMEMANAGER_H