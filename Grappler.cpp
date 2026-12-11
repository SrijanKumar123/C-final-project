//
// Created by kumars on 11/13/2026.
//

#include <iostream>
#include "Grappler.h"
using namespace std;

// Initialize inherited fighter statistics and special attack damage.
Grappler::Grappler(const std::string& name, int striking, int grappling, int defense, int wins, int losses)
    : Fighter{name, striking, grappling, defense, wins, losses},
      grapplingDamage{25}  {}

void Grappler::grapplingStrike(Fighter &opponent) {
    // Require enough stamina before consuming it and damaging the opponent.
    if (getStamina() >= 15) {
        useStamina(15);
        opponent.takeDamage(grapplingDamage);
    }
}

string Grappler::getType() const {
    return "Grappler";
}

int Grappler::getStrikeChance() const {
    return GRAPPLER_STRIKE_CHANCE;
}