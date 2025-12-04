#ifndef GAME_MANAGER_HPP
#define GAME_MANAGER_HPP

#include "Character.hpp"
#include "EnemyFactory.hpp"
#include "BattleSystem.hpp"

class GameManager
{
private:
    Character* player;
    EnemyFactory* enemyFactory;
    BattleSystem* battleSystem;
    int currentLevel;

public:
    GameManager();
    ~GameManager();

    void startGame();
    void nextBattle();
    void gameOver();
    void endGame();
    
    // Getter methods for testing
    int getCurrentLevel() const;
    Character* getPlayer() const;
    EnemyFactory* getEnemyFactory() const;
    BattleSystem* getBattleSystem() const;
};

#endif