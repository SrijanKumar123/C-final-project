
#include "FightSimulator.h"
#include <cstdlib>
#include <iostream>
#include "Fight.h"

using namespace std;

// Constructor
FightSimulator::FightSimulator(Fight& fight, Fighter& fighter1, Fighter& fighter2, int maxRounds)
        : fight_(fight), fighters_{&fighter1, &fighter2}, maxRounds_(maxRounds) {}

// Generate a random number
int FightSimulator::randomNumber(int lowest, int highest) {
    return lowest + rand() % (highest - lowest + 1);
}

// Calculate damage from a strike
int FightSimulator::calculateDamage(int striking, int defense) {
    int damage = striking / STRIKING_DIVISOR - defense / DEFENSE_DIVISOR
                            + randomNumber(-DAMAGE_VARIANCE, DAMAGE_VARIANCE);

    if (damage < MIN_DAMAGE) {
        damage = MIN_DAMAGE;
    }

    return damage;
}


void FightSimulator::simulateRound() {
    // Each round has 10 exchanges
    for (int exchange = 1; exchange <= EXCHANGES_PER_ROUND && fight_.getWinnerId() == NO_WINNER; exchange++) {
        // Randomly choose who attacks
        int attackerIndex = randomNumber(0, 1);
        int defenderIndex = 1 - attackerIndex;

        Fighter& attacker = *fighters_[attackerIndex];
        Fighter& defender = *fighters_[defenderIndex];

        // Get the attackers ID
        int attackerId = fight_.getFighter1Id();
        if (attackerIndex == 1) {
            attackerId = fight_.getFighter2Id();
        }

        // Attacking costs 5 stamina
        attacker.useStamina(ATTACK_STAMINA_COST);

        // Fighting style determines how often the attacker strikes.
        // Polymorphic getStrikeChance() determines striking vs. grappling tendency
        if (randomNumber(PERCENT_MIN, PERCENT_MAX) <= attacker.getStrikeChance()) {

            // Calculate chance of landing the strike
            int hitChance = BASE_HIT_CHANCE
                          + (attacker.getStriking() - defender.getDefense()) / HIT_STAT_DIVISOR;

            // Low stamina makes striking harder
            if (attacker.getStamina() < LOW_STAMINA_THRESHOLD) {
                hitChance -= LOW_STAMINA_HIT_PENALTY;
            }

            // Keep hit chance between 10% and 90%
            if (hitChance < MIN_HIT_CHANCE) {
                hitChance = MIN_HIT_CHANCE;
            }
            if (hitChance > MAX_HIT_CHANCE) {
                hitChance = MAX_HIT_CHANCE;
            }

            // Determine whether the strike lands
            if (randomNumber(PERCENT_MIN, PERCENT_MAX) <= hitChance) {
                int damage = calculateDamage(attacker.getStriking(), defender.getDefense());
                defender.takeDamage(damage);

                cout << attacker.getName() << " hits for " << damage << " damage." << endl;

                // Check for Knockout
                if (defender.knockedOut()) {
                    fight_.setResult(attackerId, "KO");
                }
            } else {
                cout << attacker.getName() << " misses." << endl;
            }

        } else {
            // Grappling / submission attempt
            int submissionChance = BASE_SUBMISSION_CHANCE
                                 + (attacker.getGrappling() - defender.getDefense()) / SUBMISSION_STAT_DIVISOR;

            // Low stamina reduces submission chance
            if (attacker.getStamina() < LOW_STAMINA_THRESHOLD) {
                submissionChance /= 2;
            }

            // between 1 and 30%
            if (submissionChance < MIN_SUBMISSION_CHANCE) {
                submissionChance = MIN_SUBMISSION_CHANCE;
            }
            if (submissionChance > MAX_SUBMISSION_CHANCE) {
                submissionChance = MAX_SUBMISSION_CHANCE;
            }

            // Determine whether submission succeeds
            if (randomNumber(PERCENT_MIN, PERCENT_MAX) <= submissionChance) {
                cout << attacker.getName() << " lands a submission!" << endl;
                fight_.setResult(attackerId, "Submission");
            } else {
                cout << attacker.getName() << " fails a submission." << endl;
            }
        }
    }
}


int FightSimulator::determineWinner() {
    // Fighter 1 wins if they have more health
    if (fighters_[0]->getHealth() > fighters_[1]->getHealth()) {
        return fight_.getFighter1Id();
    }

    // Fighter 2 wins if they have more health
    if (fighters_[1]->getHealth() > fighters_[0]->getHealth()) {
        return fight_.getFighter2Id();
    }

    // If tied, randomly pick a winner
    if (randomNumber(0, 1) == 0) {
        return fight_.getFighter1Id();
    }

    return fight_.getFighter2Id();
}


// Simulate the entire fight
void FightSimulator::simulateFight() {
    cout << "FIGHT START!" << endl;

    // Run each round
    for (int round = 1; round <= maxRounds_ && fight_.getWinnerId() == NO_WINNER; round++) {
        cout << endl << "ROUND " << fight_.getRound() << endl;
        simulateRound();

        if (fight_.getWinnerId() == NO_WINNER && round < maxRounds_) {
            fight_.nextRound();  // advance
        }
    }

    // If nobody finished the fight, go to a decision
    if (fight_.getWinnerId() == NO_WINNER) {
        int winner = determineWinner();
        fight_.setResult(winner, "Decision");
    }

    cout << endl << "FIGHT OVER!" << endl;
}