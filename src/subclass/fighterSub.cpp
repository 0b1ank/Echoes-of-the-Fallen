#include "fighterSub.hpp"
#include <random>
#include <ctime>
#include "playerClass.hpp"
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
   cout << getName() << " resists the attack and takes half damage!" << endl;
   damage = damage / 2;
}
  Character::takeDamage(damage);
  resilience = false;
}
