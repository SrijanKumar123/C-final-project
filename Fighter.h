//
// Created by randolphb on 11/4/2026.
//

#ifndef C_FINAL_PROJECT_FIGHTER_H
#define C_FINAL_PROJECT_FIGHTER_H
#include <string>

using namespace std;

/**
 * @brief Base class representing a fighter, combat statistics, health, stamina, and fight record.
 */
class Fighter {
private:
    /// Default strike chance (80).
    static constexpr int DEFAULT_STRIKE_CHANCE = 80;
    static constexpr int DEFAULT_ATTR = 100;

    /// Fighter name.
    string name_;
    /// Striking rating.
    int striking_;
    /// Grappling rating.
    int grappling_;
    /// Defense rating.
    int defense_;
    /// Current stamina.
    int stamina_;
    /// Current health.
    int health_;
    /// Number of wins.
    int wins_;
    /// Number of losses.
    int losses_;
public:
    /**
     * @brief Constructs a fighter with full health and stamina.
     * @param name Name of the fighter.
     * @param striking Striking rating.
     * @param grappling Grappling rating.
     * @param defense Defense rating.
     * @param wins Initial number of wins.
     * @param losses Initial number of losses.
     */
    explicit Fighter(const string& name,
                 int striking  = DEFAULT_ATTR,
                 int grappling = DEFAULT_ATTR,
                 int defense = DEFAULT_ATTR,
                 int wins = 0,
                 int losses = 0);
    /**
     * @brief Gets the fighter name.
     * @return The fighter name.
     */
    string getName() const;
    /**
     * @brief Gets the striking rating.
     * @return The striking rating.
     */
    int getStriking() const;
    /**
     * @brief Gets the grappling rating.
     * @return The grappling rating.
     */
    int getGrappling() const;
    /**
     * @brief Gets the defense rating.
     * @return The defense rating.
     */
    int getDefense() const;
    /**
     * @brief Gets current stamina.
     * @return Current stamina.
     */
    int getStamina() const;
    /**
     * @brief Gets current health.
     * @return Current health.
     */
    int getHealth() const;
    /**
     * @brief Gets number of wins.
     * @return Number of wins.
     */
    int getWins() const;
    /**
     * @brief Gets number of losses.
     * @return Number of losses.
     */
    int getLosses() const;
    /**
     * @brief Reduces health without allowing it to fall below zero.
     * @param damage Positive damage to apply; nonpositive values are ignored.
     */
    void takeDamage(int damage);
    /**
     * @brief Reduces stamina without allowing it to fall below zero.
     * @param amount Positive stamina cost; nonpositive values are ignored.
     */
    void useStamina(int amount);
    /**
     * @brief Restores health to 100.
     */
    void resetHealth();
    /**
     * @brief Restores stamina to 100.
     */
    void resetStamina();
    /**
     * @brief Updates the win-loss record after a fight.
     * @param won True for a win; false for a loss.
     */
    void updateRecord(bool won);
    /**
     * @brief Checks whether the fighter is knocked out.
     * @return True if health is zero; otherwise false.
     */
    bool knockedOut() const;
    /**
     * @brief Restores stamina up to a maximum of 100.
     * @param amount Positive stamina to restore; nonpositive values are ignored.
     */
    void recoverStamina(int amount);
    /**
     * @brief Checks whether the fighter has exhausted its stamina.
     * @return True if stamina is zero; otherwise false.
     */
    bool isExhausted() const;
    /**
     * @brief Allows safe destruction of derived fighters through base pointers.
     */
    virtual ~Fighter() = default;
    /**
     * @brief Identifies the fighter type.
     * @return Regular for the base Fighter class.
     */
    virtual string getType() const;
    /**
     * @brief Gets the strike chance for this fighter type.
     * @return Default strike chance of 80.
     */
    virtual int getStrikeChance() const;
    /**
     * @brief Serializes the fighter record using pipe delimiters.
     * @return Type, name, striking, grappling, defense, wins, and losses in that order. Health and stamina are not saved.
     */
    virtual string toSaveString() const;
    /**
     * @brief Calculates wins as a percentage of total fights.
     * @return Win percentage, or 0.0 if no fights have been recorded.
     */
    double getWinPercentage() const;
};
#endif //C_FINAL_PROJECT_FIGHTER_H

