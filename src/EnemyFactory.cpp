#include "EnemyFactory.hpp"
#include <algorithm>
#include <cstdlib>

namespace {

// Order matters: it maps rand() % 6 to an element.
const char* const ENEMY_ELEMENTS[] = {"Fire", "Water", "Air", "Earth", "Light", "Dark"};

} // namespace

Enemy* EnemyFactory::generateEnemy(int currentStage) {
    Enemy* enemy = (currentStage == BOSS_STAGE) ? new Boss() : new Enemy(std::min(currentStage, 3));
    assignElement(enemy);
    return enemy;
}

void EnemyFactory::assignElement(Enemy* enemy) {
    Element element;
    element.setElement(ENEMY_ELEMENTS[std::rand() % 6]);
    enemy->setElement(element);
}
