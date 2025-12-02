#include "../header/gameManager.hpp"
#include <iostream>

GameManager::GameManager() {
    player = new Player();
    enemyFactory = new EnemyFactory();
    rewardSystem = new RewardSystem();
    playerCreation = new PlayerCreation();
    currentLevel = 1;
    battleSystem = nullptr;
}

GameManager::~GameManager() {
    delete player;
    delete enemyFactory;
    delete rewardSystem;
    delete playerCreation;
    if (battleSystem) {
        delete battleSystem;
    }
}

void GameManager::startGame() {
    // Print intro
    std::cout << "Echoes of the Fallen" << std::endl;
    std::cout << "Long ago, the gods created six elemental realms to balance existence." << std::endl;
    std::cout << "But when one god tried to claim them all, the balance shattered — the divine fell," << std::endl;
    std::cout << "their echoes twisting into mortal races. Now, centuries later," << std::endl;
    std::cout << "fragments of those echoes reawaken within new heroes: the Swordsman, Archer, and Mage." << std::endl;
    std::cout << "\nYou are one of these heroes. Your journey begins now." << std::endl;

    playerCreation->selectClass(*player);
    playerCreation->selectElement(*player);
    playerCreation->setName(*player);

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
            std::cout << "\n[Level 1] You enter the outskirts of the corrupted forest. A weak goblin blocks your path." << std::endl;
            break;
        case 2:
            std::cout << "\n[Level 2] Deeper into the woods, you find a goblin camp. The enemies are stronger here." << std::endl;
            break;
        case 3:
            std::cout << "\n[Level 3] You have cleared the camp, but the leader awaits. Prepare yourself." << std::endl;
            break;
        case 4:
            std::cout << "\n[Level 4] Leaving the forest, you enter the ruins. Ancient guardians stir." << std::endl;
            break;
        case 5:
            std::cout << "\n[Level 5] You are close to the source of the corruption. One last guard stands in your way." << std::endl;
            break;
        case 6:
            std::cout << "\n[BOSS BATTLE] You have reached the heart of the corruption. The Fallen One rises to meet you!" << std::endl;
            break;
    }

    std::cout << "Starting Level " << currentLevel << " Battle!" << std::endl;
    
    Enemy* enemy = enemyFactory->generateEnemy(currentLevel);
    
    if (battleSystem) {
        delete battleSystem;
    }
    battleSystem = new BattleSystem(player, enemy);
    
    battleSystem->attackMenu();

    if (player->isAlive()) {
        std::cout << "Enemy Defeated!" << std::endl;
        rewardSystem->awardEchoes(*player);
        currentLevel++;
        
        std::cout << "Press Enter to continue to the next battle...";
        std::cin.ignore();
        std::cin.get();
        
        nextBattle();
    } else {
        gameOver();
    }
    
    delete enemy;
}

void GameManager::gameOver() {
    std::cout << "Game Over. You have fallen." << std::endl;
    
    char choice;
    std::cout << "Do you want to restart? (y/n): ";
    std::cin >> choice;
    
    if (choice == 'y' || choice == 'Y') {
        std::cout << "Restarting game..." << std::endl;
        
        // Reset Player
        delete player;
        player = new Player();
        
        // Reset Level
        currentLevel = 1;
        
        // Restart
        startGame();
    } else {
        std::cout << "Thanks for playing!" << std::endl;
    }
}

void GameManager::endGame() {
    std::cout << "\n==============================================" << std::endl;
    std::cout << "CONGRATULATIONS!" << std::endl;
    std::cout << "You have defeated The Fallen One and restored balance to the realms." << std::endl;
    std::cout << "Your name will be echoed through eternity." << std::endl;
    std::cout << "==============================================" << std::endl;
    
    char choice;
    std::cout << "Do you want to play again? (y/n): ";
    std::cin >> choice;
    
    if (choice == 'y' || choice == 'Y') {
        std::cout << "Restarting game..." << std::endl;
        
        delete player;
        player = new Player();
        currentLevel = 1;
        startGame();
    } else {
        std::cout << "Thanks for playing!" << std::endl;
    }
}
