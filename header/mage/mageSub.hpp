#ifndef MAGE_SUB
#define MAGE_SUB

#include "../Character.hpp"

class MageSub : public Character {
private:
bool Siphon = false;
public:

MageSub();

void rollForSiphon();
AttackData attack() override;

};



#endif
