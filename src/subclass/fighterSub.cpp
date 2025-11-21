#include "fighterSub.hpp"
#include <random>
#include <ctime>
#include "characterClasses.hpp"
using namespace std;

FighterSub::FighterSub(){
   resilience = false;
}

void FighterSub::rollForResilience(){
  int fighterRoll = rand() % 100 + 1;
  if (fighterRoll <= 25){
    resilience = true;
  }
  else{
    resilience = false;
  }
}

void FighterSub::takeDamage(int damage){
rollForResilience();
if (resilience){
   damage = damage / 2;
}
  CharacterClass::takeDamage(damage);
  resilience = false;
}
