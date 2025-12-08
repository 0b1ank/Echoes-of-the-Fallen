#include "gtest/gtest.h"
#include "../header/Element.hpp"

TEST(ElementTest, GetType)
{
    Element e;
    e.setType("Fire");
    EXPECT_EQ(e.getType(), "Fire");
}
TEST(ElementTest, SetElement)
{
    Element e;
    e.setElement("Fire");
    EXPECT_EQ(e.getType(), "Fire");
}
TEST(ElementTest, SetElementWeakness)
{
    Element e;
    e.setElement("Fire");
    EXPECT_EQ(e.getWeakness(), "Water");
}
TEST(ElementTest, SetElementStrength)
{
    Element e;
    e.setElement("Fire");
    EXPECT_EQ(e.getStrength(), "Earth");
}
TEST(ElementTest, GetDamageMultiplier)
{
    Element e;
    e.setElement("Fire");
    Element e2;
    e2.setElement("Water");
    EXPECT_EQ(e.getDamageMultiplier(e2), 0.5);
    EXPECT_EQ(e2.getDamageMultiplier(e), 2);
}
