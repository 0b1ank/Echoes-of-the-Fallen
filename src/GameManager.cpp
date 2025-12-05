#include "../header/GameManager.hpp"
#include <iostream>

GameManager::GameManager() {
    player = nullptr;  // CHANGED: Start with nullptr
    rewardSystem = new RewardSystem();
    playerCreation = new PlayerCreation();
    currentLevel = 1;
    battleSystem = nullptr;
}

GameManager::~GameManager() {
    if (player) delete player;
    delete rewardSystem;
    delete playerCreation;
    if (battleSystem) {
        delete battleSystem;
    }
}

void GameManager::startGame() {
    // Print intro
    std::cout << "\n\n";
    std::cout << "==============================================\n";
    std::cout << "       ECHOES OF THE FALLEN\n";
    std::cout << "==============================================\n\n";
    std::cout << "Long ago, the gods created six elemental realms to balance existence.\n";
    std::cout << "But when one god tried to claim them all, the balance shattered — the divine fell,\n";
    std::cout << "their echoes twisting into mortal races. Now, centuries later,\n";
    std::cout << "fragments of those echoes reawaken within new heroes: the Knight, Ranger, and Sorcerer.\n";
    std::cout << "\nYou are one of these heroes. Your journey begins now.\n\n";

    // Delete old player if restarting
    if (player) {
        delete player;
    }
    
    // Create player using PlayerCreation - returns Knight/Ranger/Sorcerer
    player = playerCreation->createPlayer();
    player->setTeam("Hero");

    std::cout << "\n==============================================\n";
    std::cout << "Your adventure begins...\n";
    std::cout << "==============================================\n";

    nextBattle();
}

void GameManager::nextBattle() {
    if (!player->isAlive()) {
        gameOver();
        return;
    }

    if (currentLevel > 6) {
        endGame();
        return;
    }

    // Story Text
    switch(currentLevel) {
        case 1:
            std::cout << "\n=== STAGE 1 ===\n";
            std::cout << "You enter the outskirts of the corrupted forest. A weak goblin blocks your path.\n";
            break;
        case 2:
            std::cout << "\n=== STAGE 2 ===\n";
            std::cout << "Deeper into the woods, you find a goblin camp. The enemies are stronger here.\n";
            break;
        case 3:
            std::cout << "\n=== STAGE 3 ===\n";
            std::cout << "You have cleared the camp, but the leader awaits. Prepare yourself.\n";
            break;
        case 4:
            std::cout << "\n=== STAGE 4 ===\n";
            std::cout << "Leaving the forest, you enter the ruins. Ancient guardians stir.\n";
            break;
        case 5:
            std::cout << "\n=== STAGE 5 ===\n";
            std::cout << "You are close to the source of the corruption. One last guard stands in your way.\n";
            break;
        case 6:
            std::cout << "\n=== FINAL BATTLE ===\n";
            std::cout << "You have reached the heart of the corruption. The Fallen One rises to meet you!\n";
            break;
    }
    
    Enemy* enemy = EnemyFactory::generateEnemy(currentLevel);
    
    if (battleSystem) {
        delete battleSystem;
    }
    battleSystem = new BattleSystem(player, enemy);
    
    battleSystem->startBattle();

    if (player->isAlive()) {
        std::cout << "\n=== VICTORY! ===\n";
        std::cout << "Enemy Defeated!\n";
        
        // Award echoes
        rewardSystem->awardEchoes(*player, *enemy);
        
        // Offer upgrade
        char upgradeChoice;
        std::cout << "\nWould you like to upgrade your stats? (y/n): ";
        std::cin >> upgradeChoice;
        if (std::cin.eof()) {
            delete enemy;
            return; // Exit on EOF
        }

        
        if (upgradeChoice == 'y' || upgradeChoice == 'Y') {
            rewardSystem->upgradePlayer(*player);
        }
        
        currentLevel++;
        
        std::cout << "\nPress Enter to continue...";
        if (std::cin.eof()) {
            delete enemy; 
            return;
        }
        std::cin.ignore();
        if (std::cin.eof()) {
            delete enemy;
            return;
        }
        std::cin.get();

        
        nextBattle();
    } else {
        gameOver();
    }
    
    delete enemy;
}

void GameManager::gameOver() {
    std::cout << "\n==============================================\n";
    std::cout << "           GAME OVER\n";
    std::cout << "==============================================\n";
    std::cout << "You have fallen. The corruption spreads...\n\n";
    
    char choice;
    std::cout << "Do you want to restart? (y/n): ";
    std::cin >> choice;
    if (std::cin.eof()) return; // Exit on EOF

    
    if (choice == 'y' || choice == 'Y') {
        std::cout << "\nRestarting game...\n\n";
        
        // Reset level counter
        currentLevel = 1;
        
        // Restart creates new player
        startGame();
    } else {
        std::cout << "\nThanks for playing Echoes of the Fallen!\n";
    }
}

void GameManager::endGame() {
    std::cout << "\n==============================================\n";
    std::cout << "         CONGRATULATIONS!\n";
    std::cout << "==============================================\n";
    std::cout << "You have defeated The Fallen One and restored balance to the realms.\n";
    std::cout << "Your name will be echoed through eternity.\n";
    std::cout << "\n         " << player->getName() << ", Hero of the Six Realms\n";
    std::cout << "==============================================\n\n";
    
    char choice;
    std::cout << "Do you want to play again? (y/n): ";
    std::cin >> choice;
    if (std::cin.eof()) return; // Exit on EOF

    
    if (choice == 'y' || choice == 'Y') {
        std::cout << "\nRestarting game...\n\n";
        
        currentLevel = 1;
        startGame();
    } else {
        std::cout << "\nThanks for playing Echoes of the Fallen!\n";
    }
}

int GameManager::getCurrentLevel() const {
    return currentLevel;
}

Player* GameManager::getPlayer() const {
    return player;
}