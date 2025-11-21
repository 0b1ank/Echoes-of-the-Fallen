#ifndef MAGE_SUB
#define MAGE_SUB

#include "characterClasses.hpp"

class MageSub : public CharacterClass {
private:
bool Siphon = false;
public:

MageSub();

void rollForSiphon();
void attack(CharacterClass &target) override;

};



#endif
