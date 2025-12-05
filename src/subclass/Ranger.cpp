#include "ranger/rangerSub.hpp"
#include <random>
#include "AttackData.hpp"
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

AttackData RangerSub::attack(){
  rollForBullseye();
  AttackData atk = Character::attack();
  if (Bullseye){
    cout << getName() << " lands a Bullseye and deals double damage!" << endl;
    atk.damage *= 2;
    atk.isBullseye = true;
  }
  Bullseye = false;
  return atk;
}
