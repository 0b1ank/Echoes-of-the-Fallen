#ifndef ATTRIBUTE_HPP
#define ATTRIBUTE_HPP
#include <iostream>

class Attribute
{
public:
    Attribute();
    Attribute(int initialHealth, int initialDefense, int initialDamage, int initialSpeed, int initialEnergy);
    void upgradeAttribute(const std::string &attributeName, int points);
    int getAttribute(const std::string &attributeName) const;
    void setAttribute(const std::string &attributeName, int value);

private:
    int health;
    int defense;
    int damage;
    int speed;
    int energy;
};

#endif