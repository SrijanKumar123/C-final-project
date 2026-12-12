//
// Created by kumars on 11/13/2026.
//

#ifndef C_FINAL_PROJECT_GRAPPLER_H
#define C_FINAL_PROJECT_GRAPPLER_H
#include <string>
using namespace std;
#include "Fighter.h"

/**
 * @brief Specialized Fighter with a grappling attack and a lower strike chance.
 */
class Grappler: public Fighter {
public:
    /**
     * @brief Constructs a grappler with full health and stamina. Special attack damage starts at 25.
     * @param name Name of the fighter.
     * @param striking Striking rating.
     * @param grappling Grappling rating.
     * @param defense Defense rating.
     * @param wins Initial number of wins.
     * @param losses Initial number of losses.
     */
    explicit Grappler(const std::string& name,
                 int striking  = DEFAULT_ATTR,
                 int grappling = DEFAULT_ATTR,
                 int defense   = DEFAULT_ATTR,
                 int wins      = 0,
                 int losses    = 0);

    /**
     * @brief Performs a special attack dealing 25 damage and consuming 15 stamina. Does nothing if stamina is below 15.
     * @param opponent Fighter receiving the attack.
     */
    void grapplingStrike(Fighter& opponent);
    /**
     * @brief Identifies the specialized fighter type.
     * @return Grappler.
     */
    string getType() const override;
    /**
     * @brief Overrides the base strike chance.
     * @return Strike chance of 60.
     */
    int getStrikeChance() const override;

private:
    /// Damage dealt by the special attack.
    int grapplingDamage;
    /// Strike chance for this fighter type.
    static constexpr int GRAPPLER_STRIKE_CHANCE = 60;
    static constexpr int DEFAULT_ATTR = 100;
};
#endif //C_FINAL_PROJECT_GRAPPLER_H