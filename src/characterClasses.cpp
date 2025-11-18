#include "characterClasses.hpp"

void Character::attack(Character &target){
  int rawDamage = stats.attack - target.stats.defense;
  if (rawDamage < 0){
    rawDamage = 0;
  }
  target.takeDamage(rawDamage);
}
void Character::takeDamage(int damage){
  stats.health -= damage;

   if (stats.health < 0){
      stats.health = 0;
   }
}

string Character::getName(){
   return this->name;
}

string Character::getTeam(){
   return this->team;
}

void Character::setName(string name){
   this->name = name;
}

void Character::setTeam(string team){
   this->team = team;
}

bool Character::isAlive(){
   return stats.health > 0;
}

void Character::attack(Character &target) {
    int rawDamage = stats.attack - target.stats.defense;
    if (rawDamage < 0) {
        rawDamage = 0;
    }
    target.takeDamage(rawDamage); 
}

void Character::specialAttack(Character &target) {
    int energyCost = 20; 
    if (stats.energy >= energyCost) {
        int rawDamage = (stats.attack * 1.5) - target.stats.defense; 
        if (rawDamage < 0) {
            rawDamage = 0;
        }
        target.takeDamage(rawDamage); 
        stats.energy -= energyCost; 
    } else {
        cout << name << " does not have enough energy to perform a special attack!" << endl;
    }
}

void Character::defend() {
    stats.defense += 5;
}
void Character::heal() {
    int healAmount = 15;
    stats.health += healAmount;
    if (stats.health > stats.maxHealth) {
        stats.health = stats.maxHealth;
    }
}
void Character::rest() {
    int energyGain = 20;
    stats.energy += energyGain;
    if (stats.energy > stats.maxEnergy) {
        stats.energy = stats.maxEnergy;
    }
}
