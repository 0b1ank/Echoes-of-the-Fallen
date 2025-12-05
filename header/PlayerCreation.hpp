#ifndef PLAYERCREATION_HPP
#define PLAYERCREATION_HPP

#include "PlayerClass.hpp"
#include "fighter/Knight.hpp"
#include "ranger/Ranger.hpp"
#include "mage/Sorcerer.hpp"
#include "Element.hpp"
#include <string>

class PlayerCreation {
public:
    PlayerCreation() = default;

    Player* createPlayer();  // NEW: Returns the correct subclass instance
    void setName(Player& player);
    void selectElement(Player& player);
};

#endif