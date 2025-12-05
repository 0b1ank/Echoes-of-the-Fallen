#include "../header/Character.hpp"
#include "../header/AttackData.hpp"

Character::Character(const std::string& name, const std::string& team, const Element& element, const Attribute& attributes)
    : name(name), team(team), element(element), stats(attributes) {}

std::string Character::getName() const {
    return name;
}

std::string Character::getTeam() const {
    return team;
}

Element Character::getElement() const {
    return element;
}

void Character::setElement(Element e) {
    element = e;
}

void Character::setTeam(const std::string& t) {
    team = t;
}

void Character::setName(const std::string& n) {
    name = n;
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

AttackData Character::attack() {
    AttackData data;
    data.damage = stats.getDamage();
    data.element = element;

    stats.setEnergy(stats.getEnergy() - 5);
    if (stats.getEnergy() < 0) stats.setEnergy(0);

    return data;
}

AttackData Character::specialAttack() {
    AttackData data;

    int currentEnergy = stats.getEnergy();
    int maxEnergy = stats.getMaxEnergy();

    if (currentEnergy <= 0) {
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

void Character::defend() {
    int currentEnergy = stats.getEnergy();
    int maxEnergy = stats.getMaxEnergy();

    double ratio = static_cast<double>(currentEnergy) / maxEnergy;
    int newDefense = static_cast<int>(10 * ratio);

    stats.setDefense(stats.getDefense() + newDefense);

    stats.setEnergy(currentEnergy - 10);
    if (stats.getEnergy() < 0) stats.setEnergy(0);
}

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

void Character::rest() {
    int newEnergy = stats.getEnergy() + 20;
    if (newEnergy > stats.getMaxEnergy())
        newEnergy = stats.getMaxEnergy();

    stats.setEnergy(newEnergy);
}
