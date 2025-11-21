#ifndef ENEMY_HPP
#define ENEMY_HPP

#include "characterClasses.hpp"

class Enemy : public Character {
protected:
    string combatClass;
    string rankName;
    int skillPointReward;

public:
    Enemy(string combatClass, int level);
    int getRewardPoints();
    string getCombatClass() const;
    string getRankName() const;
    
    // Virtual destructor to ensure proper cleanup if deleted via base pointer
    virtual ~Enemy() {}
};

class Boss : public Enemy {
public:
    Boss();
};

#endif
