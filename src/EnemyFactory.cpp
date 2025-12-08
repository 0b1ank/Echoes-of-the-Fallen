#include "../header/EnemyFactory.hpp"
#include <cstdlib>
#include <ctime>

Enemy *EnemyFactory::generateEnemy(int currentStage)
{
    if (currentStage == 6)
    {
        Boss *boss = new Boss();
        assignElement(boss);
        return boss;
    }

    int level = currentStage;
    if (currentStage > 3)
        level = 3;

    Enemy *enemy = new Enemy(level);
    assignElement(enemy);
    return enemy;
}

void EnemyFactory::assignElement(Enemy *enemy)
{
    int r = rand() % 6;
    Element newType;

    if (r == 0)
    {
        newType.setFire();
    }
    else if (r == 1)
    {
        newType.setWater();
    }
    else if (r == 2)
    {
        newType.setAir();
    }
    else if (r == 3)
    {
        newType.setEarth();
    }
    else if (r == 4)
    {
        newType.setLight();
    }
    else
    {
        newType.setDark();
    }

    enemy->setElement(newType);
}