#ifndef CHARACTER_CLASS
#define CHARACTER_CLASS

#include <string>
#include <iostream>
#include "../Element.h"
#include "attribute.hpp"

using namespace std;

typedef Element elementalType;

class Character{
    protected:
        string name;
        string team;
        elementalType type;
        Attribute stats;

        double calculatePower(double baseValue);

    public:
        void takeDamage(int damage);
        bool isAlive();
        Attribute getAttributes();
        elementalType getElementalType();
        void setElementalType(elementalType t) { type = t; }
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
