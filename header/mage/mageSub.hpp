#ifndef MAGE_SUB
#define MAGE_SUB

#include "playerClass.hpp"

class MageSub : public Player {
private:
bool Siphon = false;
public:

MageSub();

void rollForSiphon();
    AttackData attack() override;

};



#endif
