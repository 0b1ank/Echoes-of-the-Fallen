#include "../header/EnemyFactory.hpp"
#include <cstdlib>
#include <ctime>

Enemy* EnemyFactory::generateEnemy(int currentStage) {
    if (currentStage == 10) {
        Boss* boss = new Boss();
        assignElement(boss);
        return boss;
    }

    string classes[] = {"Ranger", "Knight", "Sorcerer"};
    string cls = classes[rand() % 3];
    int level = (rand() % 3) + 1;

    Enemy* enemy = new Enemy(cls, level);
    assignElement(enemy);
    return enemy;
}

void EnemyFactory::assignElement(Enemy* enemy) {
    int r = rand() % 3;
    elementalType newType;
    
    if (r == 0) {
        newType.setFire();
    } else if (r == 1) {
        newType.setWater();
    } else {
        newType.setEarth();
    }
    
    enemy->setElementalType(newType);
}
