#include "gtest/gtest.h"
#include "../header/EnemyFactory.hpp"

TEST(EnemyFactoryTest, GenerateEnemyLevel1){
    Enemy* enemy = EnemyFactory::generateEnemy(1);
    ASSERT_NE(enemy, nullptr);
    EXPECT_EQ(enemy->getRankName(), "Goblin Minion");
    EXPECT_EQ(enemy->getRewardPoints(), 1);
    delete enemy;
}

TEST(EnemyFactoryTest, GenerateEnemyLevel2){
    Enemy* enemy = EnemyFactory::generateEnemy(2);
    ASSERT_NE(enemy, nullptr);
    EXPECT_EQ(enemy->getRankName(), "Goblin General");
    EXPECT_EQ(enemy->getRewardPoints(), 2);
    delete enemy;
}

TEST(EnemyFactoryTest, GenerateEnemyLevel3){
    Enemy* enemy = EnemyFactory::generateEnemy(3);
    ASSERT_NE(enemy, nullptr);
    EXPECT_EQ(enemy->getRankName(), "Goblin Chief");
    EXPECT_EQ(enemy->getRewardPoints(), 3);
    delete enemy;
}
