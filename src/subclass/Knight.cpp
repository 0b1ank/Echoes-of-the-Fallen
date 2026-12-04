#include "fighter/Knight.hpp"
#include <iostream>

Knight::Knight() : Player("Knight") {}

void Knight::takeDamage(int damage) {
    if (rollChance(RESILIENCE_CHANCE)) {
        std::cout << "🛡️ " << getName() << " activates Resilience and takes half damage!\n";
        damage /= 2;
    }

    Character::takeDamage(damage);
}
