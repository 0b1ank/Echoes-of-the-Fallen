#include "rangerSub.hpp"
#include <random>
#include <ctime>
#include "playerClass.hpp"
using namespace std;

RangerSub::RangerSub(){
   Bullseye = false;
}

void RangerSub::rollForBullseye(){
  int rangerRoll = rand() % 100 + 1;
  if (rangerRoll <= 25){
    Bullseye = true;
  }
  else{
    Bullseye = false;
  }
}

void RangerSub::attack(Character &target, int damage){
  rollForBullseye();
  if (Bullseye){
    cout << getName() << " lands a Bullseye and deals double damage!" << endl;
    Character::attack(target, damage * 2);
  }
  else{
    Character::attack(target, damage);
  }
  Bullseye = false;
}
