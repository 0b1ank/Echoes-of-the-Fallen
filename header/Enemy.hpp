#ifndef ENEMY_HPP
#define ENEMY_HPP

#include "Character.hpp"
#include <string>

class Enemy : public Character {
protected:
    std::string combatClass;
    std::string rankName;
    int skillPointReward;

public:
    Enemy(int level);
    
    int getRewardPoints() const;
    std::string getCombatClass() const;
    std::string getRankName() const;
    
    void initStats(int level);
    
    virtual ~Enemy() {}
};

class Boss : public Enemy {
public:
    Boss();
    
    void bossAttack(Character& target);
    AttackData specialAttack() override;
};

#endif