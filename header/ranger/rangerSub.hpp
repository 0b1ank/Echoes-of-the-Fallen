#ifndef RANGER_SUB
#define RANGER_SUB

#include "characterClasses.hpp"

class RangerSub : public CharacterClass {
private:
bool Bullseye = false;
public:

RangerSub();

void rollForBullseye();
void attack(CharacterClass &target) override;

};



#endif
