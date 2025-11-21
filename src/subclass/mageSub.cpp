#include "mageSub.hpp"
#include <random>
#include <ctime>
#include "characterClasses.hpp"
using namespace std;

MageSub::MageSub(){
   Siphon = false;
}

void MageSub::rollForSiphon(){
  int manaSurge = rand() % 100 + 1;
  if (manaSurge <= 25){
    Siphon = true;
  }
  else{
    Siphon = false;
  }
}

void MageSub::attack(CharacterClass &target){
  rollForSiphon();
  if (Siphon){
    CharacterClass::attack(target);
    int siphonAmount = (stats.attack - target.stats.defense)/2;
    if (siphonAmount < 0){
      siphonAmount = 0;
    }
    stats.health += siphonAmount;
  }
  else{
    CharacterClass::attack(target);
  }
  Siphon = false;
}
