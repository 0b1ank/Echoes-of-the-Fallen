#ifndef BATTLESYSTEM_HPP
#define BATTLESYSTEM_HPP

#include "Character.hpp"
#include <iostream>

class BattleSystem {
private:
    Character* player;
    Character* enemy;

public:
    BattleSystem(Character* p, Character* e);
    void attackMenu();
};

#endif