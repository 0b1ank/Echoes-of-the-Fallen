#ifndef RANGER_SUB
#define RANGER_SUB

#include "../Character.hpp"

class RangerSub : public Character {
private:
bool Bullseye = false;
public:

RangerSub();

void rollForBullseye();
AttackData attack() override;

};



#endif
