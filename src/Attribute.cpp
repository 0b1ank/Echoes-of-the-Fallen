#include "Attribute.hpp"

Attribute::Attribute() : Attribute(100, 10, 10, 10, 50) {}

Attribute::Attribute(int initialHealth, int initialDefense, int initialDamage, int initialSpeed, int initialEnergy)
    : health(initialHealth),
      maxHealth(initialHealth),
      defense(initialDefense),
      damage(initialDamage),
      speed(initialSpeed),
      energy(initialEnergy),
      maxEnergy(initialEnergy) {}

void Attribute::upgrade(Stat stat, int points) {
    switch (stat) {
        case Stat::Health:
            maxHealth += points;
            health += points;
            break;
        case Stat::Defense:
            defense += points;
            break;
        case Stat::Damage:
            damage += points;
            break;
        case Stat::Speed:
            speed += points;
            break;
        case Stat::Energy:
            maxEnergy += points;
            energy += points;
            break;
    }
}
