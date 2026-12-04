#ifndef ATTRIBUTE_HPP
#define ATTRIBUTE_HPP

// The upgradeable stats a player can spend echoes on.
enum class Stat { Health, Defense, Damage, Speed, Energy };

class Attribute {
public:
    Attribute();
    Attribute(int initialHealth, int initialDefense, int initialDamage, int initialSpeed, int initialEnergy);

    // Raises a stat permanently. Health and Energy raise both current and max.
    void upgrade(Stat stat, int points);

    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    int getDefense() const { return defense; }
    int getDamage() const { return damage; }
    int getSpeed() const { return speed; }
    int getEnergy() const { return energy; }
    int getMaxEnergy() const { return maxEnergy; }

    void setHealth(int value) { health = value; }
    void setMaxHealth(int value) { maxHealth = value; }
    void setDefense(int value) { defense = value; }
    void setDamage(int value) { damage = value; }
    void setSpeed(int value) { speed = value; }
    void setEnergy(int value) { energy = value; }
    void setMaxEnergy(int value) { maxEnergy = value; }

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
