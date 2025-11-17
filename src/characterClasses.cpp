#include "characterClasses.hpp"

void CharacterClass::attack(CharacterClass &target){
  int rawDamage = stats.attack - target.stats.defense;
  if (rawDamage < 0){
    rawDamage = 0;
  }
  target.takeDamage(rawDamage);
}
void CharacterClass::takeDamage(int damage){
  stats.health -= damage;

   if (stats.health < 0){
      stats.health = 0;
   }
}

string CharacterClass::getName(){
   return this->name;
}
string CharacterClass::getTeam(){
   return this->team;
}
void CharacterClass::setName(string name){
   this->name = name;
}
void CharacterClass::setTeam(string team){
   this->team = team;
}

bool CharacterClass::isAlive(){
   return stats.health > 0;
}
