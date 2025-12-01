#ifndef ATTRIBUTE_HPP
#define ATTRIBUTE_HPP
#include <iostream>
#include <string>

class Attribute
{
public:
    Attribute();
    Attribute(int initialHealth, int initialDefense, int initialDamage, int initialSpeed, int initialEnergy);
    
    void upgradeAttribute(const std::string &attributeName, int points);
    int getAttribute(const std::string &attributeName) const;
    void setAttribute(const std::string &attributeName, int value);

    // Specific Getters
    int getHealth() const;
    int getMaxHealth() const;
    int getDefense() const;
    int getDamage() const;
    int getSpeed() const;
    int getEnergy() const;
    int getMaxEnergy() const;

    // Specific Setters
    void setHealth(int value);
    void setMaxHealth(int value);
    void setDefense(int value);
    void setDamage(int value);
    void setSpeed(int value);
    void setEnergy(int value);
    void setMaxEnergy(int value);

private:
    int health;
    int maxHealth;
    int defense;
    int damage;
    int speed;
    int energy;
    int maxEnergy;
};

#endif