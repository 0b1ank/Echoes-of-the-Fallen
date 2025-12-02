#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "Character.hpp"
#include <string>

class Player : public Character {
public:
    Player() : Character() {}
    
    Player(const std::string& name, const Element& element, const Attribute& attributes) 
        : Character(name, element, attributes) {}

    void addEchoes(int amount) {    }
    void spendEchoes(int points) {    }
    int getEchoes() const { return 0; }

    void setSubClass(const std::string& sub) {    }
    std::string getSubClass() const { return ""; }
};

#endif
