#ifndef ENEMY_FACTORY_HPP
#define ENEMY_FACTORY_HPP

#include "Enemy.hpp"

class EnemyFactory {
public:
    // The stage at which the boss appears; it is also the last stage.
    static constexpr int BOSS_STAGE = 6;

    // Returns a new enemy with a random element; the caller owns it.
    // Stages past 3 (other than the boss stage) reuse level 3 enemies.
    static Enemy* generateEnemy(int currentStage);
    static void assignElement(Enemy* enemy);
};

#endif
