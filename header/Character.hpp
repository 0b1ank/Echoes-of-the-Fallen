#ifndef CHARACTER_HPP
#define CHARACTER_HPP

#include <string>
#include "Attribute.hpp"
#include "Element.hpp"

class AttackData;

class Character {
protected:
    std::string name;
    std::string team;
    Element element;
    Attribute stats;

public:
    Character() = default;
    Character(const std::string& name, const std::string& team, const Element& element, const Attribute& attributes);

    std::string getName() const;
    std::string getTeam() const;
    Element getElement() const;
    Attribute& getAttributes();
    
    void setElement(Element e);
    void setTeam(const std::string& t);
    void setName(const std::string& n);  // ADDED: This was missing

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