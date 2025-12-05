#include "../header/PlayerCreation.hpp"
#include <iostream>
#include <limits>

using namespace std;

Player* PlayerCreation::createPlayer() {
    cout << "\n==============================================\n";
    cout << "           CHARACTER CREATION\n";
    cout << "==============================================\n";
    
    cout << "\nChoose your class:\n";
    cout << "1 - Knight\n";
    cout << "   + High HP and Defense\n";
    cout << "   + Special: Resilience (25% chance to take half damage)\n\n";
    
    cout << "2 - Ranger\n";
    cout << "   + High Speed and Damage\n";
    cout << "   + Special: Bullseye (25% chance to deal double damage)\n\n";
    
    cout << "3 - Sorcerer\n";
    cout << "   + High Energy\n";
    cout << "   + Special: Siphon (25% chance to steal 50% of damage as health)\n\n";
    
    cout << "> ";

    int choice;
    cin >> choice;

    Player* player = nullptr;

    switch (choice) {
        case 1:
            player = new Knight();
            cout << "\nYou have chosen the Knight class!\n";
            break;
        case 2:
            player = new Ranger();
            cout << "\nYou have chosen the Ranger class!\n";
            break;
        case 3:
            player = new Sorcerer();
            cout << "\nYou have chosen the Sorcerer class!\n";
            break;
        default:
            cout << "\nInvalid choice. Defaulting to Knight.\n";
            player = new Knight();
            break;
    }

    // Select element
    selectElement(*player);
    
    // Set name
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
    
    cout << "\nWelcome, " << name << "!\n";
}

void PlayerCreation::selectElement(Player& player) {
    cout << "\nChoose your elemental type:\n";
    cout << "1 - Fire   (Strong vs Earth, Weak vs Water)\n";
    cout << "2 - Water  (Strong vs Fire, Weak vs Air)\n";
    cout << "3 - Earth  (Strong vs Fire, Weak vs Air)\n";
    cout << "4 - Air    (Strong vs Earth, Weak vs Water)\n";
    cout << "5 - Light  (Strong vs Dark, Weak vs Dark)\n";
    cout << "6 - Dark   (Strong vs Light, Weak vs Light)\n";
    cout << "> ";

    int choice;
    cin >> choice;

    Element element;

    switch (choice) {
        case 1: 
            element.setFire(); 
            cout << "You have chosen Fire element!\n";
            break;
        case 2: 
            element.setWater(); 
            cout << "You have chosen Water element!\n";
            break;
        case 3: 
            element.setEarth(); 
            cout << "You have chosen Earth element!\n";
            break;
        case 4: 
            element.setAir(); 
            cout << "You have chosen Air element!\n";
            break;
        case 5: 
            element.setLight(); 
            cout << "You have chosen Light element!\n";
            break;
        case 6: 
            element.setDark(); 
            cout << "You have chosen Dark element!\n";
            break;
        default:
            cout << "Invalid choice. Defaulting to Fire.\n";
            element.setFire();
            break;
    }

    player.setElement(element);
}