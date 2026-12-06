//
// Created by randolphb on 11/4/2026.
//

#ifndef C_FINAL_PROJECT_FIGHTER_H
#define C_FINAL_PROJECT_FIGHTER_H
#include <string>

using namespace std;

class Fighter {
private:
    static constexpr int DEFAULT_STRIKE_CHANCE = 80;

    string name_;
    int striking_;
    int grappling_;
    int defense_;
    int stamina_;
    int health_;
    int wins_;
    int losses_;
public:
    explicit Fighter(const string& name,
                 int striking  = 100,
                 int grappling = 100,
                 int defense = 100,
                 int wins = 0,
                 int losses = 0);
    string getName() const;
    int getStriking() const;
    int getGrappling() const;
    int getDefense() const;
    int getStamina() const;
    int getHealth() const;
    int getWins() const;
    int getLosses() const;
    void takeDamage(int damage);
    void useStamina(int amount);
    void resetHealth();
    void resetStamina();
    void updateRecord(bool won);
    bool knockedOut() const;
    void recoverStamina(int amount);
    bool isExhausted() const;
    virtual ~Fighter() = default;
    virtual string getType() const;
    virtual int getStrikeChance() const;
    virtual string toSaveString() const;
    double getWinPercentage() const;
};
#endif //C_FINAL_PROJECT_FIGHTER_H

