#ifndef SORCERER_HPP
#define SORCERER_HPP

#include "../PlayerClass.hpp"

// Siphon: 25% chance for a normal attack to heal for half the damage dealt.
class Sorcerer : public Player {
public:
    static constexpr int SIPHON_CHANCE = 25;

    Sorcerer();
    AttackData attack() override;
};

#endif
