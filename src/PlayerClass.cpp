#include "PlayerClass.hpp"
#include <iostream>

using namespace std;

Player::Player(){
    subclass = "";
    echoes = 0;
}

Player::Player(string name, string team, string subclass, int echoes){
    this->name = name;
    setTeam(team);
    setClass(subclass);
    setEchoes(echoes);
    setStats();
}

void Player::setClass(string playerOption){
    subclass = playerOption;
}

void Player::setTeam(string team){
    this->team = team;
}

string Player::getTeam(){
    return team;
}

void Player::setStats(){
    // FIXED: Better starting stats
    int initialHealth = 150;      // Was 100, now 150
    int initialDefense = 10;
    int initialDamage = 20;       // Was 10, now 20
    int initialSpeed = 10;
    int initialEnergy = 60;       // Was 50, now 60
    
    if (getClass() == "Knight"){
        initialHealth += 50;      // Knight: 200 HP
        initialDefense += 20;     // Knight: 30 Defense
        initialSpeed -= 5;        // Knight: 5 Speed
        initialEnergy -= 10;      // Knight: 50 Energy
        initialDamage += 10;      // Knight: 30 Damage
    }
    if (getClass() == "Ranger"){
        initialHealth -= 20;      // Ranger: 130 HP
        initialDefense -= 5;      // Ranger: 5 Defense
        initialSpeed += 20;       // Ranger: 30 Speed
        initialEnergy += 20;      // Ranger: 80 Energy
        initialDamage += 15;      // Ranger: 35 Damage
    }
    if (getClass() == "Sorcerer"){
        initialHealth -= 30;      // Sorcerer: 120 HP
        initialDefense -= 5;      // Sorcerer: 5 Defense
        initialSpeed += 5;        // Sorcerer: 15 Speed
        initialEnergy += 40;      // Sorcerer: 100 Energy
        initialDamage += 5;       // Sorcerer: 25 Damage
    }
    
    stats.setMaxHealth(initialHealth);
    stats.setHealth(initialHealth);
    stats.setDefense(initialDefense);
    stats.setDamage(initialDamage);
    stats.setSpeed(initialSpeed);
    stats.setMaxEnergy(initialEnergy);
    stats.setEnergy(initialEnergy);
}

string Player::getClass(){
    return subclass;
}

int Player::getEchoes() const{
    return echoes;
}

void Player::setEchoes(int echoes){
    this->echoes = echoes;
}

void Player::addEchoes(int echoes){
    this->echoes += echoes;
}

void Player::spendEchoes(int echoes){
    if (echoes <= this->echoes){
        this->echoes -= echoes; 
    }
}

void Player::printAttributes(){
    cout << "----------------------------------------" << endl;
    cout << "Name: " << getName() << endl;
    cout << "Team: " << getTeam() << endl;
    cout << "Health: " << stats.getHealth() << "/" << stats.getMaxHealth() << endl;
    cout << "Defense: " << stats.getDefense() << endl;
    cout << "Damage: " << stats.getDamage() << endl;
    cout << "Speed: " << stats.getSpeed() << endl;
    cout << "Energy: " << stats.getEnergy() << "/" << stats.getMaxEnergy() << endl;
    cout << "Echoes: " << getEchoes() << endl;
    cout << "Class: " << getClass() << endl;
    cout << "Elemental Type: " << getElement().getType() << endl;
    cout << "----------------------------------------" << endl;
}

void Player::upgradeAttribute(const std::string& attributeName, int points) {
    stats.upgradeAttribute(attributeName, points);
    cout << attributeName << " upgraded by " << points << " points!" << endl;
}