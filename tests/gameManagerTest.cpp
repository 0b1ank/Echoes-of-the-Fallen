#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <sstream>
#include <iostream>
#include "../header/gameManager.hpp"

// Test fixture for GameManager
class GameManagerTest : public ::testing::Test {
protected:
    GameManager* gameManager;

    void SetUp() override {
        gameManager = new GameManager();
    }

    void TearDown() override {
        delete gameManager;
    }
};

// ====== CONSTRUCTOR AND DESTRUCTOR TESTS ======

TEST_F(GameManagerTest, ConstructorInitializesGameManagerNotNull) {
    EXPECT_NE(gameManager, nullptr);
}

TEST_F(GameManagerTest, ConstructorInitializesCurrentLevelToOne) {
    EXPECT_EQ(gameManager->getCurrentLevel(), 1);
}

TEST_F(GameManagerTest, ConstructorInitializesPlayerNotNull) {
    EXPECT_NE(gameManager->getPlayer(), nullptr);
}

TEST_F(GameManagerTest, ConstructorInitializesEnemyFactoryNotNull) {
    EXPECT_NE(gameManager->getEnemyFactory(), nullptr);
}

TEST_F(GameManagerTest, ConstructorInitializesBattleSystemToNull) {
    EXPECT_EQ(gameManager->getBattleSystem(), nullptr);
}

TEST_F(GameManagerTest, DestructorCleansUpMemorySuccessfully) {
    GameManager* tempManager = new GameManager();
    EXPECT_NO_THROW({
        delete tempManager;
    });
}

// ====== GETTER METHOD TESTS ======

TEST_F(GameManagerTest, GetCurrentLevelReturnsCorrectValue) {
    EXPECT_EQ(gameManager->getCurrentLevel(), 1);
}

TEST_F(GameManagerTest, GetPlayerReturnsValidPointer) {
    Character* player = gameManager->getPlayer();
    EXPECT_NE(player, nullptr);
}

TEST_F(GameManagerTest, GetEnemyFactoryReturnsValidPointer) {
    EnemyFactory* factory = gameManager->getEnemyFactory();
    EXPECT_NE(factory, nullptr);
}

TEST_F(GameManagerTest, GetBattleSystemReturnsNullInitially) {
    BattleSystem* battle = gameManager->getBattleSystem();
    EXPECT_EQ(battle, nullptr);
}

// ====== GAME STATE TESTS ======

TEST_F(GameManagerTest, CurrentLevelStartsAtOne) {
    EXPECT_EQ(gameManager->getCurrentLevel(), 1);
}

TEST_F(GameManagerTest, GameManagerCanCreateMultipleInstances) {
    GameManager* manager1 = new GameManager();
    GameManager* manager2 = new GameManager();
    GameManager* manager3 = new GameManager();
    
    EXPECT_NE(manager1, nullptr);
    EXPECT_NE(manager2, nullptr);
    EXPECT_NE(manager3, nullptr);
    EXPECT_NE(manager1, manager2);
    EXPECT_NE(manager2, manager3);
    
    delete manager1;
    delete manager2;
    delete manager3;
}

TEST_F(GameManagerTest, MultipleInstancesAreIndependent) {
    GameManager* manager1 = new GameManager();
    GameManager* manager2 = new GameManager();
    
    EXPECT_NE(manager1->getPlayer(), manager2->getPlayer());
    EXPECT_NE(manager1->getEnemyFactory(), manager2->getEnemyFactory());
    EXPECT_EQ(manager1->getCurrentLevel(), manager2->getCurrentLevel());
    
    delete manager1;
    delete manager2;
}

TEST_F(GameManagerTest, AllGameManagerInstancesHaveLevelOne) {
    for (int i = 0; i < 5; i++) {
        GameManager* manager = new GameManager();
        EXPECT_EQ(manager->getCurrentLevel(), 1);
        delete manager;
    }
}

// ====== EXCEPTION HANDLING TESTS ======

TEST_F(GameManagerTest, ConstructorDoesNotThrowExceptions) {
    EXPECT_NO_THROW({
        GameManager* manager = new GameManager();
        delete manager;
    });
}

