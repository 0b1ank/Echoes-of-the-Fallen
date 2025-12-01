#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include "characterClasses.hpp"
#include "Enemy.hpp"
#include "battleSystem.hpp"
#include "../Element.h"

#include <string>

class GameManager {
    private:
        Player* player;
        EnemyFactory* enemyFactory;
        BattleSystem* battleSystem;
        int echoes;
        int currentLevel;
        int victoriesInRow;

    public:
        GameManager();
        ~GameManager();

        // Game flow methods
        void startGame();
        void selectClass();
        void selectElement();
        void nextBattle();
        void awardEchoes(int enemyRank);
        void upgradeMenu();
        void gameOver();

        // Getters
        int getEchoes() const;
        int getCurrentLevel() const;
        int getVictoriesInRow() const
        Character* getPlayer() const;

};

#endif // GAMEMANAGER_H