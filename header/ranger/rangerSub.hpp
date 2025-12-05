#ifndef RANGER_SUB
#define RANGER_SUB

#include "playerClass.hpp"

class RangerSub : public Player {
private:
bool Bullseye = false;
public:

RangerSub();

void rollForBullseye();
    AttackData attack() override;

};



#endif
