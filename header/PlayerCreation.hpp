#ifndef PLAYERCREATION_HPP
#define PLAYERCREATION_HPP

#include "PlayerClass.hpp"
#include "Knight.hpp"
#include "Ranger.hpp"
#include "Sorcerer.hpp"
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