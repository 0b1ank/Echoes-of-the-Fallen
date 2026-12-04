#include "GameManager.hpp"
#include "AsciiArt.hpp"
#include "BattleSystem.hpp"
#include "EnemyFactory.hpp"
#include "Input.hpp"
#include <iostream>

using std::cin;
using std::cout;

namespace {

const char* const RULE = "==============================================\n";

struct Stage {
    const char* heading;
    const char* text;
};

// Indexed by level - 1; the last entry is the boss stage.
const Stage STAGES[EnemyFactory::BOSS_STAGE] = {
    {"STAGE 1", "You enter the outskirts of the corrupted forest. A weak goblin blocks your path."},
    {"STAGE 2", "Deeper into the woods, you find a goblin camp. The enemies are stronger here."},
    {"STAGE 3", "You have cleared the camp, but the leader awaits. Prepare yourself."},
    {"STAGE 4", "Leaving the forest, you enter the ruins. Ancient guardians stir."},
    {"STAGE 5", "You are close to the source of the corruption. One last guard stands in your way."},
    {"FINAL BATTLE", "You have reached the heart of the corruption. The Fallen One rises to meet you!"},
};

bool isYes(char c) {
    return c == 'y' || c == 'Y';
}

} // namespace

void GameManager::printIntro() {
    cout << "\n\n";
    AsciiArt::printTitle();
    cout << "\n";
    cout << "Long ago, the gods created six elemental realms to balance existence.\n";
    cout << "But when one god tried to claim them all, the balance shattered — the divine fell,\n";
    cout << "their echoes twisting into mortal races. Now, centuries later,\n";
    cout << "fragments of those echoes reawaken within new heroes: the Knight, Ranger, and Sorcerer.\n";
    cout << "\nYou are one of these heroes. Your journey begins now.\n\n";
}

void GameManager::startGame() {
    while (true) {
        printIntro();

        player = playerCreation.createPlayer();

        cout << "\n" << RULE;
        cout << "Your adventure begins...\n";
        cout << RULE;

        while (currentLevel <= EnemyFactory::BOSS_STAGE && player->isAlive() && !cin.eof()) {
            nextBattle();
        }

        if (cin.eof()) return;

        if (player->isAlive()) {
            endGame();
        } else {
            gameOver();
        }

        if (!askPlayAgain()) break;

        cout << "\nRestarting game...\n\n";
        currentLevel = 1;
    }

    cout << "\nThanks for playing Echoes of the Fallen!\n";
}

void GameManager::printStageText(int level) {
    if (level < 1 || level > EnemyFactory::BOSS_STAGE) return;

    const Stage& stage = STAGES[level - 1];
    cout << "\n=== " << stage.heading << " ===\n";
    cout << stage.text << "\n";
}

void GameManager::nextBattle() {
    if (!player->isAlive() || currentLevel > EnemyFactory::BOSS_STAGE) return;

    printStageText(currentLevel);

    std::unique_ptr<Enemy> enemy(EnemyFactory::generateEnemy(currentLevel));
    BattleSystem(player.get(), enemy.get()).startBattle();

    if (!player->isAlive() || enemy->isAlive()) return;

    cout << "\n=== VICTORY! ===\n";
    cout << "Enemy Defeated!\n";

    rewardSystem.awardEchoes(*player, *enemy);
    offerUpgrade();
}

void GameManager::offerUpgrade() {
    char upgradeChoice;
    cout << "\nWould you like to upgrade your stats? (y/n): ";
    cin >> upgradeChoice;
    if (cin.eof()) return;

    if (isYes(upgradeChoice)) {
        rewardSystem.upgradePlayer(*player);
    }

    currentLevel++;

    cout << "\nPress Enter to continue...";
    Input::waitForEnter();
}

void GameManager::gameOver() {
    cout << "\n";
    AsciiArt::printDefeat();
    cout << "\n" << RULE;
    cout << "           GAME OVER\n";
    cout << RULE;
    cout << "You have fallen. The corruption spreads...\n\n";
}

void GameManager::endGame() {
    cout << "\n";
    AsciiArt::printVictory();
    cout << "\n" << RULE;
    cout << "         CONGRATULATIONS!\n";
    cout << RULE;
    cout << "You have defeated The Fallen One and restored balance to the realms.\n";
    cout << "Your name will be echoed through eternity.\n";
    cout << "\n         " << player->getName() << ", Hero of the Six Realms\n";
    cout << RULE << "\n";
}

bool GameManager::askPlayAgain() {
    char choice;
    cout << "Do you want to play again? (y/n): ";
    cin >> choice;
    return !cin.eof() && isYes(choice);
}
