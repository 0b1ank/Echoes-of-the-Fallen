#ifndef PLAYERCREATION_HPP
#define PLAYERCREATION_HPP

#include "Player.hpp"
#include <iostream>

class PlayerCreation {
public:
    void selectClass(Player& player) {
        
        std::cout << "[PlayerCreation Stub] selectClass called" << std::endl;
    }

    void selectElement(Player& player) {
        
        std::cout << "[PlayerCreation Stub] selectElement called" << std::endl;
    }
    
    void setName(Player& player) {
        
        std::cout << "[PlayerCreation Stub] setName called" << std::endl;
    }
};

#endif
