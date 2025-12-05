#include "gtest/gtest.h"
#include "../header/playerClass.hpp"

TEST(PlayerTest, ConstructorTest) {
    Player p("Hero", "Blue", "Knight", 100);
    EXPECT_EQ(p.getName(), "Hero");
    EXPECT_EQ(p.getTeam(), "Blue");
    EXPECT_EQ(p.getClass(), "Knight");
    EXPECT_EQ(p.getEchoes(), 100);
}
