#include "../header/Ranger.hpp"
#include "../header/AttackData.hpp"
#include <iostream>
#include <cstdlib>

Ranger::Ranger() {
    bullseye = false;
    setClass("Ranger");
    setTeam("Hero");
    setStats();
}

void Ranger::rollForBullseye() {
    int rangerRoll = rand() % 100 + 1;
    bullseye = (rangerRoll <= 25);  // 25% chance
}

bool Ranger::hasBullseye() {
    return bullseye;
}

AttackData Ranger::attack() {
    rollForBullseye();
    AttackData atk = Character::attack();
    
    if (bullseye) {
        std::cout << "🎯 " << getName() << " lands a Bullseye and deals double damage!\n";
        atk.damage *= 2;
        atk.isBullseye = true;
    }
    
    bullseye = false;
    return atk;
}