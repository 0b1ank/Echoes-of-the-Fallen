#include "mage/Sorcerer.hpp"
#include "AttackData.hpp"
#include <iostream>

Sorcerer::Sorcerer() : Player("Sorcerer") {}

AttackData Sorcerer::attack() {
    bool siphon = rollChance(SIPHON_CHANCE);
    AttackData atk = Character::attack();

    if (siphon) {
        std::cout << "🌀 Mana Surge activated! " << getName() << " will siphon health from this attack!\n";
        atk.isSiphon = true;
    }

    return atk;
}
