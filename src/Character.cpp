#include "Character.hpp"
#include "AttackData.hpp"
#include <algorithm>
#include <cstdlib>

Character::Character(const std::string& name, const std::string& team, const Element& element, const Attribute& attributes)
    : name(name), team(team), element(element), stats(attributes) {}

bool Character::isAlive() const {
    return stats.getHealth() > 0;
}

void Character::takeDamage(int amount) {
    int finalDamage = std::max(0, amount - stats.getDefense());
    stats.setHealth(std::max(0, stats.getHealth() - finalDamage));
}

AttackData Character::attack() {
    AttackData data;
    data.damage = stats.getDamage();
    data.element = element;
    spendEnergy(Combat::ATTACK_COST);
    return data;
}

AttackData Character::specialAttack() {
    return chargedAttack(stats.getDamage() / 2, Combat::SPECIAL_COST);
}

AttackData Character::chargedAttack(int emptyDamage, int cost) {
    AttackData data;
    data.element = element;

    if (stats.getEnergy() <= 0) {
        data.damage = emptyDamage;
        return data;
    }

    data.damage = static_cast<int>(stats.getDamage() * 2.0 * energyRatio());
    spendEnergy(cost);
    return data;
}

void Character::defend() {
    int bonus = static_cast<int>(Combat::MAX_DEFEND_BONUS * energyRatio());

    clearDefenseBuff();
    defenseBuff = bonus;
    stats.setDefense(stats.getDefense() + defenseBuff);

    spendEnergy(Combat::DEFEND_COST);
}

void Character::clearDefenseBuff() {
    if (defenseBuff == 0) return;

    stats.setDefense(stats.getDefense() - defenseBuff);
    defenseBuff = 0;
}

int Character::healAmount() const {
    return (Combat::MAX_HEAL * stats.getEnergy()) / stats.getMaxEnergy();
}

void Character::heal() {
    restoreHealth(healAmount());
    spendEnergy(Combat::HEAL_COST);
}

void Character::rest() {
    stats.setEnergy(std::min(stats.getEnergy() + Combat::REST_GAIN, stats.getMaxEnergy()));
}

void Character::restoreHealth(int amount) {
    stats.setHealth(std::min(stats.getHealth() + amount, stats.getMaxHealth()));
}

double Character::energyRatio() const {
    return static_cast<double>(stats.getEnergy()) / stats.getMaxEnergy();
}

void Character::spendEnergy(int amount) {
    stats.setEnergy(std::max(0, stats.getEnergy() - amount));
}

bool Character::rollChance(int percent) {
    return std::rand() % 100 < percent;
}
