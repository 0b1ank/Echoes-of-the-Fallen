#include "../header/BattleSystem.hpp"
#include <iostream>
#include <limits>
#include <algorithm>

using namespace std;

BattleSystem::BattleSystem(Character* p, Character* e) {
    player = p;
    enemy = e;
}

void BattleSystem::startBattle() {
    cout << "\nA " << enemy->getName() << " appears!\n";
    battleLoop();
}

// Main battle loop
void BattleSystem::battleLoop() {
    while (player->isAlive() && enemy->isAlive()) {

        printStatus();
        playerTurn();

        if (!enemy->isAlive()) break;

        enemyTurn();
    }

    // Victory / Defeat UI
    if (player->isAlive()) {
        cout << "\n=== VICTORY! ===\n";
    } else {
        cout << "\n=== DEFEAT... ===\n";
    }
}

// Player Turn
void BattleSystem::playerTurn() {
    cout << "\n--- PLAYER TURN ---\n";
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
            cout << "\nYou raise your guard.\n";
            break;

        case 3:
            player->heal();
            cout << "\nYou healed yourself.\n";
            break;

        case 4:
            player->rest();
            cout << "\nYou regain some energy.\n";
            break;

        default:
            cout << "Invalid choice. You hesitate and lose your turn.\n";
            break;
    }
}


// Enemy Turn
void BattleSystem::enemyTurn() {
    cout << "\n--- ENEMY TURN ---\n";

    int hp = enemy->getAttributes().getHealth();
    int max = enemy->getAttributes().getMaxHealth();
    AttackData atk;

    // Heal if low
    if (hp < max * 0.3) {
        if (rand() % 2 == 0) {
            enemy->heal();
            cout << enemy->getName() << " heals itself.\n";
            return;
        }
    }

    // Otherwise choose attack
    int choice = rand() % 100;
    if (choice < 70) atk = enemy->attack();        // neutral
    else atk = enemy->specialAttack();             // special

    int dmg = calculateDamage(atk, player->getElement());
    player->takeDamage(dmg);

    cout << enemy->getName() << " deals " << dmg << " damage!\n";

    cout << "\nPress enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}


// Damage calculation based on element multipliers
int BattleSystem::calculateDamage(const AttackData& atk, const Element& defenderElement) {
    double multiplier = atk.element.getDamageMultiplier(defenderElement);
    return static_cast<int>(atk.damage * multiplier);
}


// Attack Menu
void BattleSystem::attackMenu() {
    int choice;
    bool valid = false;

    while (!valid) {
        cout << "\n=== ATTACK MENU ===\n";
        cout << "1 - Neutral Attack\n";
        cout << "2 - Special Attack\n";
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
            cout << "You siphoned " << healAmount << " health!\n";
        }
    }
}


// Print status of Battle
void BattleSystem::printStatus() {
    cout << "\n==============================\n";
    cout << "Player HP: " << player->getAttributes().getHealth()
         << " | Energy: " << player->getAttributes().getEnergy() << endl;
    cout << "Enemy  HP: " << enemy->getAttributes().getHealth() << endl;
    cout << "==============================\n";
}
