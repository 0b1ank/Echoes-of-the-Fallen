#ifndef BATTLESYSTEM_HPP
#define BATTLESYSTEM_HPP

#include "Character.hpp"
#include "AttackData.hpp"
#include <iostream>

class BattleSystem {
private:
    Character* player;
    Character* enemy;

public:
    BattleSystem(Character* p, Character* e);

    void startBattle();
    void battleLoop();

    void playerTurn();
    void enemyTurn();

    int calculateDamage(const AttackData& attack, const Element& defenderElement);

    void attackMenu();
    void printStatus();
};

#endif
