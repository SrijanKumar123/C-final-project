
#ifndef FIGHT_SIMULATOR_H
#define FIGHT_SIMULATOR_H

#include <string>

#include "Fight.h"
#include "Fighter.h"

class FightSimulator {
private:
    static constexpr int EXCHANGES_PER_ROUND = 10;
    static constexpr int ATTACK_STAMINA_COST = 5;
    static constexpr int LOW_STAMINA_THRESHOLD = 25;

    static constexpr int BASE_HIT_CHANCE = 50;
    static constexpr int LOW_STAMINA_HIT_PENALTY = 20;
    static constexpr int MIN_HIT_CHANCE = 10;
    static constexpr int MAX_HIT_CHANCE = 90;

    static constexpr int BASE_SUBMISSION_CHANCE = 5;
    static constexpr int MIN_SUBMISSION_CHANCE = 1;
    static constexpr int MAX_SUBMISSION_CHANCE = 30;

    static constexpr int MIN_DAMAGE = 1;
    static constexpr int DAMAGE_VARIANCE = 2;
    static constexpr int STRIKING_DIVISOR = 10;
    static constexpr int DEFENSE_DIVISOR = 20;
    static constexpr int HIT_STAT_DIVISOR = 2;
    static constexpr int SUBMISSION_STAT_DIVISOR = 4;

    static constexpr int PERCENT_MIN = 1;
    static constexpr int PERCENT_MAX = 100;
    static constexpr int NO_WINNER = -1;

    Fight& fight_;
    Fighter* fighters_[2];
    int maxRounds_;

    int randomNumber(int lowest, int highest);

public:
    FightSimulator(Fight& fight, Fighter& fighter1, Fighter& fighter2, int maxRounds);

    void simulateFight();
    void simulateRound();
    int calculateDamage(int striking, int defense);
    int determineWinner();
};

#endif