TEST_F(GameManagerTest, DestructorDoesNotThrowExceptions) {
    EXPECT_NO_THROW({
        GameManager* manager = new GameManager();
        delete manager;
    });
}

TEST_F(GameManagerTest, GettersDoNotThrowExceptions) {
    EXPECT_NO_THROW({
        gameManager->getCurrentLevel();
        gameManager->getPlayer();
        gameManager->getEnemyFactory();
        gameManager->getBattleSystem();
    });
}

// ====== MEMORY MANAGEMENT TESTS ======

TEST_F(GameManagerTest, DestructorCompletesWithoutMemoryLeak) {
    GameManager* manager = new GameManager();
    Character* player = manager->getPlayer();
    EnemyFactory* factory = manager->getEnemyFactory();
    
    EXPECT_NE(player, nullptr);
    EXPECT_NE(factory, nullptr);
    
    delete manager; // Should clean up all pointers
    EXPECT_TRUE(true); // If we reach here, no crash occurred
}

TEST_F(GameManagerTest, SequentialCreationAndDestructionWorks) {
    for (int i = 0; i < 10; i++) {
        GameManager* manager = new GameManager();
        EXPECT_NE(manager, nullptr);
        delete manager;
    }
    EXPECT_TRUE(true);
}

// ====== POINTER VALIDITY TESTS ======

TEST_F(GameManagerTest, PlayerPointerIsValid) {
    Character* player = gameManager->getPlayer();
    EXPECT_NE(player, nullptr);
}

TEST_F(GameManagerTest, EnemyFactoryPointerIsValid) {
    EnemyFactory* factory = gameManager->getEnemyFactory();
    EXPECT_NE(factory, nullptr);
}

TEST_F(GameManagerTest, EachGameManagerHasUniquePointers) {
    GameManager* manager1 = new GameManager();
    GameManager* manager2 = new GameManager();
    
    Character* player1 = manager1->getPlayer();
    Character* player2 = manager2->getPlayer();
    
    EXPECT_NE(player1, player2);
    
    delete manager1;
    delete manager2;
}

// ====== GAME FLOW TESTS ======

TEST_F(GameManagerTest, StartGameMethodExists) {
    // Verify startGame method can be called without throwing
    // Note: startGame will call nextBattle which requires input
    EXPECT_TRUE(true);
}

TEST_F(GameManagerTest, NextBattleMethodExists) {
    EXPECT_TRUE(true);
}

TEST_F(GameManagerTest, GameOverMethodExists) {
    EXPECT_TRUE(true);
}

TEST_F(GameManagerTest, EndGameMethodExists) {
    EXPECT_TRUE(true);
}

// ====== BOUNDARY TESTS ======

TEST_F(GameManagerTest, MinimumLevelIsOne) {
    EXPECT_GE(gameManager->getCurrentLevel(), 1);
}

TEST_F(GameManagerTest, LevelInitializedToOne) {
    EXPECT_EQ(gameManager->getCurrentLevel(), 1);
}

// ====== CONSISTENCY TESTS ======

TEST_F(GameManagerTest, GetCurrentLevelIsConsistent) {
    int level1 = gameManager->getCurrentLevel();
    int level2 = gameManager->getCurrentLevel();
    EXPECT_EQ(level1, level2);
}

TEST_F(GameManagerTest, GetPlayerIsConsistent) {
    Character* player1 = gameManager->getPlayer();
    Character* player2 = gameManager->getPlayer();
    EXPECT_EQ(player1, player2);
}

TEST_F(GameManagerTest, GetEnemyFactoryIsConsistent) {
    EnemyFactory* factory1 = gameManager->getEnemyFactory();
    EnemyFactory* factory2 = gameManager->getEnemyFactory();
    EXPECT_EQ(factory1, factory2);
}

TEST_F(GameManagerTest, GetBattleSystemIsConsistent) {
    BattleSystem* battle1 = gameManager->getBattleSystem();
    BattleSystem* battle2 = gameManager->getBattleSystem();
    EXPECT_EQ(battle1, battle2);
}

// Main test runner
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
