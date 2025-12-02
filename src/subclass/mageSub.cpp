#include "../../header/mage/mageSub.hpp"
#include "../../header/AttackData.hpp"
#include <random>
#include <ctime>
#include "../../header/Character.hpp"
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
  AttackData data = Character::attack();
  if (Siphon){
    data.isSiphon = true;
  }
  Siphon = false;
  return data;
}
