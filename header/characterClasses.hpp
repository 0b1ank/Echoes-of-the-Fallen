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

        double calculatePower(double baseValue);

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
        void attack(Character &target, int damage);
        void specialAttack(Character &target, int baseDamage, int energyCost);
        void defend(int baseDefense);
        void heal(int baseHeal);
        void rest(int baseEnergyGain);
};

#endif
