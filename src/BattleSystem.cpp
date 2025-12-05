#include "../header/BattleSystem.hpp"
#include <iostream>
#include <limits>
#include <algorithm>

using namespace std;

BattleSystem::BattleSystem(Character* p, Character* e) {
    player = p;
    enemy = e;
    turnCount = 0;
}

void BattleSystem::startBattle() {
    cout << "\n==============================================\n";
    cout << "A " << enemy->getName() << " appears!\n";
    cout << "==============================================\n";
    battleLoop();
}

void BattleSystem::battleLoop() {
    while (player->isAlive() && enemy->isAlive()) {
        turnCount++;
        
        printStatus();
        playerTurn();

        if (checkVictory()) break;

        enemyTurn();
        
        if (checkVictory()) break;
    }
}

bool BattleSystem::checkVictory() {
    if (!enemy->isAlive()) {
        cout << "\n=== VICTORY! ===\n";
        cout << enemy->getName() << " has been defeated!\n";
        return true;
    }
    
    if (!player->isAlive()) {
        cout << "\n=== DEFEAT... ===\n";
        cout << "You have fallen in battle...\n";
        return true;
    }
    
    return false;
}

void BattleSystem::playerTurn() {
    cout << "\n--- PLAYER TURN " << turnCount << " ---\n";
    cout << "Choose an action:\n";
    cout << "1 - Attack\n";
    cout << "2 - Defend\n";
    cout << "3 - Heal\n";
    cout << "4 - Rest\n";
    cout << "> ";

    int choice;
    cin >> choice;

    switch (choice) {
        case 1:
            attackMenu();
            break;

        case 2:
            player->defend();
            cout << "\nYou raise your guard, increasing defense!\n";
            break;

        case 3: {
            // FIXED: Calculate heal amount before healing
            int currentEnergy = player->getAttributes().getEnergy();
            int maxEnergy = player->getAttributes().getMaxEnergy();
            int healAmount = (15 * currentEnergy) / maxEnergy;
            
            player->heal();
            cout << "\nYou healed yourself for " << healAmount << " HP!\n";
            break;
        }

        case 4:
            player->rest();
            cout << "\nYou rest and regain 20 energy.\n";
            break;

        default:
            cout << "Invalid choice. You hesitate and lose your turn.\n";
            break;
    }
}

void BattleSystem::enemyTurn() {
    cout << "\n--- ENEMY TURN ---\n";

    int hp = enemy->getAttributes().getHealth();
    int max = enemy->getAttributes().getMaxHealth();
    AttackData atk;

    if (hp < max * 0.3) {
        if (rand() % 2 == 0) {
            enemy->heal();
            cout << enemy->getName() << " heals itself.\n";
            return;
        }
    }

    int choice = rand() % 100;
    if (choice < 70) {
        atk = enemy->attack();
        cout << enemy->getName() << " performs a normal attack!\n";
    } else {
        atk = enemy->specialAttack();
        cout << enemy->getName() << " performs a SPECIAL ATTACK!\n";
    }

    int dmg = calculateDamage(atk, player->getElement());
    player->takeDamage(dmg);

    cout << enemy->getName() << " deals " << dmg << " damage!\n";

    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

int BattleSystem::calculateDamage(const AttackData& atk, const Element& defenderElement) {
    double multiplier = atk.element.getDamageMultiplier(defenderElement);
    int baseDamage = static_cast<int>(atk.damage * multiplier);
    
    if (multiplier > 1.0) {
        cout << "It's super effective! (x" << multiplier << ")\n";
    } else if (multiplier < 1.0) {
        cout << "It's not very effective... (x" << multiplier << ")\n";
    }
    
    return baseDamage;
}

void BattleSystem::attackMenu() {
    int choice;
    bool valid = false;

    while (!valid) {
        cout << "\n=== ATTACK MENU ===\n";
        cout << "1 - Neutral Attack (Low energy cost)\n";
        cout << "2 - Special Attack (High energy cost, scales with energy)\n";
        cout << "> ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Enter 1 or 2.\n";
            continue;
        }

        AttackData atk;
        if (choice == 1) {
            cout << player->getName() << " performs a Neutral Attack!\n";
            atk = player->attack();
            valid = true;

        } else if (choice == 2) {
            cout << player->getName() << " performs a Special Attack!\n";
            atk = player->specialAttack();
            valid = true;

        } else {
            cout << "Invalid choice! Enter 1 or 2.\n";
            continue;
        }

        int dmg = calculateDamage(atk, enemy->getElement());
        enemy->takeDamage(dmg);

        cout << "You dealt " << dmg << " damage!\n";

        if (atk.isSiphon) {
            int healAmount = dmg / 2;
            int currentHealth = player->getAttributes().getHealth();
            int maxHealth = player->getAttributes().getMaxHealth();
            int newHealth = std::min(currentHealth + healAmount, maxHealth);
            player->getAttributes().setHealth(newHealth);
            cout << "✨ You siphoned " << healAmount << " health!\n";
        }
        
        if (atk.isBullseye) {
            cout << "🎯 Critical Hit!\n";
        }
    }
}

void BattleSystem::printStatus() {
    cout << "\n========================================\n";
    cout << player->getName() << " (You)\n";
    cout << "  HP: " << player->getAttributes().getHealth() << "/" << player->getAttributes().getMaxHealth();
    cout << " | Energy: " << player->getAttributes().getEnergy() << "/" << player->getAttributes().getMaxEnergy() << "\n";
    cout << "  Element: " << player->getElement().getType() << "\n";
    cout << "----------------------------------------\n";
    cout << enemy->getName() << " (Enemy)\n";
    cout << "  HP: " << enemy->getAttributes().getHealth() << "/" << enemy->getAttributes().getMaxHealth() << "\n";
    cout << "  Element: " << enemy->getElement().getType() << "\n";
    cout << "========================================\n";
}
