#ifndef CHARACTER_CLASS
#define CHARACTER_CLASS

#include <string>
#include <iostream>
#include "../Element.h"

using namespace std;

struct Attributes {
    int health;
    int maxHealth;
    int defence;
    int damage;
    int speed;
    int energy;
    int maxEnergy;
};

typedef Element elementalType;

class Character{
    protected:
        string name;
        string team;
        elementalType type;
        Attributes stats;

        double calculatePower(double baseValue);

    public:
        void takeDamage(int damage);
        bool isAlive();
        Attributes getAttributes();
        elementalType getElementalType();
        void setElementalType(elementalType t) { type = t; } // Added setter
        string getName();
        string getTeam();
        void setName(string name);
        void setTeam(string team);
        void modifyEnergy (int energy);
        void attack(Character &target, int damage);
        void specialAttack(Character &target, int baseDamage, int energyCost);
        void defend(int baseDefense);
        void heal(int baseHeal);
        void rest(int baseEnergyGain);
};

#endif
