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

    stats.maxHealth = static_cast<int>(baseHealth * multiplier);
    stats.health = stats.maxHealth;
    stats.defence = static_cast<int>(baseDefense * multiplier);
    stats.damage = static_cast<int>(baseDamage * multiplier);
    stats.speed = static_cast<int>(baseSpeed * multiplier);
    stats.maxEnergy = static_cast<int>(baseEnergy * multiplier);
    stats.energy = stats.maxEnergy;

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
    stats.maxHealth = 1000;
    stats.health = 1000;
    stats.defence = 50;
    stats.damage = 60;
    stats.speed = 20;
    stats.maxEnergy = 500;
    stats.energy = 500;
}
