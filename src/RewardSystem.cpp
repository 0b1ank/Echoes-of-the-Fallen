#include "../header/RewardSystem.hpp"
#include <iostream>
#include <limits>

using namespace std;

void RewardSystem::awardEchoes(Player& player, const Enemy& enemy) {
    int points = enemy.getRewardPoints();
    player.addEchoes(points);

    cout << "\nYou earned " << points << " echoes!" << endl;
    cout << "Total Echoes: " << player.getEchoes() << endl;
}

void RewardSystem::upgradePlayer(Player& player) {
    if (player.getEchoes() <= 0) {
        cout << "\nYou have no echoes to spend.\n";
        return;
    }

    cout << "\n=== UPGRADE MENU ===\n";
    cout << "You currently have " << player.getEchoes() << " echoes.\n";
    cout << "Choose a stat to upgrade:\n";
    cout << "1 - Health\n";
    cout << "2 - Defense\n";
    cout << "3 - Damage\n";
    cout << "4 - Speed\n";
    cout << "5 - Energy\n";
    cout << "> ";

    int choice;
    cin >> choice;

    cout << "How many echoes do you want to spend? ";
    int amount;
    cin >> amount;

    if (cin.fail() || amount <= 0 || amount > player.getEchoes()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid amount.\n";
        return;
    }

    switch (choice) {
        case 1:
            player.getAttributes().upgradeAttribute("health", amount);
            break;
        case 2:
            player.getAttributes().upgradeAttribute("defense", amount);
            break;
        case 3:
            player.getAttributes().upgradeAttribute("damage", amount);
            break;
        case 4:
            player.getAttributes().upgradeAttribute("speed", amount);
            break;
        case 5:
            player.getAttributes().upgradeAttribute("energy", amount);
            break;
        default:
            cout << "Invalid choice.\n";
            return;
    }

    player.spendEchoes(amount);
    cout << "\nUpgrade complete!\n";
}
