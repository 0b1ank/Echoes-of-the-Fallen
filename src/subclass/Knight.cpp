#include "../header/Knight.hpp"
#include <iostream>
#include <cstdlib>

Knight::Knight() {
    resilience = false;
    setClass("Knight");
    setTeam("Hero");
    setStats();
}

void Knight::rollForResilience() {
    int fighterRoll = rand() % 100 + 1;
    resilience = (fighterRoll <= 25);  // 25% chance
}

bool Knight::hasResilience() {
    return resilience;
}

void Knight::takeDamage(int damage) {
    rollForResilience();
    
    if (resilience) {
        std::cout << "🛡️ " << getName() << " activates Resilience and takes half damage!\n";
        damage = damage / 2;
    }
    
    Character::takeDamage(damage);
    resilience = false;
}