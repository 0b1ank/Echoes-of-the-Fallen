#include "../header/PlayerCreation.hpp"
#include <iostream>
#include <limits>

using namespace std;

void PlayerCreation::setName(Player& player) {
    cout << "\nEnter your character's name: ";

    string name;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear leftover newline
    getline(cin, name);

    if (name.empty()) {
        name = "Unnamed Hero";
    }

    player.setName(name);
}

void PlayerCreation::selectClass(Player& player) {
    cout << "\nChoose your class:\n";
    cout << "1 - Knight\n";
    cout << "2 - Ranger\n";
    cout << "3 - Sorcerer\n";
    cout << "> ";

    int choice;
    cin >> choice;

    string className;

    switch (choice) {
        case 1: className = "Knight"; break;
        case 2: className = "Ranger"; break;
        case 3: className = "Sorcerer"; break;
        default:
            cout << "Invalid choice. Defaulting to Knight.\n";
            className = "Knight";
            break;
    }

    player.setClass(className);
    player.setStats();   // Apply stat template (your Player.cpp handles this)
}

void PlayerCreation::selectElement(Player& player) {
    cout << "\nChoose your elemental type:\n";
    cout << "1 - Fire\n";
    cout << "2 - Water\n";
    cout << "3 - Earth\n";
    cout << "4 - Air\n";
    cout << "5 - Light\n";
    cout << "6 - Dark\n";
    cout << "> ";

    int choice;
    cin >> choice;

    Element element;

    switch (choice) {
        case 1: element.setFire(); break;
        case 2: element.setWater(); break;
        case 3: element.setEarth(); break;
        case 4: element.setAir(); break;
        case 5: element.setLight(); break;
        case 6: element.setDark(); break;
        default:
            cout << "Invalid choice. Defaulting to Fire.\n";
            element.setFire();
            break;
    }

    player.setElement(element);
}
