#include <iostream>
#include <string>s

#include "GameManager.h"

using namespace std;

GameManager::GameManager() {
    player = nullptr;
    enemyFactory = new EnemyFactory();
    battleSystem = new BattleSystem();
    echoes = 0;
    currentLevel = 1;
}

GameManager::~GameManager() {
    delete player;
    delete enemyFactory;
    delete battleSystem;
}

int GameManager::getEchoes() const {
    return echoes;
}

int GameManager::getCurrentLevel() const {
    return currentLevel;
}

int GameManager::getVictoriesInRow() const {
    return victoriesInRow;
}

Character* GameManager::getPlayer() const {
    return player;
}

void GameManager::startGame() {
    cout << "==============================" << endl;
    cout << "     ECHOES OF THE FALLEN     " << endl;
    cout << "==============================" << endl;
    cout << endl;
    cout << "Welcome, warrior!" << endl;
    cout << "As a new warrior, you are able to journey through the goblin castle, " << endl;
    cout << "fighting off the different goblin monsters with unique elemental powers, " << endl;
    cout << "and end their whole regime once and for all" << endl;
    cout << endl;

    string playerName;
    cout << "Enter your character's name: ";
    getline(cin, playerName);
    player = new Player(playerName);
    player->setName(playerName);
    player->setLevel(1);
    player->setHealth(100);
    player->setTeam("Player");

    cout << endl;
    cout << "Welcome, " << playerName << "! Your journey begins now!" << endl;
}
