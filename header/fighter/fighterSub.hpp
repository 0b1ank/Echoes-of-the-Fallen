#ifndef FIGHTER_SUB
#define FIGHTER_SUB

#include "characterClasses.hpp"

class FighterSub : public CharacterClass {
private:
bool resilience = false;
public:

FighterSub();

void rollForResilience();
void takeDamage(int damage) override;

};



#endif
