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
    Striker striker{"Alex Pereira",95,90,89};
    assert(striker.getName() == "Alex Pereira");
    assert(striker.getStriking() == 95);
    assert(striker.getGrappling() == 90);
    assert(striker.getDefense() == 89);
    assert(striker.getHealth() == 100);
    assert(striker.getType() == "Striker");
    assert(striker.getStamina() == 100);
    assert(striker.getWins() == 0);
    assert(striker.getLosses() == 0);
}

void testSpecialStrike() {
    Striker striker{"Alex Pereira",95,90,89};
    Striker opponent{"Jon Jones", 98, 95, 93};
    striker.specialStrike(opponent);
    assert(opponent.getHealth() == 75);
}

void testSpecialStamina() {
    Striker striker{"Alex Pereira",95,90,89};
    Striker opponent{"Jon Jones", 98, 95, 93};
    striker.specialStrike(opponent);
    assert(striker.getStamina() == 85);
}

void testInsufficientStamina() {
    Striker striker{"Alex Pereira",95,90,89};
    Striker opponent{"Jon Jones", 98, 95, 93};
    striker.useStamina(90);
    striker.specialStrike(opponent);
    assert(striker.getStamina() == 10);
    assert(opponent.getHealth() == 100);
}

void testExactStamina() {
    Striker striker{"Alex Pereira",95,90,89};
    Striker opponent{"Jon Jones", 98, 95, 93};
    striker.useStamina(85);
    striker.specialStrike(opponent);
    assert(striker.getStamina() == 0);
    assert(opponent.getHealth() == 75);
}

void testType() {
    Striker striker("Alex Pereira", 95, 90, 89);
    assert(striker.getType() == "Striker");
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