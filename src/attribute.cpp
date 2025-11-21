#include "../header/attribute.hpp"
#include <iostream>

Attribute::Attribute()
    : health(100), maxHealth(100), defense(10), damage(10), speed(10), energy(50), maxEnergy(50) {}

Attribute::Attribute(int initialHealth, int initialDefense, int initialDamage, int initialSpeed, int initialEnergy)
    : health(initialHealth),
      maxHealth(initialHealth),
      defense(initialDefense),
      damage(initialDamage),
      speed(initialSpeed),
      energy(initialEnergy),
      maxEnergy(initialEnergy) {}

void Attribute::upgradeAttribute(const std::string &attributeName, int points)
{
    if (attributeName == "health")
    {
        maxHealth += points;
        health += points;
    }
    else if (attributeName == "defense")
    {
        defense += points;
    }
    else if (attributeName == "damage")
    {
        damage += points;
    }
    else if (attributeName == "speed")
    {
        speed += points;
    }
    else if (attributeName == "energy")
    {
        maxEnergy += points;
        energy += points;
    }
    else
    {
        std::cerr << "WRONG ATTRIBUTE TO UPGRADE " << attributeName << std::endl;
    }
}

int Attribute::getAttribute(const std::string &attributeName) const
{
    if (attributeName == "health") return health;
    else if (attributeName == "maxHealth") return maxHealth;
    else if (attributeName == "defense") return defense;
    else if (attributeName == "damage") return damage;
    else if (attributeName == "speed") return speed;
    else if (attributeName == "energy") return energy;
    else if (attributeName == "maxEnergy") return maxEnergy;
    else
    {
        std::cerr << "WRONG ATTRIBUTE WHEN OBTAINING ATTRIBUTE " << attributeName << std::endl;
        return -1;
    }
}

void Attribute::setAttribute(const std::string &attributeName, int value)
{
    if (attributeName == "health") health = value;
    else if (attributeName == "maxHealth") maxHealth = value;
    else if (attributeName == "defense") defense = value;
    else if (attributeName == "damage") damage = value;
    else if (attributeName == "speed") speed = value;
    else if (attributeName == "energy") energy = value;
    else if (attributeName == "maxEnergy") maxEnergy = value;
    else
    {
        std::cerr << "WRONG ATTRIBUTE WHEN SETTING ATTRIBUTE: " << attributeName << std::endl;
    }
}

// Specific Getters
int Attribute::getHealth() const { return health; }
int Attribute::getMaxHealth() const { return maxHealth; }
int Attribute::getDefense() const { return defense; }
int Attribute::getDamage() const { return damage; }
int Attribute::getSpeed() const { return speed; }
int Attribute::getEnergy() const { return energy; }
int Attribute::getMaxEnergy() const { return maxEnergy; }

// Specific Setters
void Attribute::setHealth(int value) { health = value; }
void Attribute::setMaxHealth(int value) { maxHealth = value; }
void Attribute::setDefense(int value) { defense = value; }
void Attribute::setDamage(int value) { damage = value; }
void Attribute::setSpeed(int value) { speed = value; }
void Attribute::setEnergy(int value) { energy = value; }
void Attribute::setMaxEnergy(int value) { maxEnergy = value; }