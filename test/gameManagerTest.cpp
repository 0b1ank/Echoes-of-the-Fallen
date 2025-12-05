#include "gtest/gtest.h"
#include "../header/GameManager.hpp"   

TEST(GameManagerTest, ConstructorTest){
    GameManager gameManager;
    EXPECT_EQ(gameManager.getCurrentLevel(), 1);
    EXPECT_EQ(gameManager.getPlayer(), nullptr);
}

// Since other methods like startGame() involve user input/output, 
// they are hard to test with simple unit tests without mocking cin/cout.
// We will stick to testing the state initialization for now.
    