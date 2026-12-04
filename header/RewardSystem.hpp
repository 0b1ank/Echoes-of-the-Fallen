#ifndef REWARDSYSTEM_HPP
#define REWARDSYSTEM_HPP

#include "PlayerClass.hpp"
#include "Enemy.hpp"

class RewardSystem {
public:
    void awardEchoes(Player& player, const Enemy& enemy);
    // Lets the player spend echoes on one stat, one point per echo.
    void upgradePlayer(Player& player);
};

#endif
