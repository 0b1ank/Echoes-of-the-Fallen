#ifndef REWARDSYSTEM_HPP
#define REWARDSYSTEM_HPP

#include "PlayerClass.hpp"
#include "Enemy.hpp"

class RewardSystem {
public:
    RewardSystem() = default;
    void awardEchoes(Player& player, const Enemy& enemy);
    void upgradePlayer(Player& player);
};

#endif
