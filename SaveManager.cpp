

#include "SaveManager.h"

#include <fstream>
#include <iostream>

#include "Grappler.h"
#include "Striker.h"

bool SaveManager::isValidFilePath(const string& filePath) {
    string fileName = filesystem::path(filePath).filename().string();
    if (fileName.empty()) {
        return false;
    }
    return fileName.find_first_of(INVALID_FILENAME_CHARS) == string::npos;
}

bool SaveManager::saveGame(const string& fileName, const vector<unique_ptr<Fighter>>& fighters,
                            const vector<Fight>& fightHistory) {

    ofstream outFile(fileName);
    if (!outFile.is_open()) {
        return false;
    }

    outFile << FIGHTERS_HEADER << '\n';
    for (const unique_ptr<Fighter>& f : fighters) {
        outFile << f->toSaveString() << '\n';   // via unique_ptr for Virtual Method
    }

    outFile << HISTORY_HEADER << '\n';
    for (const Fight& fight : fightHistory) {
        outFile << fight.toSaveString() << '\n';
    }

    return outFile.good();
}

// HELPER METHODS
vector<string> SaveManager::splitLine(const string& line, char delimiter) {
    vector<string> fields;
    int start = 0;
    int pos = line.find(delimiter);

    while (pos != string::npos) {
        fields.push_back(line.substr(start, pos - start));  // add each Attribute to vector as parsed in
        start = pos + 1;
        pos = line.find(delimiter, start);  // jumps to next DELIMITER
    }

    fields.push_back(line.substr(start));
    return fields;
}

bool SaveManager::parseStrictInt(const string& text, int& outValue) {
    if (text.empty()) {
        return false;
    }

    for (char c : text) {
        if (c < '0' || c > '9') {
            return false; // Rejects letters, spaces, negatives, and "95abc"
        }
    }

    try {
        outValue = stoi(text);
        return true;
    } catch (const out_of_range&) {
        return false;       // Rejects huge numbers
    }
}

bool SaveManager::isValidStat(int stat) {
    return stat >= MIN_STAT && stat <= MAX_STAT;
}

bool SaveManager::isValidFighterId(int id, int fighterCount) {
    return id >= 0 && id < fighterCount;
}

// recreate the Right object from save
unique_ptr<Fighter> SaveManager::createFighter(const string& type, const string& name, int striking, int grappling,
                                                int defense, int wins, int losses) {
    if (type == "Striker") {
        return make_unique<Striker>(name, striking, grappling, defense, wins, losses);
    }
    if (type == "Grappler") {
        return make_unique<Grappler>(name, striking, grappling, defense, wins, losses);
    }
    if (type == "Regular") {
        return make_unique<Fighter>(name, striking, grappling, defense, wins, losses);
    }

    return nullptr;
}

bool SaveManager::parseFighterLine(const string& line, unique_ptr<Fighter>& outFighter) {
    vector<string> fields = splitLine(line, DELIMITER);
    if (fields.size() != FIGHTER_FIELD_COUNT || fields[NAME_INDEX].empty()) {
        return false;
    }

    int striking = 0;
    int grappling = 0;
    int defense = 0;
    int wins = 0;
    int losses = 0;

    if (!parseStrictInt(fields[STRIKING_INDEX], striking) ||
            !parseStrictInt(fields[GRAPPLING_INDEX], grappling) ||
            !parseStrictInt(fields[DEFENSE_INDEX], defense) ||
            !parseStrictInt(fields[WINS_INDEX], wins) ||
            !parseStrictInt(fields[LOSSES_INDEX], losses)) {
        return false;
    }

    if (!isValidStat(striking) || !isValidStat(grappling) || !isValidStat(defense)) {
        return false;
    }

    if (wins < 0 || losses < 0) {
        return false;
    }

    outFighter = createFighter(fields[TYPE_INDEX], fields[NAME_INDEX],
                               striking, grappling, defense, wins, losses);
    return outFighter != nullptr;
}

