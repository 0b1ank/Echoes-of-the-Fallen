#ifndef RANGER_HPP
#define RANGER_HPP

#include "../PlayerClass.hpp"

// Bullseye: 25% chance for a normal attack to deal double damage.
class Ranger : public Player {
public:
    static constexpr int BULLSEYE_CHANCE = 25;

    Ranger();
    AttackData attack() override;
};

#endif
