//
// Created by kumars on 11/25/2026.
//


#include <iostream>
using namespace std;
#include <cassert>
#include "../Fighter.h"
#include "../Striker.h"
#include "../Grappler.h"

void testConstructor() {
    Fighter fighter("Alex Pereira", 95, 90, 89);
    assert(fighter.getName() == "Alex Pereira");
    assert(fighter.getStriking() == 95);
    assert(fighter.getGrappling() == 90);
    assert(fighter.getDefense() == 89);
    assert(fighter.getHealth() == 100);
    assert(fighter.getStamina() == 100);
    assert(fighter.getWins() == 0);
    assert(fighter.getLosses() == 0);
    cout << "Constructor test passed!" << endl;
}

void testTakeDamage() {
    Fighter fighter("Alex Pereira", 95, 90, 89);
    fighter.takeDamage(25);
    assert(fighter.getHealth() == 75);
}

void testExcessiveDamage() {
    Fighter fighter("Alex Pereira", 95, 90, 89);
    fighter.takeDamage(150);
    assert(fighter.getHealth() == 0);
}

void testRecoverStamina() {
    Fighter fighter("Alex Pereira", 95, 90, 89);
    fighter.useStamina(25);
    fighter.recoverStamina(10);
    assert(fighter.getStamina() == 85);
}

void testMaximumStamina() {
    Fighter fighter("Alex Pereira", 95, 90, 89);
    fighter.useStamina(5);
    fighter.recoverStamina(20);
    assert(fighter.getStamina() == 100);
}

void testResetHealth() {
    Fighter fighter("Alex Pereira", 95, 90, 89);
    fighter.takeDamage(30);
    fighter.resetHealth();
    assert(fighter.getHealth() == 100);
}

void testResetStamina() {
    Fighter fighter("Alex Pereira", 95, 90, 89);
    fighter.useStamina(30);
    fighter.resetStamina();
    assert(fighter.getStamina() == 100);
}

void testKnockout() {
    Fighter fighter("Alex Pereira", 95, 90, 89);
    assert(fighter.knockedOut() == false);
    fighter.takeDamage(100);
    assert(fighter.knockedOut() == true);
}

void testExhaustion() {
    Fighter fighter("Alex Pereira", 95, 90, 89);
    assert(fighter.isExhausted() == false);
    fighter.useStamina(100);
    assert(fighter.isExhausted() == true);
}

void testUpdateWins() {
    Fighter fighter("Alex Pereira", 95, 90, 89);
    fighter.updateRecord(true);
    assert(fighter.getWins() == 1);
    assert(fighter.getLosses() == 0);
}

void testUpdateLosses() {
    Fighter fighter("Alex Pereira", 95, 90, 89);
    fighter.updateRecord(false);
    assert(fighter.getWins() == 0);
    assert(fighter.getLosses() == 1);
}

void testType() {
    Fighter fighter("Alex Pereira", 95, 90, 89);
    assert(fighter.getType() == "Regular");
}

void testWinPercentage() {
    Fighter fighter("Alex Pereira", 95, 90, 89);
    assert(fighter.getWinPercentage() == 0.0);
    fighter.updateRecord(true);
    fighter.updateRecord(true);
    fighter.updateRecord(true);
    fighter.updateRecord(false);
    assert(fighter.getWinPercentage() == 75.0);
}

int main() {
    testConstructor();
    testTakeDamage();
    testExcessiveDamage();
    testRecoverStamina();
    testMaximumStamina();
    testResetHealth();
    testResetStamina();
    testKnockout();
    testExhaustion();
    testUpdateWins();
    testUpdateLosses();
    testType();
    testWinPercentage();
    cout << "All tests passed!" << endl;
    return 0;
}