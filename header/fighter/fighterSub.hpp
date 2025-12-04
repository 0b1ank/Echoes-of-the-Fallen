#ifndef FIGHTER_SUB
#define FIGHTER_SUB

#include "playerClass.hpp"

class FighterSub : public Player {
private:
bool resilience = false;
public:

FighterSub();

void rollForResilience();
bool hasResilience();
void takeDamage(int damage) override;

};



#endif
