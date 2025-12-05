#include "../header/Enemy.hpp"
#include "../header/AttackData.hpp"
#include <iostream>

Enemy::Enemy(int level)
{
    team = "Enemy";

    if (level == 1)
    {
        rankName = "Goblin Minion";
        skillPointReward = 1;
    }
    else if (level == 2)
    {
        rankName = "Goblin General";
        skillPointReward = 2;
    }
    else if (level == 3)
    {
        rankName = "Goblin Chief";
        skillPointReward = 3;
    }
    else
    {
        rankName = "Goblin";
        skillPointReward = 1;
    }

    initStats(level);
    this->name = rankName;
}

void Enemy::initStats(int level)
{
    // FIXED: Slightly reduced base stats for balance
    int baseHealth = 60; // Was 50
    int baseDamage = 12; // Was 10
    int baseDefense = 3; // Was 5 (reduced defense)
    int baseSpeed = 5;
    int baseEnergy = 50;

    // FIXED: Reduced scaling multiplier
    double multiplier = 1.0 + (level - 1) * 0.4; // Was 0.5

    stats.setMaxHealth(static_cast<int>(baseHealth * multiplier));
    stats.setHealth(stats.getMaxHealth());
    stats.setDefense(static_cast<int>(baseDefense * multiplier));
    stats.setDamage(static_cast<int>(baseDamage * multiplier));
    stats.setSpeed(static_cast<int>(baseSpeed * multiplier));
    stats.setMaxEnergy(static_cast<int>(baseEnergy * multiplier));
    stats.setEnergy(stats.getMaxEnergy());
}

int Enemy::getRewardPoints() const
{
    return skillPointReward;
}

std::string Enemy::getRankName() const
{
    return rankName;
}

// Boss Implementation
Boss::Boss() : Enemy(10)
{
    this->name = "The Fallen One";
    this->rankName = "Boss";
    this->skillPointReward = 10;
    this->team = "Enemy";

    // FIXED: Boss is still tough but more balanced
    stats.setMaxHealth(500); // Was 1000, now 500
    stats.setHealth(500);
    stats.setDefense(20); // Was 50, now 20
    stats.setDamage(40);  // Was 60, now 40
    stats.setSpeed(20);
    stats.setMaxEnergy(500);
    stats.setEnergy(500);
}

void Boss::bossAttack(Character &target)
{
    std::cout << "\n💀 " << name << " unleashes a devastating BOSS ATTACK!\n";

    AttackData bossAtk;
    bossAtk.damage = stats.getDamage() * 2;
    bossAtk.element = element;

    double multiplier = element.getDamageMultiplier(target.getElement());
    int finalDamage = static_cast<int>(bossAtk.damage * multiplier);

    target.takeDamage(finalDamage);
    std::cout << "💥 The boss deals " << finalDamage << " devastating damage!\n";
}

AttackData Boss::specialAttack()
{
    AttackData data;

    int currentEnergy = stats.getEnergy();
    int maxEnergy = stats.getMaxEnergy();

    if (currentEnergy <= 0)
    {
        data.damage = stats.getDamage();
        data.element = element;
        return data;
    }

    double ratio = static_cast<double>(currentEnergy) / maxEnergy;
    data.damage = static_cast<int>(stats.getDamage() * 2.0 * ratio);
    data.element = element;

    stats.setEnergy(currentEnergy - 30);
    if (stats.getEnergy() < 0)
        stats.setEnergy(0);

    return data;
}