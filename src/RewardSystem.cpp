#include "RewardSystem.hpp"
#include <iostream>
#include <limits>

using std::cin;
using std::cout;

namespace {

struct UpgradeOption {
    const char* label;
    Stat stat;
};

const UpgradeOption UPGRADES[] = {
    {"Health", Stat::Health},
    {"Defense", Stat::Defense},
    {"Damage", Stat::Damage},
    {"Speed", Stat::Speed},
    {"Energy", Stat::Energy},
};
constexpr int UPGRADE_COUNT = sizeof(UPGRADES) / sizeof(UPGRADES[0]);

} // namespace

void RewardSystem::awardEchoes(Player& player, const Enemy& enemy) {
    int points = enemy.getRewardPoints();
    player.addEchoes(points);

    cout << "\nYou earned " << points << " echoes!\n";
    cout << "Total Echoes: " << player.getEchoes() << "\n";
}

void RewardSystem::upgradePlayer(Player& player) {
    if (player.getEchoes() <= 0) {
        cout << "\nYou have no echoes to spend.\n";
        return;
    }

    cout << "\n=== UPGRADE MENU ===\n";
    cout << "You currently have " << player.getEchoes() << " echoes.\n";
    cout << "Choose a stat to upgrade:\n";
    for (int i = 0; i < UPGRADE_COUNT; ++i) {
        cout << i + 1 << " - " << UPGRADES[i].label << "\n";
    }
    cout << "> ";

    // Both numbers are read before validating, so a bad stat choice still
    // consumes the amount the player types next.
    int choice = 0;
    int amount = 0;
    cin >> choice;
    cout << "How many echoes do you want to spend? ";
    cin >> amount;

    if (cin.fail() || amount <= 0 || amount > player.getEchoes()) {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Invalid amount.\n";
        return;
    }

    if (choice < 1 || choice > UPGRADE_COUNT) {
        cout << "Invalid choice.\n";
        return;
    }

    player.getAttributes().upgrade(UPGRADES[choice - 1].stat, amount);
    player.spendEchoes(amount);
    cout << "\nUpgrade complete!\n";
}
