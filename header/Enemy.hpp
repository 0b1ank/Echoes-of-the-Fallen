#ifndef ENEMY_HPP
#define ENEMY_HPP

#include "Character.hpp"
#include <string>

class Enemy : public Character {
public:
    // Level 1-3 picks Goblin Minion / General / Chief; stats scale by 40% per level.
    explicit Enemy(int level);

    int getRewardPoints() const { return skillPointReward; }
    std::string getRankName() const { return rankName; }

protected:
    Enemy(const std::string& name, const std::string& rankName, int reward, const Attribute& stats);

    std::string rankName;
    int skillPointReward;
};

// The final boss. Its special attack costs more energy but never weakens
// below its base damage.
class Boss : public Enemy {
public:
    static constexpr int SPECIAL_COST = 30;

    Boss();
    AttackData specialAttack() override;
};

#endif
