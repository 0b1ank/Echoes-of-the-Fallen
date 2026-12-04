#include "Enemy.hpp"
#include "AttackData.hpp"

namespace {

struct Rank {
    const char* name;
    int reward;
};

Rank rankForLevel(int level) {
    switch (level) {
        case 1: return {"Goblin Minion", 1};
        case 2: return {"Goblin General", 2};
        case 3: return {"Goblin Chief", 3};
        default: return {"Goblin", 1};
    }
}

Attribute statsForLevel(int level) {
    const int baseHealth = 60;
    const int baseDefense = 3;
    const int baseDamage = 12;
    const int baseSpeed = 5;
    const int baseEnergy = 50;

    double multiplier = 1.0 + (level - 1) * 0.4;
    auto scale = [multiplier](int base) { return static_cast<int>(base * multiplier); };

    return Attribute(scale(baseHealth), scale(baseDefense), scale(baseDamage), scale(baseSpeed), scale(baseEnergy));
}

} // namespace

Enemy::Enemy(int level)
    : Enemy(rankForLevel(level).name, rankForLevel(level).name, rankForLevel(level).reward, statsForLevel(level)) {}

Enemy::Enemy(const std::string& name, const std::string& rankName, int reward, const Attribute& stats)
    : Character(name, "Enemy", Element(), stats), rankName(rankName), skillPointReward(reward) {}

Boss::Boss() : Enemy("The Fallen One", "Boss", 10, Attribute(500, 20, 40, 20, 500)) {}

AttackData Boss::specialAttack() {
    return chargedAttack(stats.getDamage(), SPECIAL_COST);
}
