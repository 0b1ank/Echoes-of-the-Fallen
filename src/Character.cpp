#include "../header/Character.hpp"
#include "../header/AttackData.hpp"

Character::Character(const std::string& name, const Element& element, const Attribute& attributes)
    : name(name), element(element), stats(attributes) {}

std::string Character::getName() const {
    return name;
}

Element Character::getElement() const {
    return element;
}

void Character::setElement(Element e) {
    element = e;
}

Attribute& Character::getAttributes() {
    return stats;
}

bool Character::isAlive() const {
    return stats.getHealth() > 0;
}

void Character::takeDamage(int amount) {
    int defense = stats.getDefense();
    int finalDamage = amount - defense;
    if (finalDamage < 0) finalDamage = 0;

    stats.setHealth(stats.getHealth() - finalDamage);
    if (stats.getHealth() < 0)
        stats.setHealth(0);

    // Defense resets after taking a hit
    stats.setDefense(0);
}


// Neutral attack -> returns AttackData to BattleSystem
AttackData Character::attack() {
    AttackData data;
    data.damage = stats.getDamage();    // base damage
    data.element = element;

    // tiny energy cost
    stats.setEnergy(stats.getEnergy() - 5);
    if (stats.getEnergy() < 0) stats.setEnergy(0);

    return data;
}


// Special attack -> depends on remaining energy
AttackData Character::specialAttack() {
    AttackData data;

    int currentEnergy = stats.getEnergy();
    int maxEnergy = stats.getMaxEnergy();

    if (currentEnergy <= 0) {
        // weak fallback
        data.damage = stats.getDamage() / 2;
        data.element = element;
        return data;
    }

    double ratio = static_cast<double>(currentEnergy) / maxEnergy;

    data.damage = static_cast<int>(stats.getDamage() * 1.5 * ratio);
    data.element = element;

    stats.setEnergy(currentEnergy - 20);
    if (stats.getEnergy() < 0) stats.setEnergy(0);

    return data;
}


// Defend increases defense based on energy ratio
void Character::defend() {
    int currentEnergy = stats.getEnergy();
    int maxEnergy = stats.getMaxEnergy();

    double ratio = static_cast<double>(currentEnergy) / maxEnergy;
    int newDefense = static_cast<int>(10 * ratio);

    stats.setDefense(stats.getDefense() + newDefense);

    stats.setEnergy(currentEnergy - 10);
    if (stats.getEnergy() < 0) stats.setEnergy(0);
}


// Heal recovers health based on energy ratio
void Character::heal() {
    int currentEnergy = stats.getEnergy();
    int maxEnergy = stats.getMaxEnergy();

    double ratio = static_cast<double>(currentEnergy) / maxEnergy;

    int healAmount = static_cast<int>(15 * ratio);

    stats.setHealth(stats.getHealth() + healAmount);
    if (stats.getHealth() > stats.getMaxHealth())
        stats.setHealth(stats.getMaxHealth());

    stats.setEnergy(currentEnergy - 15);
    if (stats.getEnergy() < 0) stats.setEnergy(0);
}


// Rest restores energy
void Character::rest() {
    int newEnergy = stats.getEnergy() + 20;
    if (newEnergy > stats.getMaxEnergy())
        newEnergy = stats.getMaxEnergy();

    stats.setEnergy(newEnergy);
}
