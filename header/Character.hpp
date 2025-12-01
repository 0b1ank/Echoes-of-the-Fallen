#ifndef CHARACTER_HPP
#define CHARACTER_HPP

#include <string>
#include "Attribute.hpp"
#include "Element.hpp"

class AttackData; // forward declaration

class Character {
protected:
    std::string name;
    Element element;
    Attribute stats;

public:
    Character() = default;
    Character(const std::string& name, const Element& element, const Attribute& stats);

    std::string getName() const;
    Element getElement() const;
    Attribute& getAttributes();  // return reference so BattleSystem can modify

    bool isAlive() const;

    virtual void takeDamage(int amount);
    
    virtual AttackData attack();
    virtual AttackData specialAttack();

    virtual void defend();  
    virtual void heal();
    virtual void rest();

    virtual ~Character() = default;
};

#endif
