#include "mage/mageSub.hpp"
#include <random>
#include "AttackData.hpp"
#include <ctime>
#include "playerClass.hpp"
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

AttackData MageSub::attack(){
  rollForSiphon();
  AttackData atk = Character::attack();
  if (Siphon){
    cout << "Mana Surge activated! " << getName() << " siphons health from the attack!" << endl;
    atk.isSiphon = true;
  }
  Siphon = false;
  return atk;
}
