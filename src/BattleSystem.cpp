#include "BattleSystem.hpp"
#include "AsciiArt.hpp"
#include "Input.hpp"
#include <cstdlib>
#include <iostream>

using std::cout;

namespace {

const char* const RULE = "==============================================\n";
const char* const STATUS_RULE = "========================================\n";
const char* const STATUS_DIVIDER = "----------------------------------------\n";

void printVitals(const Character& c) {
    const Attribute& s = c.getAttributes();
    cout << "   HP: " << s.getHealth() << "/" << s.getMaxHealth();
    cout << " | Energy: " << s.getEnergy() << "/" << s.getMaxEnergy() << "\n";
}

} // namespace

BattleSystem::BattleSystem(Character* p, Character* e) : player(p), enemy(e) {}

void BattleSystem::startBattle() {
    AsciiArt::printEnemy(enemy->getName());

    cout << "\n" << RULE;
    cout << "A " << enemy->getName() << " appears!\n";
    cout << "Element: " << enemy->getElement().getType() << "\n";
    cout << RULE;
    battleLoop();
}

void BattleSystem::battleLoop() {
    while (player->isAlive() && enemy->isAlive() && !std::cin.eof()) {
        turnCount++;

        printStatus();
        playerTurn();
        if (checkVictory()) break;

        enemyTurn();
        if (checkVictory()) break;

        player->clearDefenseBuff();
        enemy->clearDefenseBuff();
    }

    player->clearDefenseBuff();
    enemy->clearDefenseBuff();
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
    while (true) {
        cout << "\n--- PLAYER TURN " << turnCount << " ---\n";
        cout << "Choose an action:\n";
        cout << "1 - Attack\n";
        cout << "2 - Defend (Costs " << Combat::DEFEND_COST << " energy)\n";
        cout << "3 - Heal (Costs " << Combat::HEAL_COST << " energy)\n";
        cout << "4 - Rest (Recover " << Combat::REST_GAIN << " energy)\n";
        cout << "> ";

        int choice;
        if (!Input::readInt(choice)) {
            if (std::cin.eof()) return;
            cout << "❌ Invalid input! Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                if (attackMenu()) return;
                break;  // backed out: show the menu again
            case 2:
                defend();
                return;
            case 3:
                heal();
                return;
            case 4:
                rest();
                return;
            default:
                cout << "❌ Invalid choice. You hesitate and lose your turn.\n";
                return;
        }
    }
}

bool BattleSystem::canAfford(int cost, const char* action) {
    int energy = player->getAttributes().getEnergy();
    if (energy >= cost) return true;

    cout << "\n❌ Not enough energy " << action << "! (Need " << cost << ", have " << energy << ")\n";
    return false;
}

void BattleSystem::defend() {
    if (!canAfford(Combat::DEFEND_COST, "to defend")) {
        cout << "You lose your turn...\n";
        return;
    }

    player->defend();
    cout << "\n🛡️ You raise your guard, defense increased until the end of this turn!\n";
}

void BattleSystem::heal() {
    if (!canAfford(Combat::HEAL_COST, "to heal")) {
        cout << "You lose your turn...\n";
        return;
    }

    int amount = player->healAmount();
    player->heal();
    cout << "\n💚 You healed yourself for " << amount << " HP!\n";
}

void BattleSystem::rest() {
    player->rest();
    cout << "\n⚡ You rest and regain " << Combat::REST_GAIN << " energy!\n";
}

