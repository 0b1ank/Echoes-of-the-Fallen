#include "ranger/Ranger.hpp"
#include "AttackData.hpp"
#include <iostream>

Ranger::Ranger() : Player("Ranger") {}

AttackData Ranger::attack() {
    bool bullseye = rollChance(BULLSEYE_CHANCE);
    AttackData atk = Character::attack();

    if (bullseye) {
        std::cout << "🎯 " << getName() << " lands a Bullseye and deals double damage!\n";
        atk.damage *= 2;
        atk.isBullseye = true;
    }

    return atk;
}
