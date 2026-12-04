#ifndef KNIGHT_HPP
#define KNIGHT_HPP

#include "../PlayerClass.hpp"

// Resilience: 25% chance to halve incoming damage.
class Knight : public Player {
public:
    static constexpr int RESILIENCE_CHANCE = 25;

    Knight();
    void takeDamage(int damage) override;
};

#endif
