#ifndef SORCERER_HPP
#define SORCERER_HPP

#include "PlayerClass.hpp"

class Sorcerer : public Player {
private:
    bool siphon;

public:
    Sorcerer();
    
    void rollForSiphon();
    bool hasSiphon();
    AttackData attack() override;
};

#endif