void BattleSystem::enemyTurn() {
    cout << "\n--- ENEMY TURN ---\n";

    const Attribute& stats = enemy->getAttributes();
    bool lowHealth = stats.getHealth() < stats.getMaxHealth() * 0.3;

    // When badly hurt, the enemy heals half the time (if it can afford to).
    if (lowHealth && stats.getEnergy() >= Combat::HEAL_COST && std::rand() % 2 == 0) {
        enemy->heal();
        cout << enemy->getName() << " heals itself.\n";
    } else {
        AttackData atk;
        // 40% chance to use a special attack when it can afford one.
        if (stats.getEnergy() >= Combat::SPECIAL_COST && std::rand() % 100 < 40) {
            atk = enemy->specialAttack();
            cout << "💥 " << enemy->getName() << " performs a SPECIAL ATTACK!\n";
        } else {
            atk = enemy->attack();
            cout << enemy->getName() << " performs a normal attack!\n";
        }

        int dmg = calculateDamage(atk, player->getElement());
        player->takeDamage(dmg);
        cout << "You take " << dmg << " damage!\n";
    }

    cout << "\nPress Enter to continue...";
    Input::waitForEnter();
}

int BattleSystem::calculateDamage(const AttackData& atk, const Element& defenderElement) {
    double multiplier = atk.element.getDamageMultiplier(defenderElement);

    if (multiplier > 1.0) {
        cout << "🔥 It's SUPER EFFECTIVE! (x" << multiplier << " damage)\n";
    } else if (multiplier < 1.0) {
        cout << "🛡️ It's not very effective... (x" << multiplier << " damage)\n";
    }

    return static_cast<int>(atk.damage * multiplier);
}

bool BattleSystem::attackMenu() {
    while (true) {
        int damage = player->getAttributes().getDamage();

        cout << "\n=== ATTACK MENU ===\n";
        cout << "Your element: " << player->getElement().getType() << "\n";
        cout << "Enemy element: " << enemy->getElement().getType() << "\n";
        cout << "1 - Neutral Attack (Costs " << Combat::ATTACK_COST << " energy, deals " << damage << " damage)\n";
        cout << "2 - Special Attack (Costs " << Combat::SPECIAL_COST << " energy, deals up to " << damage * 2 << " damage)\n";
        cout << "3 - Back\n";
        cout << "> ";

        int choice;
        if (!Input::readInt(choice)) {
            if (std::cin.eof()) return false;
            cout << "❌ Invalid input! Enter 1, 2, or 3.\n";
            continue;
        }

        if (choice == 3) return false;

        if (choice == 1) {
            if (!canAfford(Combat::ATTACK_COST, "for neutral attack")) {
                cout << "Use Rest to recover energy!\n";
                continue;
            }
            cout << "\n⚔️ " << player->getName() << " performs a Neutral Attack!\n";
            resolvePlayerAttack(player->attack());
            return true;
        }

        if (choice == 2) {
            if (!canAfford(Combat::SPECIAL_COST, "for special attack")) {
                cout << "Use Rest to recover energy or use Neutral Attack!\n";
                continue;
            }
            cout << "\n💥 " << player->getName() << " performs a Special Attack!\n";
            resolvePlayerAttack(player->specialAttack());
            return true;
        }

        cout << "❌ Invalid choice! Enter 1, 2, or 3.\n";
    }
}

void BattleSystem::resolvePlayerAttack(const AttackData& atk) {
    int dmg = calculateDamage(atk, enemy->getElement());
    enemy->takeDamage(dmg);
    cout << "💢 You dealt " << dmg << " damage!\n";

    if (atk.isSiphon) {
        int healAmount = dmg / 2;
        player->restoreHealth(healAmount);
        cout << "✨ Siphon: You absorbed " << healAmount << " health!\n";
    }

    if (atk.isBullseye) {
        cout << "🎯 Bullseye: Critical Hit!\n";
    }
}

void BattleSystem::printStatus() {
    cout << "\n" << STATUS_RULE;
    cout << "⚔️  " << player->getName() << " (You)\n";
    printVitals(*player);
    cout << "   Element: " << player->getElement().getType();
    cout << " | Damage: " << player->getAttributes().getDamage() << "\n";
    cout << STATUS_DIVIDER;
    cout << "👾 " << enemy->getName() << " (Enemy)\n";
    printVitals(*enemy);
    cout << "   Element: " << enemy->getElement().getType() << "\n";
    cout << STATUS_RULE;
}
