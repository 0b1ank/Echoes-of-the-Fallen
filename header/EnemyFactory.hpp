#ifndef ENEMY_FACTORY_HPP
#define ENEMY_FACTORY_HPP

#include "Enemy.hpp"

class EnemyFactory {
public:
    static Enemy* generateEnemy(int currentStage);
    static void assignElement(Enemy* enemy);
};

#endif
