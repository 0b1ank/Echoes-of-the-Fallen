#include "../header/BattleSystem.hpp"
#include <iostream>
#include <limits>
#include <algorithm>

using namespace std;

BattleSystem::BattleSystem(Character *p, Character *e)
{
    player = p;
    enemy = e;
    turnCount = 0;
}

void BattleSystem::startBattle()
{
    cout << "\n==============================================\n";
    cout << "A " << enemy->getName() << " appears!\n";
    cout << "Element: " << enemy->getElement().getType() << "\n";
    cout << "==============================================\n";
    battleLoop();
}

void BattleSystem::battleLoop()
{
    while (player->isAlive() && enemy->isAlive() && !cin.eof())
    {
        turnCount++;

        printStatus();
        playerTurn();

        if (checkVictory())
            break;

        enemyTurn();

        if (checkVictory())
            break;
    }
}

bool BattleSystem::checkVictory()
{
    if (!enemy->isAlive())
    {
        cout << "\n=== VICTORY! ===\n";
        cout << enemy->getName() << " has been defeated!\n";
        return true;
    }

    if (!player->isAlive())
    {
        cout << "\n=== DEFEAT... ===\n";
        cout << "You have fallen in battle...\n";
        return true;
    }

    return false;
}

void BattleSystem::playerTurn()
{
    bool turnActionCompleted = false;

    while (!turnActionCompleted)
    {
        cout << "\n--- PLAYER TURN " << turnCount << " ---\n";
        cout << "Choose an action:\n";
        cout << "1 - Attack\n";
        cout << "2 - Defend (Costs 8 energy)\n";
        cout << "3 - Heal (Costs 10 energy)\n";
        cout << "4 - Rest (Recover 30 energy)\n";
        cout << "> ";

        int choice;
        cin >> choice;

        if (cin.fail())
        {
            if (cin.eof())
            {
                turnActionCompleted = true; // Exit gracefully
                return;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "❌ Invalid input! Please enter a number.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            if (attackMenu())
            {
                turnActionCompleted = true;
            }
            break;

        case 2:
        {
            // FIXED: Check if enough energy
            if (player->getAttributes().getEnergy() < 8)
            {
                cout << "\n❌ Not enough energy to defend! (Need 8, have "
                     << player->getAttributes().getEnergy() << ")\n";
                cout << "You lose your turn...\n";
                turnActionCompleted = true;
                break;
            }
            player->defend();
            cout << "\n🛡️ You raise your guard, defense increased!\n";
            turnActionCompleted = true;
            break;
        }

        case 3:
        {
            // FIXED: Check if enough energy
            if (player->getAttributes().getEnergy() < 10)
            {
                cout << "\n❌ Not enough energy to heal! (Need 10, have "
                     << player->getAttributes().getEnergy() << ")\n";
                cout << "You lose your turn...\n";
                turnActionCompleted = true;
                break;
            }

            int currentEnergy = player->getAttributes().getEnergy();
            int maxEnergy = player->getAttributes().getMaxEnergy();
            int healAmount = (25 * currentEnergy) / maxEnergy;

            player->heal();
            cout << "\n💚 You healed yourself for " << healAmount << " HP!\n";
            turnActionCompleted = true;
            break;
        }

        case 4:
            player->rest();
            cout << "\n⚡ You rest and regain 30 energy!\n";
            turnActionCompleted = true;
            break;

        default:
            cout << "❌ Invalid choice. You hesitate and lose your turn.\n";
            turnActionCompleted = true;
            break;
        }
    }
}

void BattleSystem::enemyTurn()
{
    cout << "\n--- ENEMY TURN ---\n";

    int hp = enemy->getAttributes().getHealth();
    int max = enemy->getAttributes().getMaxHealth();
    AttackData atk;

    // Enemy heals if low HP and has energy
    if (hp < max * 0.3 && enemy->getAttributes().getEnergy() >= 10)
    {
        if (rand() % 2 == 0)
        {
            enemy->heal();
            cout << enemy->getName() << " heals itself.\n";

            cout << "\nPress Enter to continue...";
            if (cin.eof())
                return;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (cin.eof())
                return;
            cin.get();
            if (cin.eof())
                return;
            return;
        }
    }

    // Enemy chooses attack based on energy
    int currentEnergy = enemy->getAttributes().getEnergy();

    if (currentEnergy >= 15 && rand() % 100 < 40)
    {
        // 40% chance to use special if enough energy
        atk = enemy->specialAttack();
        cout << "💥 " << enemy->getName() << " performs a SPECIAL ATTACK!\n";
    }
    else
    {
        atk = enemy->attack();
        cout << enemy->getName() << " performs a normal attack!\n";
    }

    int dmg = calculateDamage(atk, player->getElement());
    player->takeDamage(dmg);

    cout << "You take " << dmg << " damage!\n";

    cout << "\nPress Enter to continue...";
    if (cin.eof())
        return;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (cin.eof())
        return;
    cin.get();
}

int BattleSystem::calculateDamage(const AttackData &atk, const Element &defenderElement)
{
    double multiplier = atk.element.getDamageMultiplier(defenderElement);
    int baseDamage = static_cast<int>(atk.damage * multiplier);

    if (multiplier > 1.0)
    {
        cout << "🔥 It's SUPER EFFECTIVE! (x" << multiplier << " damage)\n";
    }
    else if (multiplier < 1.0)
    {
        cout << "🛡️ It's not very effective... (x" << multiplier << " damage)\n";
    }

    return baseDamage;
}

bool BattleSystem::attackMenu()
{
    int choice;
    bool valid = false;

    while (!valid)
    {
        cout << "\n=== ATTACK MENU ===\n";
        cout << "Your element: " << player->getElement().getType() << "\n";
        cout << "Enemy element: " << enemy->getElement().getType() << "\n";
        cout << "1 - Neutral Attack (Costs 3 energy, deals " << player->getAttributes().getDamage() << " damage)\n";

        int specialDmg = player->getAttributes().getDamage() * 2;
        cout << "2 - Special Attack (Costs 15 energy, deals up to " << specialDmg << " damage)\n";
        cout << "3 - Back\n";
        cout << "> ";
        cin >> choice;

        if (cin.fail())
        {
            if (cin.eof())
                return false;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "❌ Invalid input! Enter 1, 2, or 3.\n";
            continue;
        }

        if (choice == 3)
        {
            return false;
        }

        AttackData atk;

        if (choice == 1)
        {
            // FIXED: Check energy for neutral attack
            if (player->getAttributes().getEnergy() < 3)
            {
                cout << "\n❌ Not enough energy for neutral attack! (Need 3, have "
                     << player->getAttributes().getEnergy() << ")\n";
                cout << "Use Rest to recover energy!\n";
                continue;
            }

            cout << "\n⚔️ " << player->getName() << " performs a Neutral Attack!\n";
            atk = player->attack();
            valid = true;
        }
        else if (choice == 2)
        {
            // FIXED: Check energy for special attack
            if (player->getAttributes().getEnergy() < 15)
            {
                cout << "\n❌ Not enough energy for special attack! (Need 15, have "
                     << player->getAttributes().getEnergy() << ")\n";
                cout << "Use Rest to recover energy or use Neutral Attack!\n";
                continue;
            }

            cout << "\n💥 " << player->getName() << " performs a Special Attack!\n";
            atk = player->specialAttack();
            valid = true;
        }
        else
        {
            cout << "❌ Invalid choice! Enter 1, 2, or 3.\n";
            continue;
        }

        int dmg = calculateDamage(atk, enemy->getElement());
        enemy->takeDamage(dmg);

        cout << "💢 You dealt " << dmg << " damage!\n";

        if (atk.isSiphon)
        {
            int healAmount = dmg / 2;
            int currentHealth = player->getAttributes().getHealth();
            int maxHealth = player->getAttributes().getMaxHealth();
            int newHealth = std::min(currentHealth + healAmount, maxHealth);
            player->getAttributes().setHealth(newHealth);
            cout << "✨ Siphon: You absorbed " << healAmount << " health!\n";
        }

        if (atk.isBullseye)
        {
            cout << "🎯 Bullseye: Critical Hit!\n";
        }
    }

    return true;
}

void BattleSystem::printStatus()
{
    cout << "\n========================================\n";
    cout << "⚔️  " << player->getName() << " (You)\n";
    cout << "   HP: " << player->getAttributes().getHealth() << "/" << player->getAttributes().getMaxHealth();
    cout << " | Energy: " << player->getAttributes().getEnergy() << "/" << player->getAttributes().getMaxEnergy() << "\n";
    cout << "   Element: " << player->getElement().getType();
    cout << " | Damage: " << player->getAttributes().getDamage() << "\n";
    cout << "----------------------------------------\n";
    cout << "👾 " << enemy->getName() << " (Enemy)\n";
    cout << "   HP: " << enemy->getAttributes().getHealth() << "/" << enemy->getAttributes().getMaxHealth();
    cout << " | Energy: " << enemy->getAttributes().getEnergy() << "/" << enemy->getAttributes().getMaxEnergy() << "\n";
    cout << "   Element: " << enemy->getElement().getType() << "\n";
    cout << "========================================\n";
}

int BattleSystem::getTurnCount() const
{
    return turnCount;
}