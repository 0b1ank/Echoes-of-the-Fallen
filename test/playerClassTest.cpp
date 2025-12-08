#include "gtest/gtest.h"
#include "../header/PlayerClass.hpp"

TEST(PlayerTest, ConstructorTest)
{
    Player p("Hero", "Blue", "Knight", 100);
    EXPECT_EQ(p.getName(), "Hero");
    EXPECT_EQ(p.getTeam(), "Blue");
    EXPECT_EQ(p.getClass(), "Knight");
    EXPECT_EQ(p.getEchoes(), 100);
}

TEST(PlayerTest, SetClassTest)
{
    Player p;
    p.setClass("Ranger");
    EXPECT_EQ(p.getClass(), "Ranger");
}

TEST(PlayerTest, SetEchoesTest)
{
    Player p;
    p.setEchoes(50);
    EXPECT_EQ(p.getEchoes(), 50);
}

TEST(PlayerTest, AddEchoesTest)
{
    Player p;
    p.setEchoes(50);
    p.addEchoes(30);
    EXPECT_EQ(p.getEchoes(), 80);
}

TEST(PlayerTest, SpendEchoesTest)
{
    Player p;
    p.setEchoes(50);
    p.spendEchoes(20);
    EXPECT_EQ(p.getEchoes(), 30);
}

TEST(PlayerTest, SpendEchoesInsufficientTest)
{
    Player p;
    p.setEchoes(50);
    p.spendEchoes(60);
    EXPECT_EQ(p.getEchoes(), 50);
}

TEST(PlayerTest, SetStatsTest)
{
    Player p;
    p.setClass("Knight");
    p.setStats();
    EXPECT_EQ(p.getAttributes().getHealth(), 200);
    EXPECT_EQ(p.getAttributes().getDefense(), 30);
    EXPECT_EQ(p.getAttributes().getDamage(), 30);
    EXPECT_EQ(p.getAttributes().getSpeed(), 5);
    EXPECT_EQ(p.getAttributes().getEnergy(), 50);
    EXPECT_EQ(p.getAttributes().getMaxEnergy(), 50);
    EXPECT_EQ(p.getAttributes().getMaxHealth(), 200);
}
