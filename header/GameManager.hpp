#ifndef GAME_MANAGER_HPP
#define GAME_MANAGER_HPP

#include "PlayerClass.hpp"
#include "PlayerCreation.hpp"
#include "RewardSystem.hpp"
#include <memory>

// Owns the player and runs the stage sequence, restarting on request.
class GameManager {
public:
    GameManager() = default;

    void startGame();
    // Plays the current stage; advances the level if the player wins.
    void nextBattle();
    void gameOver();
    void endGame();

    int getCurrentLevel() const { return currentLevel; }
    Player* getPlayer() const { return player.get(); }

private:
    std::unique_ptr<Player> player;
    RewardSystem rewardSystem;
    PlayerCreation playerCreation;
    int currentLevel = 1;

    void printIntro();
    void printStageText(int level);
    void offerUpgrade();
    bool askPlayAgain();
};

#endif
