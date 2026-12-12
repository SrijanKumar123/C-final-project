/**
 * SaveManager class handles saving (writing out), loading, and validating UFC Fight Simulator save files.
 * Static methods for Saving/Loading so no need for an INSTANCE of this class.
 */

#ifndef C_FINAL_PROJECT_SAVEMANAGER_H
#define C_FINAL_PROJECT_SAVEMANAGER_H

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "Fight.h"
#include "Fighter.h"

using namespace std;

class SaveManager {

public:
    SaveManager() = delete;  // DELETING default constructor since we only need the Static Methods here really
    static bool isValidFilePath(const string& filePath);
    static bool saveGame(const string& fileName, const vector<unique_ptr<Fighter>>& fighters,
        const vector<Fight>& fightHistory);
    static bool loadSaveFile(const string& fileName, vector<unique_ptr<Fighter>>& fighters,
        vector<Fight>& fightHistory);
    static string formatFilePath(const string& input);
    static string getAbsolutePath(const string& filePath);

private:
    // CONST vars
    static constexpr char DELIMITER = '|';
    static constexpr int MIN_STAT = 1;
    static constexpr int MAX_STAT = 100;
    static constexpr int MIN_FIGHTERS = 2;
    static constexpr int MIN_ROUND = 1;
    static constexpr int MAX_ROUND = 5;

    // Fighter row column Indices
    static constexpr int TYPE_INDEX = 0;
    static constexpr int NAME_INDEX = 1;
    static constexpr int STRIKING_INDEX = 2;
    static constexpr int GRAPPLING_INDEX = 3;
    static constexpr int DEFENSE_INDEX = 4;
    static constexpr int WINS_INDEX = 5;
    static constexpr int LOSSES_INDEX = 6;
    static constexpr int FIGHTER_FIELD_COUNT = 7;

    // Fight row column Indices
    static constexpr int F1_ID_INDEX = 0;
    static constexpr int F2_ID_INDEX = 1;
    static constexpr int ROUND_INDEX = 2;
    static constexpr int WINNER_ID_INDEX = 3;
    static constexpr int RESULT_INDEX = 4;
    static constexpr int FIGHT_FIELD_COUNT = 5;

    // OUTPUT keys
    inline static const string FIGHTERS_HEADER = "[FIGHTERS]";
    inline static const string HISTORY_HEADER = "[HISTORY]";
    inline static const string DEFAULT_EXTENSION = ".txt";
    inline static const string INVALID_FILENAME_CHARS = "<>:\"/\\|?*";

    // HELPERS
    static vector<string> splitLine(const string& line, char delimiter);
    static bool isValidStat(int stat);
    static bool isValidFighterId(int id, int fighterCount);
    static unique_ptr<Fighter> createFighter(const string& type, const string& name, int striking, int grappling,
                                                int defense, int wins, int losses);
    static bool parseStrictInt(const string& text, int& outValue);
    static bool parseFighterLine(const string& line, unique_ptr<Fighter>& outFighter); // unique_ptr to prevent Object Slicing with our polymorphism
    static bool parseFightLine(const string& line, int fighterCount, vector<Fight>& outHistory);
};

#endif //C_FINAL_PROJECT_SAVEMANAGER_H