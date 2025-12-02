#include "../../header/ranger/rangerSub.hpp"
#include "../../header/AttackData.hpp"
#include <random>
#include <ctime>
#include "../../header/Character.hpp"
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
  AttackData data = Character::attack();
  if (Bullseye){
    data.damage *= 2;
    data.isBullseye = true;
  }
  Bullseye = false;
  return data;
}

