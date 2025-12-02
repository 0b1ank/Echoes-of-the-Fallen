#ifndef CHARACTER_HPP
#define CHARACTER_HPP

#include <string>
#include "Attribute.hpp"
#include "Element.hpp"

class AttackData;

class Character {
protected:
    std::string name;
    Element element;
    Attribute stats;

public:
    Character() = default;
    Character(const std::string& name, const Element& element, const Attribute& attributes);

    std::string getName() const;
    Element getElement() const;
    Attribute& getAttributes();
    void setElement(Element e);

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
