#include "mageSub.hpp"
#include <random>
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

void MageSub::attack(Character &target, int damage){
  rollForSiphon();
  if (Siphon){
    cout << "Mana Surge activated! " << getName() << " siphons health from the attack!" << endl;
    Attribute enemyStats = target.getAttributes();
    int dealtDamage = damage - enemyStats.getDefense();
    Character::attack(target, damage);
    if (dealtDamage < 0){
      dealtDamage = 0;
    }
    stats.setHealth(stats.getHealth() + dealtDamage/2);
  }
  else{
    Character::attack(target, damage);
  }
  Siphon = false;
}
