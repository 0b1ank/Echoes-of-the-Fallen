#ifndef CHARACTER_CLASS
#define CHARACTER_CLASS

#include <string>
#include <iostream>

using namespace std;

class Character{
    private:
        string name;
        string team;
        elementalType type;
        Attributes stats;
    public:
        void takeDamage(int damage);
        bool isAlive();
        Attributes getAttributes();
        elementalType getElementalType();
        string getName();
        string getTeam();
        void setName(string name);
        void setTeam(string team);
        void modifyEnergy (int energy);
        void attack(Character &target);
        void specialAttack(Character &target);
        void defend();
        void heal();
        void rest();
};

#endif
