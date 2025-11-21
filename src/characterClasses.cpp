#include "../header/characterClasses.hpp"


void Character::takeDamage(int damage){
   int actualDamage = damage - stats.getDefense();
   if (actualDamage < 0) {
      actualDamage = 0;
   }

   stats.setHealth(stats.getHealth() - actualDamage);

   
   if (stats.getHealth() < 0){
      stats.setHealth(0);
   }

   // Reset the defence after taking damage
   stats.setDefense(0);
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
   return stats.getHealth() > 0;
}

// Helper function - calculates power based on current energy
double Character::calculatePower(double baseValue) {
   double energyRatio = static_cast<double>(stats.getEnergy()) / stats.getMaxEnergy();
   return baseValue * energyRatio;
}

void Character::attack(Character &target, int damage){
  target.takeDamage(damage);
  stats.setEnergy(stats.getEnergy() - 5);
}

void Character::specialAttack(Character &target, int baseDamage, int energyCost) {
   if (stats.getEnergy() < energyCost) {  // Not enought energy for special attack
      return;
   }
   
   // Calculate damage based on current energy
   double power = calculatePower(baseDamage);
   int finalDamage = static_cast<int>(power);
   
   // Consume energy
   stats.setEnergy(stats.getEnergy() - energyCost);
   if (stats.getEnergy() < 0) stats.setEnergy(0);
   
   // Deal damage
   target.takeDamage(finalDamage);
}

void Character::defend(int baseDefense) {
   double power = calculatePower(baseDefense);
   stats.setDefense(static_cast<int>(power));
}

void Character::heal(int baseHeal) {
   // Calculate heal amount based on current energy
   double power = calculatePower(baseHeal);
   int healAmount = static_cast<int>(power);
   
   stats.setHealth(stats.getHealth() + healAmount);
   if (stats.getHealth() > stats.getMaxHealth()) {
      stats.setHealth(stats.getMaxHealth());
   }
   
   stats.setEnergy(stats.getEnergy() - 15);
}

void Character::rest(int baseEnergyGain) {
   stats.setEnergy(stats.getEnergy() + baseEnergyGain);
   
   if (stats.getEnergy() > stats.getMaxEnergy()) {
      stats.setEnergy(stats.getMaxEnergy());
   }
}

Attribute Character::getAttributes() {
    return stats;
}

elementalType Character::getElementalType() {
    return type;
}

void Character::modifyEnergy(int energy) {
    stats.setEnergy(stats.getEnergy() + energy);
    if (stats.getEnergy() > stats.getMaxEnergy()) stats.setEnergy(stats.getMaxEnergy());
    if (stats.getEnergy() < 0) stats.setEnergy(0);
}
