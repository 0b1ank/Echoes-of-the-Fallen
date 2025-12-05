#ifndef GAME_MANAGER_HPP
#define GAME_MANAGER_HPP

#include "PlayerClass.hpp"
#include "EnemyFactory.hpp"
#include "BattleSystem.hpp"
#include "RewardSystem.hpp"
#include "PlayerCreation.hpp"

class GameManager {
private:
    Player* player;
    BattleSystem* battleSystem;
    RewardSystem* rewardSystem;
    PlayerCreation* playerCreation;
    int currentLevel;

public:
    GameManager();
    ~GameManager();

    void startGame();
    void nextBattle();
    void gameOver();
    void endGame();
    
    int getCurrentLevel() const;
    Player* getPlayer() const;
};

#endif