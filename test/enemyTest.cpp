#include "gtest/gtest.h"
#include "../header/EnemyFactory.hpp"

TEST(EnemyFactoryTest, ConstructorTest){
    EnemyFactory enemyFactory;
    EXPECT_EQ(enemyFactory.getEnemy(), "");
}

TEST(EnemyFactoryTest, SetEnemyTest){
    EnemyFactory enemyFactory;
    enemyFactory.setEnemy("Enemy");
    EXPECT_EQ(enemyFactory.getEnemy(), "Enemy");
}   

TEST(EnemyFactoryTest, CreateEnemyTest){
    EnemyFactory enemyFactory;
    enemyFactory.setEnemy("Enemy");
    EXPECT_EQ(enemyFactory.createEnemy(), "Enemy");
}

