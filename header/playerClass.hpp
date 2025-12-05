#ifndef PLAYER
#define PLAYER

#include "Character.hpp"
#include <string>

class Player: public Character{
private:
string subclass;
int echoes;

public:
Player();
Player(string name, string team, string subclass, int echoes);
void setClass(string playerOption);
void setStats();
string getClass();
int getEchoes() const;
void setEchoes(int echoes);
void addEchoes(int echoes);
void printAttributes();
void spendEchoes(int echoes);
};
