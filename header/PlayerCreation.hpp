#ifndef PLAYERCREATION_HPP
#define PLAYERCREATION_HPP

#include "PlayerClass.hpp"
#include "Element.hpp"
#include <string>

class PlayerCreation {
public:
    PlayerCreation() = default;

    void setName(Player& player);
    void selectClass(Player& player);
    void selectElement(Player& player);
};

#endif
