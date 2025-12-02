#include "../header/BattleSystem.hpp"
#include "../header/AttackData.hpp"
#include <iostream>
#include <limits>

using namespace std;

BattleSystem::BattleSystem(Character* p, Character* e) {
    player = p;
    enemy = e;
}

void BattleSystem::attackMenu() {
    while (player->isAlive() && enemy->isAlive()) {
        int choice;
        bool validInput = false;

        cout << "\n=== ATTACK MENU ===" << endl;
        cout << "Player HP: " << player->getAttributes().getHealth() << " | Enemy HP: " << enemy->getAttributes().getHealth() << endl;
        cout << "1 - Neutral Attack" << endl;
        cout << "2 - Special Attack" << endl;
        cout << "Choose your attack: ";
        
        cin >> choice;
        
        // Input validation
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter 1 or 2." << endl;
            continue;
        }
        
        validInput = false;
        if (choice == 1) {
            cout << player->getName() << " performs a Neutral Attack!" << endl;
            AttackData data = player->attack();
            double multiplier = data.element.getDamageMultiplier(enemy->getElement());
            int finalDamage = static_cast<int>(data.damage * multiplier);
            enemy->takeDamage(finalDamage);
            cout << "Dealt " << finalDamage << " damage to " << enemy->getName() << "!" << endl;
            
            if (data.isSiphon) {
                int healAmount = finalDamage / 2;
                player->getAttributes().setHealth(player->getAttributes().getHealth() + healAmount);
                cout << player->getName() << " siphoned " << healAmount << " health!" << endl;
            }
            validInput = true;
            
        } else if (choice == 2) {
            cout << player->getName() << " performs a Special Attack!" << endl;
            AttackData data = player->specialAttack();
            double multiplier = data.element.getDamageMultiplier(enemy->getElement());
            int finalDamage = static_cast<int>(data.damage * multiplier);
            enemy->takeDamage(finalDamage);
            cout << "Dealt " << finalDamage << " damage to " << enemy->getName() << "!" << endl;
            validInput = true;
            
        } else {
            cout << "Invalid choice! Please enter 1 or 2." << endl;
        }

        if (validInput) {
            // Enemy Turn
            if (enemy->isAlive()) {
                cout << "\n" << enemy->getName() << " attacks!" << endl;
                AttackData enemyData = enemy->attack();
                double enemyMultiplier = enemyData.element.getDamageMultiplier(player->getElement());
                int enemyDamage = static_cast<int>(enemyData.damage * enemyMultiplier);
                player->takeDamage(enemyDamage);
                cout << enemy->getName() << " dealt " << enemyDamage << " damage to you!" << endl;
            }
        }
    }
    
    if (!player->isAlive()) {
        cout << "You have been defeated!" << endl;
    } else {
        cout << "You defeated " << enemy->getName() << "!" << endl;
    }
}