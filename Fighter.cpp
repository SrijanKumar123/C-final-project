//
// Created by randolphb on 11/4/2026.
//

#include "Fighter.h"
using namespace std;

// ONE Constructor (DEFAULT parameter Values in header file)
Fighter::Fighter(const std::string& name, int striking, int grappling, int defense, int wins, int losses)
    : name_{name}, striking_{striking}, grappling_{grappling},
      defense_{defense}, stamina_{DEFAULT_ATTR}, health_{DEFAULT_ATTR},
      wins_{wins}, losses_{losses}
{}

string Fighter::getName() const {
    return name_;
}

int Fighter::getHealth() const {
    return health_;
}

int Fighter::getStamina() const {
    return stamina_;
}

int Fighter::getWins() const {
    return wins_;
}

int Fighter::getLosses() const {
    return losses_;
}

int Fighter::getStriking() const {
    return striking_;
}

int Fighter::getGrappling() const {
    return grappling_;
}

int Fighter::getDefense() const {
    return defense_;
}

void Fighter::takeDamage(int damage) {
    // Ignore nonpositive damage.
    if (damage > 0) {
        health_ -= damage;
    }
    // Clamp health to zero.
    if (health_ <= 0) {
        health_ = 0;
    }
}

void Fighter::useStamina(int amount) {
    // Only positive costs consume stamina.
    if (amount > 0) {
        stamina_ -= amount;
    }
    // Clamp stamina to zero.
    if (stamina_ <= 0) {
        stamina_ = 0;
    }
}

void Fighter::resetHealth() {
    health_ = 100;
}

void Fighter::resetStamina() {
    stamina_ = 100;
}

void Fighter::updateRecord(bool won) {
    if (won == true) {
        wins_++;
    } else {
        losses_++;
    }
}

bool Fighter::knockedOut() const {
    if (health_ == 0) {
        return true;
    }
    return false;
}

void Fighter::recoverStamina(int amount) {
    if (amount > 0) {
        stamina_ += amount;
    }
    // Prevent recovery above full stamina.
    if (stamina_ > DEFAULT_ATTR) {
        stamina_ = DEFAULT_ATTR;
    }
}

bool Fighter::isExhausted() const {
    if (stamina_ == 0) {
        return true;
    }
    return false;
}

string Fighter::getType() const {
    return "Regular";
}

int Fighter::getStrikeChance() const {
    return DEFAULT_STRIKE_CHANCE;
}

string Fighter::toSaveString() const {
    // Store persistent fighter data in a fixed field order.
    const string DELIMITER = "|";
    return getType() + DELIMITER
        + name_ + DELIMITER
        + to_string(striking_) + DELIMITER
        + to_string(grappling_) + DELIMITER
        + to_string(defense_) + DELIMITER
        + to_string(wins_) + DELIMITER
        + to_string(losses_);
}

double Fighter::getWinPercentage() const {
    // Avoid division by zero for fighters with no recorded fights.
    if (wins_ + losses_ == 0) {
        return 0.0;
    }
    // Convert to double before division to preserve fractional results.
    double winsPercentage = (static_cast<double>(wins_) / (wins_ + losses_)) * DEFAULT_ATTR;
    return winsPercentage;
}