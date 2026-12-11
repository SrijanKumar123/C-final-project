//
// Created by kumars on 11/13/2026.
//

#ifndef C_FINAL_PROJECT_STRIKER_H
#define C_FINAL_PROJECT_STRIKER_H
using namespace std;
#include "Fighter.h"

/**
 * @brief Specialized Fighter with a special striking attack and a higher strike chance.
 */
class Striker : public Fighter {
public:
    /**
     * @brief Constructs a striker with full health and stamina. Special attack damage starts at 25.
     * @param name Name of the fighter.
     * @param striking Striking rating.
     * @param grappling Grappling rating.
     * @param defense Defense rating.
     * @param wins Initial number of wins.
     * @param losses Initial number of losses.
     */
    explicit Striker(const std::string& name,
                 int striking  = 100,
                 int grappling = 100,
                 int defense   = 100,
                 int wins      = 0,
                 int losses    = 0);
    /**
     * @brief Performs a special attack dealing 25 damage and consuming 15 stamina. Does nothing if stamina is below 15.
     * @param opponent Fighter receiving the attack.
     */
    void specialStrike(Fighter& opponent);
    /**
     * @brief Identifies the specialized fighter type.
     * @return Striker.
     */
    string getType() const override;
    /**
     * @brief Overrides the base strike chance.
     * @return Strike chance of 90.
     */
    int getStrikeChance() const override;

private:
    /// Damage dealt by the special attack.
    int specialDamage;
    /// Strike chance for this fighter type.
    static constexpr int STRIKER_STRIKE_CHANCE = 90;
};
#endif //C_FINAL_PROJECT_STRIKER_H
