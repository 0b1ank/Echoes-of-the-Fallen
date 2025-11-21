#include "attribute.hpp"
#include <iostream>

Attribute::Attribute()
    : health(100), defense(10), damage(10), speed(10), energy(50) {}

Attribute::Attribute(int initialHealth, int initialDefense, int initialDamage, int initialSpeed, int initialEnergy)
    : health(initialHealth),
      defense(initialDefense),
      damage(initialDamage),
      speed(initialSpeed),
      energy(initialEnergy) {}

void Attribute::upgradeAttribute(const std::string &attributeName, int points)
{
    if (attributeName == "health")
    {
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
        energy += points;
    }
    else
    {

        std::cerr << "WRONG ATTRIBUTE TO UPGRADE " << attributeName << std::endl;
    }
}

int Attribute::getAttribute(const std::string &attributeName) const
{
    if (attributeName == "health")
    {
        return health;
    }
    else if (attributeName == "defense")
    {
        return defense;
    }
    else if (attributeName == "damage")
    {
        return damage;
    }
    else if (attributeName == "speed")
    {
        return speed;
    }
    else if (attributeName == "energy")
    {
        return energy;
    }
    else
    {

        std::cerr << "WRONG ATTRIBUTE WHEN OBTAINING ATTRIBUTE " << attributeName << std::endl;
        return -1;
    }
}

void Attribute::setAttribute(const std::string &attributeName, int value)
{
    if (attributeName == "health")
    {
        health = value;
    }
    else if (attributeName == "defense")
    {
        defense = value;
    }
    else if (attributeName == "damage")
    {
        damage = value;
    }
    else if (attributeName == "speed")
    {
        speed = value;
    }
    else if (attributeName == "energy")
    {
        energy = value;
    }
    else
    {
        std::cerr << "WRONG ATTRIBUTE WHEN SETTING ATTRIBUTE: " << attributeName << std::endl;
    }
}