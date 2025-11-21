#ifndef CHARACTER_CLASS
#define CHARACTER_CLASS

#include <string>
#include <iostream>

using namespace std;

class CharacterClass{
private:
string name;
string team;
elementalType type;
Attributes stats;
public:
virtual void takeDamage(int damage); //done
bool isAlive(); //done
Attributes getAttributes();
elementalType getElementalType();
string getName(); //done
string getTeam(); //done
void setName(string name); //done
void setTeam(string team); //done
void modifyEnergy (int energy);
virtual void attack(CharacterClass &target); //done
virtual void defend();
virtual void heal();
virtual void rest();
};

#endif
