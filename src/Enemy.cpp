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
    int baseHealth = 50;
    int baseDamage = 10;
    int baseDefense = 5;
    int baseSpeed = 5;
    int baseEnergy = 50;

    double multiplier = 1.0 + (level - 1) * 0.5;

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

    stats.setMaxHealth(1000);
    stats.setHealth(1000);
    stats.setDefense(50);
    stats.setDamage(60);
    stats.setSpeed(20);
    stats.setMaxEnergy(500);
    stats.setEnergy(500);
}

void Boss::bossAttack(Character &target)
{
    std::cout << "\n"
              << name << " unleashes a devastating BOSS ATTACK!\n";

    AttackData bossAtk;
    bossAtk.damage = stats.getDamage() * 2;
    bossAtk.element = element;

    // Calculate with element multiplier
    double multiplier = element.getDamageMultiplier(target.getElement());
    int finalDamage = static_cast<int>(bossAtk.damage * multiplier);

    target.takeDamage(finalDamage);
    std::cout << "The boss deals " << finalDamage << " devastating damage!\n";
}

AttackData Boss::specialAttack()
{
    // Boss has a more powerful special attack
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
    data.damage = static_cast<int>(stats.getDamage() * 2.0 * ratio); // Boss does 2x instead of 1.5x
    data.element = element;

    stats.setEnergy(currentEnergy - 30);
    if (stats.getEnergy() < 0)
        stats.setEnergy(0);

    return data;
}