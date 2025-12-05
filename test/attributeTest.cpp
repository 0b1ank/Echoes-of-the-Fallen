#include "gtest/gtest.h"
#include "../header/Attribute.hpp"

TEST(AttributeTest, ConstructorTest){
    Attribute attribute;
    EXPECT_EQ(attribute.getHealth(), 100);
    EXPECT_EQ(attribute.getDefense(), 10);
    EXPECT_EQ(attribute.getDamage(), 10);
    EXPECT_EQ(attribute.getSpeed(), 10);
    EXPECT_EQ(attribute.getEnergy(), 50);
    EXPECT_EQ(attribute.getMaxHealth(), 100);
    EXPECT_EQ(attribute.getMaxEnergy(), 50);
}

TEST(AttributeTest, SetHealthTest){
    Attribute attribute;
    attribute.setHealth(50);
    EXPECT_EQ(attribute.getHealth(), 50);
}

TEST(AttributeTest, SetDefenseTest){
    Attribute attribute;
    attribute.setDefense(50);
    EXPECT_EQ(attribute.getDefense(), 50);
}

TEST(AttributeTest, SetDamageTest){
    Attribute attribute;
    attribute.setDamage(50);
    EXPECT_EQ(attribute.getDamage(), 50);
}

TEST(AttributeTest, SetSpeedTest){
    Attribute attribute;
    attribute.setSpeed(50);
    EXPECT_EQ(attribute.getSpeed(), 50);
}

TEST(AttributeTest, SetEnergyTest){
    Attribute attribute;
    attribute.setEnergy(50);
    EXPECT_EQ(attribute.getEnergy(), 50);
}

TEST(AttributeTest, SetMaxHealthTest){
    Attribute attribute;
    attribute.setMaxHealth(50);
    EXPECT_EQ(attribute.getMaxHealth(), 50);
}

TEST(AttributeTest, SetMaxEnergyTest){
    Attribute attribute;
    attribute.setMaxEnergy(50);
    EXPECT_EQ(attribute.getMaxEnergy(), 50);
}

