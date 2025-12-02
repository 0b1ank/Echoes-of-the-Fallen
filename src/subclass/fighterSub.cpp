#include "../../header/fighter/fighterSub.hpp"
#include <random>
#include <ctime>
#include "../../header/Character.hpp"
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
   Character::takeDamage(damage);
  resilience = false;
}
