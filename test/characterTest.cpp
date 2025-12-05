
#include "gtest/gtest.h"
#include "../header/Character.hpp"

TEST(CharacterTest, ConstructorTest){
    Character character;
    EXPECT_EQ(character.getName(), "");
    EXPECT_EQ(character.getTeam(), "");
    EXPECT_EQ(character.getElementalType().getType(), "No Element");
    EXPECT_EQ(character.getAttributes().getHealth(), 0);
    EXPECT_EQ(character.getAttributes().getDefense(), 0);
    EXPECT_EQ(character.getAttributes().getDamage(), 0);
    EXPECT_EQ(character.getAttributes().getSpeed(), 0);
    EXPECT_EQ(character.getAttributes().getEnergy(), 0);
     EXPECT_EQ(character.getAttributes().getMaxHealth(), 0);
      EXPECT_EQ(character.getAttributes().getMaxEnergy(), 0);
}
TEST(CharacterTest, SetNameTest){
    Character character;
    character.setName("Test");
    EXPECT_EQ(character.getName(), "Test");
}
TEST(CharacterTest, SetTeamTest){
    Character character;
    character.setTeam("Test");
    EXPECT_EQ(character.getTeam(), "Test");
}
TEST(CharacterTest, SetElementalTypeTest){
    Character character;
    elementalType type;
    type.setElement("Fire");
    character.setElementalType(type);
    EXPECT_EQ(character.getElementalType().getType(), "Fire");
}
TEST(CharacterTest, SetAttributesTest){
  Character character;
  Attribute stats;
  stats.setHealth(100);
  stats.setDefense(10);
  stats.setDamage(10);
  stats.setSpeed(10);
  stats.setEnergy(10);
  stats.setMaxHealth(100);
  stats.setMaxEnergy(10);
  character.setAttributes(stats);
  EXPECT_EQ(character.getAttributes().getHealth(), 100);
}
TEST(CharacterTest, TakeDamageTest){
    Character character;
    Attribute stats;
    stats.setHealth(100);
    stats.setDefense(10);
    stats.setDamage(10);
    stats.setSpeed(10);
    stats.setEnergy(10);
    stats.setMaxHealth(100);
    stats.setMaxEnergy(10);
    character.setAttributes(stats);
    character.takeDamage(10);
    EXPECT_EQ(character.getAttributes().getHealth(), 90);
}

TEST(CharacterTest, IsAliveTest){
    Character character;
    Attribute stats;
    stats.setHealth(100);
    stats.setDefense(10);
    stats.setDamage(10);
    stats.setSpeed(10);
    stats.setEnergy(10);
    stats.setMaxHealth(100);
    stats.setMaxEnergy(10);
    character.setAttributes(stats);
    EXPECT_TRUE(character.isAlive());
}
TEST(CharacterTest, AttackTest){
    Character character;
    Character target;
    Attribute stats;
    stats.setHealth(100);
    stats.setDefense(10);
    stats.setDamage(10);
    stats.setSpeed(10);
    stats.setEnergy(10);
    stats.setMaxHealth(100);
    stats.setMaxEnergy(10);
    character.setAttributes(stats);
    target.setAttributes(stats);
    character.attack(target, 10);
    EXPECT_EQ(target.getAttributes().getHealth(), 90);
    EXPECT_EQ(character.getAttributes().getEnergy(), 10);
    }

    TEST(CharacterTest, SpecialAttackTest){
     Character character;  
     Character target;
     Attribute stats;
     stats.setHealth(100);
     stats.setDefense(10);
     stats.setDamage(10);
     stats.setSpeed(10);
     stats.setEnergy(10);
     stats.setMaxHealth(100);
     stats.setMaxEnergy(10);
     character.setAttributes(stats);
     target.setAttributes(stats);
     character.specialAttack(target, 10, 5);
     EXPECT_EQ(target.getAttributes().getHealth(), 85);
     EXPECT_EQ(character.getAttributes().getEnergy(), 5);
    }

    TEST(CharacterTest, DefendTest){
     Character character;
     Attribute stats;
     Attribute stats;
     stats.setHealth(100);
     stats.setDefense(10);
     stats.setDamage(10);
     stats.setSpeed(10);
     stats.setEnergy(10);
     stats.setMaxHealth(100);
     stats.setMaxEnergy(10);
     character.setAttributes(stats);
     character.defend(10);
     EXPECT_EQ(character.getAttributes().getDefense(), 20);
     EXPECT_EQ(character.getAttributes().getEnergy(), 10);
    }

    TEST(CharacterTest, HealTest){
     Character character;
     Attribute stats;
     Attribute stats;
     stats.setHealth(100);
     stats.setDefense(10);
     stats.setDamage(10);
     stats.setSpeed(10);
     stats.setEnergy(10);
     stats.setMaxHealth(100);
     stats.setMaxEnergy(10);
     character.setAttributes(stats);
     character.heal(10);
     EXPECT_EQ(character.getAttributes().getHealth(), 110);
    }
     TEST(CharacterTest, RestTest){
     Character character;
     Attribute stats;
     Attribute stats;
     stats.setHealth(100);
     stats.setDefense(10);
     stats.setDamage(10);
     stats.setSpeed(10);
     stats.setEnergy(10);
     stats.setMaxHealth(100);
     stats.setMaxEnergy(10);
     character.setAttributes(stats);
     character.rest(10);
     EXPECT_EQ(character.getAttributes().getEnergy(), 20);
     }
