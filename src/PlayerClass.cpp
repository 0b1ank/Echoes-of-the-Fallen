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
    //initial stats
    int initialHealth = 100;
    int initialDefense = 10;
    int initialDamage = 10;
    int initialSpeed = 10;
    int initialEnergy = 50;
    
    if (getClass() == "Knight"){
        initialHealth += 50;
        initialDefense += 20;
        initialSpeed -= 5;
        initialEnergy -= 10;
        initialDamage += 5;
    }
    if (getClass() == "Ranger"){
        initialHealth -= 20;
        initialDefense -= 5;
        initialSpeed += 20;
        initialEnergy += 20;
        initialDamage += 10;
    }
    if (getClass() == "Sorcerer"){
        initialHealth -= 30;
        initialDefense -= 10;
        initialSpeed += 5;
        initialEnergy += 50;
        initialDamage -= 5;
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