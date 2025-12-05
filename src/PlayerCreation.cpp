#include "../header/PlayerCreation.hpp"
#include <iostream>
#include <limits>

using namespace std;

Player* PlayerCreation::createPlayer() {
    cout << "\n==============================================\n";
    cout << "           CHARACTER CREATION\n";
    cout << "==============================================\n";
    
    cout << "\nChoose your class:\n";
    cout << "1 - Knight (200 HP, 30 DEF, 30 DMG)\n";
    cout << "   + Special: Resilience (25% chance to take half damage)\n\n";
    
    cout << "2 - Ranger (130 HP, 5 DEF, 35 DMG)\n";
    cout << "   + Special: Bullseye (25% chance to deal double damage)\n\n";
    
    cout << "3 - Sorcerer (120 HP, 5 DEF, 25 DMG, 100 Energy)\n";
    cout << "   + Special: Siphon (25% chance to steal 50% of damage as health)\n\n";
    
    cout << "> ";

    int choice = 0;
    cin >> choice;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    Player* player = nullptr;

    switch (choice) {
        case 1:
            player = new Knight();
            cout << "\n✅ You have chosen the Knight class!\n";
            break;
        case 2:
            player = new Ranger();
            cout << "\n✅ You have chosen the Ranger class!\n";
            break;
        case 3:
            player = new Sorcerer();
            cout << "\n✅ You have chosen the Sorcerer class!\n";
            break;
        default:
            cout << "\n❌ Invalid choice. Defaulting to Knight.\n";
            player = new Knight();
            break;
    }

    selectElement(*player);
    setName(*player);

    return player;
}

void PlayerCreation::setName(Player& player) {
    cout << "\nEnter your character's name: ";

    string name;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, name);

    if (name.empty()) {
        name = "Unnamed Hero";
    }

    player.setName(name);
    
    cout << "\n✅ Welcome, " << name << "!\n";
}

void PlayerCreation::selectElement(Player& player) {
    cout << "\n==============================================\n";
    cout << "Choose your elemental type:\n";
    cout << "==============================================\n";
    cout << "1 - 🔥 Fire   (Strong vs Earth, Weak vs Water)\n";
    cout << "2 - 💧 Water  (Strong vs Fire, Weak vs Earth)\n";
    cout << "3 - 🌍 Earth  (Strong vs Water, Weak vs Air)\n";
    cout << "4 - 💨 Air    (Strong vs Earth, Weak vs Fire)\n";
    cout << "5 - ✨ Light  (Strong vs Dark, Weak vs Dark)\n";
    cout << "6 - 🌑 Dark   (Strong vs Light, Weak vs Light)\n";
    cout << "\nType advantage = 2x damage!\n";
    cout << "Type disadvantage = 0.5x damage!\n";
    cout << "> ";

    int choice = 0;
    cin >> choice;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    Element element;

    switch (choice) {
        case 1: 
            element.setFire(); 
            cout << "\n✅ You have chosen 🔥 Fire element!\n";
            break;
        case 2: 
            element.setWater(); 
            cout << "\n✅ You have chosen 💧 Water element!\n";
            break;
        case 3: 
            element.setEarth(); 
            cout << "\n✅ You have chosen 🌍 Earth element!\n";
            break;
        case 4: 
            element.setAir(); 
            cout << "\n✅ You have chosen 💨 Air element!\n";
            break;
        case 5: 
            element.setLight(); 
            cout << "\n✅ You have chosen ✨ Light element!\n";
            break;
        case 6: 
            element.setDark(); 
            cout << "\n✅ You have chosen 🌑 Dark element!\n";
            break;
        default:
            cout << "\n❌ Invalid choice. Defaulting to Fire.\n";
            element.setFire();
            break;
    }

    player.setElement(element);
}