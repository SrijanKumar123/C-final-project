/**
 * Tests for all Saving / Loading functionality. We wanted to test it with the mindset of a faulty I/O user.
 */

#include <iostream>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

#include "../Fight.h"
#include "../Fighter.h"
#include "../Grappler.h"
#include "../SaveManager.h"
#include "../Striker.h"

using namespace std;

// Helper to create a raw text file
void writeRawFile(const string& fileName, const string& content) {
    ofstream outFile(fileName);
    outFile << content;
}

// Helper to build a small baseline state for ROLLBACK TESTS
void populateBaselineState(vector<unique_ptr<Fighter>>& fighters, vector<Fight>& history) {
    fighters.clear();
    history.clear();
    fighters.push_back(make_unique<Striker>("Alex Pereira", 95, 90, 89, 2, 1));
    fighters.push_back(make_unique<Grappler>("Islam Makhachev", 85, 98, 95, 3, 0));
    history.push_back(Fight(0, 1, 3, 0, "KO"));
}

void testPathValidation() {
    assert(SaveManager::isValidFilePath("savegame.txt") == true);
    assert(SaveManager::isValidFilePath("C:\\temp\\savegame.txt") == true);
    assert(SaveManager::isValidFilePath("cmake-build-debug/t1.txt") == true);

    assert(SaveManager::isValidFilePath("bad?.txt") == false);
    assert(SaveManager::isValidFilePath("bad*name.txt") == false);
    assert(SaveManager::isValidFilePath("folder/") == false);
    assert(SaveManager::isValidFilePath("") == false);

    cout << "[PASS] testPathValidation" << endl;
}

void testSaveAndLoadRoundTrip() {
    const string testFile = "test_roundtrip.txt";

    vector<unique_ptr<Fighter>> savedFighters;
    savedFighters.push_back(make_unique<Striker>("Alex Pereira", 95, 90, 89, 2, 1));
    savedFighters.push_back(make_unique<Grappler>("Islam Makhachev", 85, 98, 95, 3, 0));
    savedFighters.push_back(make_unique<Fighter>("Jon Jones", 98, 95, 93, 1, 2));

    vector<Fight> savedHistory;
    savedHistory.push_back(Fight(0, 1, 3, 0, "KO"));
    savedHistory.push_back(Fight(1, 2, 5, 1, "Submission"));

    assert(SaveManager::saveGame(testFile, savedFighters, savedHistory) == true);

    vector<unique_ptr<Fighter>> loadedFighters;
    vector<Fight> loadedHistory;
    assert(SaveManager::loadSaveFile(testFile, loadedFighters, loadedHistory) == true);

    // Verify polymorphic types, stats, and records survived round-trip
    assert(loadedFighters.size() == 3);
    assert(loadedFighters[0]->getType() == "Striker");
    assert(loadedFighters[0]->getName() == "Alex Pereira");
    assert(loadedFighters[0]->getStriking() == 95);
    assert(loadedFighters[0]->getWins() == 2);
    assert(loadedFighters[0]->getLosses() == 1);

    assert(loadedFighters[1]->getType() == "Grappler");
    assert(loadedFighters[1]->getGrappling() == 98);

    assert(loadedFighters[2]->getType() == "Regular");
    assert(loadedFighters[2]->getName() == "Jon Jones");
    assert(loadedFighters[2]->getLosses() == 2);

    // Verify fight history survived round-trip
    assert(loadedHistory.size() == 2);
    assert(loadedHistory[0].getFighter1Id() == 0);
    assert(loadedHistory[0].getFighter2Id() == 1);
    assert(loadedHistory[0].getRound() == 3);
    assert(loadedHistory[0].getWinnerId() == 0);
    assert(loadedHistory[0].getResult() == "KO");

    assert(loadedHistory[1].getWinnerId() == 1);
    assert(loadedHistory[1].getResult() == "Submission");

    assert(loadedFighters != savedFighters);  // added to make sure loaded vector is not the same as original

    filesystem::remove(testFile);
    cout << "[PASS] testSaveAndLoadRoundTrip" << endl;
}

