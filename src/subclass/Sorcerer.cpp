#include "../header/Sorcerer.hpp"
#include "../header/AttackData.hpp"
#include <iostream>
#include <cstdlib>

Sorcerer::Sorcerer() {
    siphon = false;
    setClass("Sorcerer");
    setTeam("Hero");
    setStats();
}

void Sorcerer::rollForSiphon() {
    int manaSurge = rand() % 100 + 1;
    siphon = (manaSurge <= 25);  // 25% chance
}

bool Sorcerer::hasSiphon() {
    return siphon;
}

AttackData Sorcerer::attack() {
    rollForSiphon();
    AttackData atk = Character::attack();
    
    if (siphon) {
        std::cout << "🌀 Mana Surge activated! " << getName() << " will siphon health from this attack!\n";
        atk.isSiphon = true;
    }
    
    siphon = false;
    return atk;
}