bool SaveManager::parseFightLine(const string& line, int fighterCount, vector<Fight>& outHistory) {
    vector<string> fields = splitLine(line, DELIMITER);
    if (fields.size() != FIGHT_FIELD_COUNT || fields[RESULT_INDEX].empty()) {
        return false;
    }

    int f1Id = 0;
    int f2Id = 0;
    int round = 0;
    int winnerId = 0;

    if (!parseStrictInt(fields[F1_ID_INDEX], f1Id) ||
        !parseStrictInt(fields[F2_ID_INDEX], f2Id) ||
        !parseStrictInt(fields[ROUND_INDEX], round) ||
        !parseStrictInt(fields[WINNER_ID_INDEX], winnerId)) {
        return false;
    }

    if (!isValidFighterId(f1Id, fighterCount) ||
        !isValidFighterId(f2Id, fighterCount) ||
        f1Id == f2Id) {
        return false;
    }

    if (winnerId != f1Id && winnerId != f2Id) {
        return false;
    }

    if (round < MIN_ROUND || round > MAX_ROUND) {
        return false;
    }

    outHistory.push_back(Fight(f1Id, f2Id, round, winnerId, fields[RESULT_INDEX]));
    return true;
}

bool SaveManager::loadSaveFile(const string& fileName, vector<unique_ptr<Fighter>>& fighters,
                                vector<Fight>& fightHistory) {

    ifstream inFile(fileName);
    if (!inFile.is_open()) {
        cout << "Could not open file: " << filesystem::absolute(fileName).string() << endl;
        return false;
    }

    vector<unique_ptr<Fighter>> tempFighters;
    vector<Fight> tempHistory;

    string section;
    bool sawFighters = false;
    bool sawHistory = false;
    string line;
    int lineNum = 0;

    while (getline(inFile, line)) {
        lineNum++;
        if (!line.empty() ) {
            if (line.back() == '\r') {
                line.pop_back(); // remove bad char at end
            }


            if (line == FIGHTERS_HEADER) {
                section = FIGHTERS_HEADER;
                sawFighters = true;
            } else if (line == HISTORY_HEADER) {
                section = HISTORY_HEADER;
                sawHistory = true;

            } else if (section == FIGHTERS_HEADER) {
                unique_ptr<Fighter> fighter;
                if (!parseFighterLine(line, fighter)) {
                    cout << "Invalid fighter data on line " << lineNum << "." << endl;
                    return false;
                }
                tempFighters.push_back(move(fighter));

            } else if (section == HISTORY_HEADER) {
                if (!parseFightLine(line, tempFighters.size(), tempHistory)) {
                    cout << "Invalid fight history data on line " << lineNum << "." << endl;
                    return false;
                }

            } else {
                cout << "Unexpected text on line " << lineNum << "." << endl;
                return false;
            }
        }
    }

    if (!sawFighters || !sawHistory || tempFighters.size() < MIN_FIGHTERS) {
        cout << "Save file is incomplete or has fewer than " << MIN_FIGHTERS << " fighters." << endl;
        return false;
    }

    // Reassign to these memory of fully parsed in Fighters and History vectors
    fighters = std::move(tempFighters);
    fightHistory = std::move(tempHistory);  // I had to add the std:: prefixes here since warning for #Algo confliction
    return true;
}

string SaveManager::formatFilePath(const string& input) {
    int start = 0;
    int end = input.length() - 1;

    while (start <= end && (input[start] == ' ' || input[start] == '\t')) {
        start++;
    }
    while (end >= start && (input[end] == ' ' || input[end] == '\t')) {
        end--;
    }

    if (start > end) {
        return "";
    }

    string trimmed = input.substr(start, end - start + 1);

    // Strip surrounding quotes if pasted
    if (trimmed.length() >= 2 && trimmed.front() == '"' && trimmed.back() == '"') {
        trimmed = trimmed.substr(1, trimmed.length() - 2);
    }

    if (trimmed.empty()) {
        return "";
    }

    filesystem::path targetPath(trimmed);
    if (!targetPath.filename().empty() && !targetPath.has_extension()) {
        targetPath += DEFAULT_EXTENSION;
    }

    return targetPath.string();
}

string SaveManager::getAbsolutePath(const string& filePath) {
    return filesystem::absolute(filePath).string();
}