void testMissingFileKeepsState() {
    vector<unique_ptr<Fighter>> fighters;
    vector<Fight> history;
    populateBaselineState(fighters, history);

    assert(SaveManager::loadSaveFile("nonexistent_save_999.txt", fighters, history) == false);

    // Existing game state must remain untouched
    assert(fighters.size() == 2);
    assert(fighters[0]->getName() == "Alex Pereira");
    assert(history.size() == 1);

    cout << "[PASS] testMissingFileKeepsState" << endl;
}

void testCorruptedFighterDataRollback() {
    const string testFile = "test_bad_fighters.txt";
    vector<unique_ptr<Fighter>> fighters;
    vector<Fight> history;
    populateBaselineState(fighters, history);

    // Trailing invalid chars in integer stat ("95abc")
    writeRawFile(testFile,
        "[FIGHTERS]\n"
                    "Striker|Alex Pereira|95abc|90|89|0|0\n"
                    "Regular|Jon Jones|98|95|93|0|0\n"
                    "[HISTORY]\n");
    assert(SaveManager::loadSaveFile(testFile, fighters, history) == false);

    // Out-of-range stat (150 > 100)
    writeRawFile(testFile,
        "[FIGHTERS]\n"
        "Striker|Alex Pereira|150|90|89|0|0\n"
        "Regular|Jon Jones|98|95|93|0|0\n"
        "[HISTORY]\n");
    assert(SaveManager::loadSaveFile(testFile, fighters, history) == false);

    // Unknown fighter TYPE ("Boxer")  can't Parse
    writeRawFile(testFile,
        "[FIGHTERS]\n"
        "Boxer|Alex Pereira|95|90|89|0|0\n"
        "Regular|Jon Jones|98|95|93|0|0\n"
        "[HISTORY]\n");
    assert(SaveManager::loadSaveFile(testFile, fighters, history) == false);

    // Verify rollback preserved OG state across all failures
    assert(fighters.size() == 2);
    assert(fighters[0]->getName() == "Alex Pereira");
    assert(history.size() == 1);

    filesystem::remove(testFile);
    cout << "[PASS] testCorruptedFighterDataRollback" << endl;
}

void testCorruptedHistoryDataRollback() {
    const string testFile = "test_bad_history.txt";
    vector<unique_ptr<Fighter>> fighters;
    vector<Fight> history;
    populateBaselineState(fighters, history);

    // Out-of-bounds fighter ID (99)
    writeRawFile(testFile,
        "[FIGHTERS]\n"
        "Striker|Alex Pereira|95|90|89|1|0\n"
        "Regular|Jon Jones|98|95|93|0|1\n"
        "[HISTORY]\n"
        "0|99|2|0|KO\n");
    assert(SaveManager::loadSaveFile(testFile, fighters, history) == false);

    // Winner ID is not one of the two fighters in the matchup
    writeRawFile(testFile,
        "[FIGHTERS]\n"
        "Striker|Alex Pereira|95|90|89|1|0\n"
        "Regular|Jon Jones|98|95|93|0|1\n"
        "Grappler|Charles Oliveira|90|97|89|0|0\n"
        "[HISTORY]\n"
        "0|1|3|2|Decision\n");
    assert(SaveManager::loadSaveFile(testFile, fighters, history) == false);

    // Verify valid [FIGHTERS] rows were NOT committed when [HISTORY] failed
    assert(fighters.size() == 2);
    assert(fighters[1]->getName() == "Islam Makhachev");
    assert(history.size() == 1);

    filesystem::remove(testFile);
    cout << "[PASS] testCorruptedHistoryDataRollback" << endl;
}

int main() {
    testPathValidation();
    testSaveAndLoadRoundTrip();
    testMissingFileKeepsState();
    testCorruptedFighterDataRollback();
    testCorruptedHistoryDataRollback();

    cout << endl << "All SaveManager tests passed!" << endl;
    return 0;
}