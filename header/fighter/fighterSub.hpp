#ifndef FIGHTER_SUB
#define FIGHTER_SUB

#include "../Character.hpp"

class FighterSub : public Character {
private:
bool resilience = false;
public:

FighterSub();

void rollForResilience();
void takeDamage(int damage) override;

};



#endif
