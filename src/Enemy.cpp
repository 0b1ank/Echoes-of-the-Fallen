#include "../header/Enemy.hpp"

Enemy::Enemy(string combatClass, int level) {
    this->combatClass = combatClass;
    this->team = "Enemy";

    // Rank Logic
    if (level == 1) {
        rankName = "Goblin Minion";
        skillPointReward = 1;
    } else if (level == 2) {
        rankName = "Goblin General";
        skillPointReward = 2;
    } else if (level == 3) {
        rankName = "Goblin Chief";
        skillPointReward = 3;
    } else {
        rankName = "Goblin";
        skillPointReward = 1;
    }

    // Stats Logic
    int baseHealth = 50;
    int baseDamage = 10;
    int baseDefense = 5;
    int baseSpeed = 5;
    int baseEnergy = 50;

    if (combatClass == "Knight") {
        baseHealth += 30;
        baseDefense += 10;
        baseSpeed -= 2;
    } else if (combatClass == "Ranger") {
        baseSpeed += 10;
        baseDamage += 5;
        baseHealth -= 10;
    } else if (combatClass == "Sorcerer") {
        baseEnergy += 50;
        baseDamage += 10;
        baseHealth -= 15;
        baseDefense -= 2;
    }

    // Apply Level Multiplier
    double multiplier = 1.0 + (level - 1) * 0.5; 

    stats.setMaxHealth(static_cast<int>(baseHealth * multiplier));
    stats.setHealth(stats.getMaxHealth());
    stats.setDefense(static_cast<int>(baseDefense * multiplier));
    stats.setDamage(static_cast<int>(baseDamage * multiplier));
    stats.setSpeed(static_cast<int>(baseSpeed * multiplier));
    stats.setMaxEnergy(static_cast<int>(baseEnergy * multiplier));
    stats.setEnergy(stats.getMaxEnergy());

    this->name = rankName + " (" + combatClass + ")";
}

int Enemy::getRewardPoints() {
    return skillPointReward;
}

string Enemy::getCombatClass() const {
    return combatClass;
}

string Enemy::getRankName() const {
    return rankName;
}

// Boss Implementation
Boss::Boss() : Enemy("Boss", 10) { 
    this->name = "The Fallen One";
    this->rankName = "Boss";
    this->skillPointReward = 10;
    this->combatClass = "Boss";

    // High Stats
    stats.setMaxHealth(1000);
    stats.setHealth(1000);
    stats.setDefense(50);
    stats.setDamage(60);
    stats.setSpeed(20);
    stats.setMaxEnergy(500);
    stats.setEnergy(500);
}
