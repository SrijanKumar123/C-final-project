//
// Created by kumars on 11/26/2026.
//

#include <iostream>
using namespace std;
#include <cassert>
#include "../Fighter.h"
#include "../Striker.h"
#include "../Grappler.h"

void testConstructor() {
    Grappler grappler{"Islam Makhachev", 85, 98, 95};
    assert(grappler.getName() == "Islam Makhachev");
    assert(grappler.getStriking() == 85);
    assert(grappler.getGrappling() == 98);
    assert(grappler.getDefense() == 95);
    assert(grappler.getHealth() == 100);
    assert(grappler.getType() == "Grappler");
    assert(grappler.getStamina() == 100);
    assert(grappler.getWins() == 0);
    assert(grappler.getLosses() == 0);
}

void testSpecialStrike() {
    Grappler grappler{"Islam Makhachev", 85, 98, 95};
    Grappler opponent{"Jon Jones", 98, 95, 93};
    grappler.grapplingStrike(opponent);
    assert(opponent.getHealth() == 75);
}

void testSpecialStamina() {
    Grappler grappler{"Islam Makhachev", 85, 98, 95};
    Grappler opponent{"Jon Jones", 98, 95, 93};
    grappler.grapplingStrike(opponent);
    assert(grappler.getStamina() == 85);
}

void testInsufficientStamina() {
    Grappler grappler{"Islam Makhachev", 85, 98, 95};
    Grappler opponent{"Jon Jones", 98, 95, 93};
    grappler.useStamina(90);
    grappler.grapplingStrike(opponent);
    assert(grappler.getStamina() == 10);
    assert(opponent.getHealth() == 100);
}

void testExactStamina() {
    Grappler grappler{"Islam Makhachev", 85, 98, 95};
    Grappler opponent{"Jon Jones", 98, 95, 93};
    grappler.useStamina(85);
    grappler.grapplingStrike(opponent);
    assert(grappler.getStamina() == 0);
    assert(opponent.getHealth() == 75);
}

void testType() {
    Grappler grappler{"Islam Makhachev", 85, 98, 95};
    assert(grappler.getType() == "Grappler");
}

int main() {
    testConstructor();
    testSpecialStamina();
    testSpecialStrike();
    testInsufficientStamina();
    testExactStamina();
    testType();
    cout << "All tests passed" << endl;
    return 0;
}