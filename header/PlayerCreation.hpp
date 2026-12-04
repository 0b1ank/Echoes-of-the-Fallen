#ifndef PLAYERCREATION_HPP
#define PLAYERCREATION_HPP

#include "PlayerClass.hpp"
#include <memory>

// Walks the player through choosing a class, element and name.
class PlayerCreation {
public:
    // Returns a Knight, Ranger or Sorcerer; invalid choices fall back to Knight.
    std::unique_ptr<Player> createPlayer();
    void setName(Player& player);
    // Invalid choices fall back to Fire.
    void selectElement(Player& player);
};

#endif
