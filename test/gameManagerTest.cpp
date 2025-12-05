#include "gtest/gtest.h"
#include "../header/GameManager.hpp"   

TEST(GameManagerTest, ConstructorTest){
    GameManager gameManager;
    EXPECT_EQ(gameManager.getHero(), "");
    EXPECT_EQ(gameManager.getEnemy(), "");
    EXPECT_EQ(gameManager.getBattleSystem(), "");
    EXPECT_EQ(gameManager.getRewardSystem(), "");
    EXPECT_EQ(gameManager.getPlayerCreation(), "");
    EXPECT_EQ(gameManager.getCurrentLevel(), 1);
    EXPECT_EQ(gameManager.getBattleSystem(), "");
}

TEST(GameManagerTest, SetHeroTest){
    GameManager gameManager;
    gameManager.setHero("Hero");
    EXPECT_EQ(gameManager.getHero(), "Hero");
}

TEST(GameManagerTest, SetEnemyTest){
    GameManager gameManager;
    gameManager.setEnemy("Enemy");
    EXPECT_EQ(gameManager.getEnemy(), "Enemy");
}
    
TEST(GameManagerTest, SetBattleSystemTest){
    GameManager gameManager;
    gameManager.setBattleSystem("BattleSystem");
    EXPECT_EQ(gameManager.getBattleSystem(), "BattleSystem");
}

TEST(GameManagerTest, SetRewardSystemTest){
    GameManager gameManager;
    gameManager.setRewardSystem("RewardSystem");
    EXPECT_EQ(gameManager.getRewardSystem(), "RewardSystem");
}

TEST(GameManagerTest, SetPlayerCreationTest){
    GameManager gameManager;
    gameManager.setPlayerCreation("PlayerCreation");
    EXPECT_EQ(gameManager.getPlayerCreation(), "PlayerCreation");
}

TEST(GameManagerTest, SetCurrentLevelTest){
    GameManager gameManager;
    gameManager.setCurrentLevel(1);
    EXPECT_EQ(gameManager.getCurrentLevel(), 1);
}

TEST(GameManagerTest, SetBattleSystemTest){
    GameManager gameManager;
    gameManager.setBattleSystem("BattleSystem");
    EXPECT_EQ(gameManager.getBattleSystem(), "BattleSystem");
}
    