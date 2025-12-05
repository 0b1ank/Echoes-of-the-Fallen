#include "gtest/gtest.h"
#include "../header/Enemy.hpp"

TEST(EnemyTest, ConstructorTest){
    Enemy enemy(1);
    EXPECT_EQ(enemy.getRankName(), "Goblin Minion");
    EXPECT_EQ(enemy.getRewardPoints(), 1);
    EXPECT_EQ(enemy.getTeam(), "Enemy");
}

TEST(EnemyTest, StatsInitializationTest){
    Enemy enemy(1);
    EXPECT_GT(enemy.getAttributes().getHealth(), 0);
    EXPECT_GT(enemy.getAttributes().getDamage(), 0);
}

