#include "battleSystem.hpp"
#include <iostream>
#include <limits>

using namespace std;

BattleSystem::BattleSystem(Character* p, Character* e) {
    player = p;
    enemy = e;
}

void BattleSystem::attackMenu() {
    int choice;
    bool validInput = false;
    
    while (!validInput) {
        cout << "\n=== ATTACK MENU ===" << endl;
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
        
        if (choice == 1) {
            cout << player->getName() << " performs a Neutral Attack!" << endl;
            player->attack(*enemy, 20);
            validInput = true;
            
        } else if (choice == 2) {
            // Special attack - using placeholder values
            cout << player->getName() << " performs a Special Attack!" << endl;
            player->specialAttack(*enemy, 30, 20);
            validInput = true;
            
        } else {
            cout << "Invalid choice! Please enter 1 or 2." << endl;
        }
    }
    
    cout << enemy->getName() << " took damage!" << endl;
}