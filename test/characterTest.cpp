
#include "gtest/gtest.h"
#include "../header/Character.hpp"
#include "../header/AttackData.hpp"

TEST(CharacterTest, ConstructorTest){
    Character character;
    EXPECT_EQ(character.getName(), "");
    EXPECT_EQ(character.getTeam(), "");
    EXPECT_EQ(character.getElement().getType(), "No Element");
    EXPECT_EQ(character.getAttributes().getHealth(), 100);
    EXPECT_EQ(character.getAttributes().getDefense(), 10);
    EXPECT_EQ(character.getAttributes().getDamage(), 10);
    EXPECT_EQ(character.getAttributes().getSpeed(), 10);
    EXPECT_EQ(character.getAttributes().getEnergy(), 50);
     EXPECT_EQ(character.getAttributes().getMaxHealth(), 100);
      EXPECT_EQ(character.getAttributes().getMaxEnergy(), 50);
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
    Element type;
    type.setElement("Fire");
    character.setElement(type);
    EXPECT_EQ(character.getElement().getType(), "Fire");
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
  character.getAttributes() = stats;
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
    character.getAttributes() = stats;
    character.takeDamage(20);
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
    character.getAttributes() = stats;
    EXPECT_TRUE(character.isAlive());
}
TEST(CharacterTest, AttackTest){
    Character character;
    Character target;
    Attribute stats;
    stats.setHealth(100);
    stats.setDefense(10);
    stats.setDamage(20);
    stats.setSpeed(10);
    stats.setEnergy(10);
    stats.setMaxHealth(100);
    stats.setMaxEnergy(10);
    character.getAttributes() = stats;
    target.getAttributes() = stats;
    AttackData data = character.attack();
    target.takeDamage(data.damage);
    EXPECT_EQ(target.getAttributes().getHealth(), 90);
    EXPECT_EQ(character.getAttributes().getEnergy(), 5);
    }

    TEST(CharacterTest, SpecialAttackTest){
     Character character;  
     Character target;
     Attribute stats;
     stats.setHealth(100);
     stats.setDefense(10);
     stats.setDamage(20);
     stats.setSpeed(10);
     stats.setEnergy(10);
     stats.setMaxHealth(100);
     stats.setMaxEnergy(10);
     character.getAttributes() = stats;
     target.getAttributes() = stats;
     AttackData data = character.specialAttack();
     target.takeDamage(data.damage);
     EXPECT_EQ(target.getAttributes().getHealth(), 80);
     EXPECT_EQ(character.getAttributes().getEnergy(), 0); // 10 - 20 < 0 -> 0
    }

    TEST(CharacterTest, DefendTest){
     Character character;
     Attribute stats;
     stats.setHealth(100);
     stats.setDefense(10);
     stats.setDamage(10);
     stats.setSpeed(10);
     stats.setEnergy(10);
     stats.setMaxHealth(100);
     stats.setMaxEnergy(10);
     character.getAttributes() = stats;
     character.defend();
     EXPECT_EQ(character.getAttributes().getDefense(), 20);
     EXPECT_EQ(character.getAttributes().getEnergy(), 0);
    }

    TEST(CharacterTest, HealTest){
     Character character;
     Attribute stats;
     stats.setHealth(100);
     stats.setDefense(10);
     stats.setDamage(10);
     stats.setSpeed(10);
     stats.setEnergy(10);
     stats.setMaxHealth(100);
     stats.setMaxEnergy(10);
     character.getAttributes() = stats;
     character.heal();
     EXPECT_EQ(character.getAttributes().getHealth(), 100);
    }
     TEST(CharacterTest, RestTest){
     Character character;
     Attribute stats;
     stats.setHealth(100);
     stats.setDefense(10);
     stats.setDamage(10);
     stats.setSpeed(10);
     stats.setEnergy(10);
     stats.setMaxHealth(100);
     stats.setMaxEnergy(10);
     character.getAttributes() = stats;
     character.rest();
     EXPECT_EQ(character.getAttributes().getEnergy(), 10); // 10 + 20 = 30, max 10 -> 10
     }
