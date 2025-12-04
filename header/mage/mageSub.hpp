#ifndef MAGE_SUB
#define MAGE_SUB

#include "playerClass.hpp"

class MageSub : public Player {
private:
bool Siphon = false;
public:

MageSub();

void rollForSiphon();
void attack(Character &target, int damage) override;

};



#endif
