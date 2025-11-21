#include "rangerSub.hpp"
#include <random>
#include <ctime>
#include "characterClasses.hpp"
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

void RangerSub::attack(CharacterClass &target){
  rollForBullseye();
  if (Bullseye){
    target.takeDamage(stats.attack * 2);
  }
  else{
    CharacterClass::attack(target);
  }
  Bullseye = false;
}
