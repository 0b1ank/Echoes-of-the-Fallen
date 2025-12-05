#ifndef KNIGHT_HPP
#define KNIGHT_HPP

#include "PlayerClass.hpp"

class Knight : public Player {
private:
    bool resilience;

public:
    Knight();
    
    void rollForResilience();
    bool hasResilience();
    void takeDamage(int damage) override;
};

#endif