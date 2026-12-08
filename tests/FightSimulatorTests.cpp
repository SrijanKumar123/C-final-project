#include <cassert>
#include <iostream>

#include "../FightSimulator.h"
#include "../Fighter.h"

namespace {

constexpr int FIRST_FIGHTER_ID = 17;
constexpr int SECOND_FIGHTER_ID = 42;

class StrikeOnlyFighter : public Fighter {
public:
    explicit StrikeOnlyFighter(const std::string& name) : Fighter(name, 0, 0, 100) {}

    int getStrikeChance() const override {
        return 100;
    }
};

void testCalculateDamageClampsToMinimum() {
    Fighter first("First");
    Fighter second("Second");
    Fight fight(FIRST_FIGHTER_ID, SECOND_FIGHTER_ID);
    FightSimulator simulator(fight, first, second, 3);

    assert(simulator.calculateDamage(0, 100) == 1);
}

void testCalculateDamageStaysWithinVariance() {
    Fighter first("First");
    Fighter second("Second");
    Fight fight(FIRST_FIGHTER_ID, SECOND_FIGHTER_ID);
    FightSimulator simulator(fight, first, second, 3);

    // These stats give a base damage of 8, with up to 2 points of variance.
    for (int attempt = 0; attempt < 20; ++attempt) {
        const int damage = simulator.calculateDamage(100, 40);
        assert(damage >= 6 && damage <= 10);
    }
}

void testDetermineWinnerUsesRemainingHealth() {
    Fighter first("First");
    Fighter second("Second");
    Fight fight(FIRST_FIGHTER_ID, SECOND_FIGHTER_ID);
    FightSimulator simulator(fight, first, second, 3);

    second.takeDamage(10);
    assert(simulator.determineWinner() == FIRST_FIGHTER_ID);

    first.takeDamage(20);
    assert(simulator.determineWinner() == SECOND_FIGHTER_ID);
}

void testDetermineWinnerBreaksHealthTie() {
    Fighter first("First");
    Fighter second("Second");
    Fight fight(FIRST_FIGHTER_ID, SECOND_FIGHTER_ID);
    FightSimulator simulator(fight, first, second, 3);

    const int winnerId = simulator.determineWinner();
    assert(winnerId == FIRST_FIGHTER_ID || winnerId == SECOND_FIGHTER_ID);
}

void testSimulateRoundChargesStaminaForTenExchanges() {
    StrikeOnlyFighter first("First");
    StrikeOnlyFighter second("Second");
    Fight fight(FIRST_FIGHTER_ID, SECOND_FIGHTER_ID);
    FightSimulator simulator(fight, first, second, 3);
    const int startingStamina = first.getStamina() + second.getStamina();

    simulator.simulateRound();

    assert(first.getStamina() + second.getStamina() == startingStamina - 10 * 5);
    assert(fight.getWinnerId() == -1);
    assert(fight.getRound() == 1);
}

void testSimulateFightRecordsDecisionAtRoundLimit() {
    constexpr int MAX_ROUNDS = 3;
    StrikeOnlyFighter first("First");
    StrikeOnlyFighter second("Second");
    Fight fight(FIRST_FIGHTER_ID, SECOND_FIGHTER_ID);
    FightSimulator simulator(fight, first, second, MAX_ROUNDS);

    // At one damage per hit, 30 exchanges cannot erase this health lead.
    second.takeDamage(40);
    simulator.simulateFight();

    assert(fight.getRound() == MAX_ROUNDS);
    assert(fight.getWinnerId() == FIRST_FIGHTER_ID);
    assert(fight.getResult() == "Decision");
}

void testSimulateFightPreservesExistingResult() {
    Fighter first("First");
    Fighter second("Second");
    Fight fight(FIRST_FIGHTER_ID, SECOND_FIGHTER_ID, 2, SECOND_FIGHTER_ID, "Submission");
    FightSimulator simulator(fight, first, second, 3);

    simulator.simulateFight();

    assert(fight.getRound() == 2);
    assert(fight.getWinnerId() == SECOND_FIGHTER_ID);
    assert(fight.getResult() == "Submission");
    assert(first.getStamina() == 100);
    assert(second.getStamina() == 100);
}

}  // namespace

int main() {
    testCalculateDamageClampsToMinimum();
    testCalculateDamageStaysWithinVariance();
    testDetermineWinnerUsesRemainingHealth();
    testDetermineWinnerBreaksHealthTie();
    testSimulateRoundChargesStaminaForTenExchanges();
    testSimulateFightRecordsDecisionAtRoundLimit();
    testSimulateFightPreservesExistingResult();
    std::cout << "All FightSimulator tests passed\n";
    return 0;
}
