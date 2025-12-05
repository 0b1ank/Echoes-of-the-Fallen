#ifndef RANGER_HPP
#define RANGER_HPP

#include "PlayerClass.hpp"

class Ranger : public Player {
private:
    bool bullseye;

public:
    Ranger();
    
    void rollForBullseye();
    bool hasBullseye();
    AttackData attack() override;
};

#endif