#include "gtest/gtest.h"
#include "../header/BattleSystem.hpp"

TEST(BattleSystemTest, ConstructorTest){
    BattleSystem battleSystem;
    EXPECT_EQ(battleSystem.getTurn(), 0);
    EXPECT_EQ(battleSystem.getWinner(), "");
}   

TEST(BattleSystemTest, SetTurnTest){
    BattleSystem battleSystem;
    battleSystem.setTurn(1);
    EXPECT_EQ(battleSystem.getTurn(), 1);
}

TEST(BattleSystemTest, SetWinnerTest){
    BattleSystem battleSystem;
    battleSystem.setWinner("Hero");
    EXPECT_EQ(battleSystem.getWinner(), "Hero");
}

TEST(BattleSystemTest, SetBattleStateTest){
    BattleSystem battleSystem;
    battleSystem.setBattleState(true);
    EXPECT_EQ(battleSystem.getBattleState(), true);
}   

T