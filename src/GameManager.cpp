#include <iostream>
#include <string>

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

void GameManager::selectClass() {
    cout << "Select your class:" << endl;
    cout << "1 - Knight" << endl;
    cout << "2 - Ranger" << endl;
    cout << "3 - Sorcerer" << endl;
    cout << "Enter choice (1-3): ";

    int choice;
    cin >> choice;
    cin.ignore();

    Attribute stats;

    switch(choice) {
        case 1:
            cout << endl;
            cout << "You have chosen the Knight class!" << endl;
            cout << "Knights have high health and defense." << endl;
            stats = Attribute(120, 15, 25, 8, 100);
            break;
        case 2:
            cout << endl;
            cout << "You have chosen the Ranger class!" << endl;
            cout << "Rangers have balanced stats with high agility." << endl;
            stats = Attribute(100, 10, 30, 12, 100);
            break;
        case 3:
            cout << endl;
            cout << "You have chosen the Sorcerer class!" << endl;
            cout << "Sorcerers have high damage and energy." << endl;
            stats = Attribute(120, 15, 25, 8, 100);
            break;
    }

    cout << endl;
}

void GameManager::selectElement() {
    cout << "Select you element" << endl;
    cout << "1 - Fire" << endl;
    cout << "2 - Water" << endl;
    cout << "3 - Earth" << endl;
    cout << "4 - Air" << endl;
    cout << "5 - Light" << endl;
    cout << "6 - Dark" << endl;
    cout << "Enter choice (1-6): ";

    int choice;
    cin >> choice;
    cin.ignore();

    Element playerElement;

    switch(choice) {
        case 1:
            playerElement.setFire();
            break;
        case 2:
            playerElement.setWater();
            break;
        case 3:
            playerElement.setEarth();
            break;
        case 4:
            playerElement.setAir();
            break;
        case 5:
            playerElement.setLight();
            break;
        case 6:
            playerElement.setDark();
            break;
        default:
            cout << "Invalid choice. Defaulting to Fire element." << endl;
            playerElement.setFire();
            break;
    }

    player->setElement(playerElement);

    cout << endl;
    cout << "You have chosen the " << playerElement.getType() << " element!" << endl;
    cout << "Strong against " << playerElement.getStrength() << endl;
    cout << "Weak against " << playerElement.getWeakness() << endl;
    cout << endl;
}
