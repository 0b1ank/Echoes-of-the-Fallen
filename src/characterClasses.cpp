#include "characterClasses.hpp"


void Character::takeDamage(int damage){
   int actualDamage = damage - stats.defence;
   if (actualDamage < 0) {
      actualDamage = 0;
   }

   stats.health -= actualDamage;

   
   if (stats.health < 0){
      stats.health = 0;
   }

   // Reset the defence after taking damage
   stats.defence = 0;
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

// Helper function - calculates power based on current energy
double Character::calculatePower(double baseValue) {
   double energyRatio = static_cast<double>(stats.energy) / stats.maxEnergy;
   return baseValue * energyRatio;
}

void Character::attack(Character &target, int damage){
  target.takeDamage(damage);
  stats.energy -= 5;
}

void Character::specialAttack(Character &target, int baseDamage, int energyCost) {
   if (stats.energy < energyCost) {  // Not enought energy for special attack
      return;
   }
   
   // Calculate damage based on current energy
   double power = calculatePower(baseDamage);
   int finalDamage = static_cast<int>(power);
   
   // Consume energy
   stats.energy -= energyCost;
   if (stats.energy < 0) stats.energy = 0;
   
   // Deal damage
   target.takeDamage(finalDamage);
}

void Character::defend(int baseDefense) {
   double power = calculatePower(baseDefense);
   stats.defence = static_cast<int>(power);
}

void Character::heal(int baseHeal) {
   // Calculate heal amount based on current energy
   double power = calculatePower(baseHeal);
   int healAmount = static_cast<int>(power);
   
   stats.health += healAmount;
   if (stats.health > stats.maxHealth) {
      stats.health = stats.maxHealth;
   }
   
   stats.energy -= 15;
}

void Character::rest(int baseEnergyGain) {
   stats.energy += baseEnergyGain;
   
   if (stats.energy > stats.maxEnergy) {
      stats.energy = stats.maxEnergy;
   }
}
