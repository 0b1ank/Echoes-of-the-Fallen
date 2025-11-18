#include "Element.h"
#include <iostream>

using std::cout;
using std::endl;
using std::cin;

int displayElementMenu() {
    cout << endl;
    cout << "SELECT YOUR ELEMENT" << endl;
    cout << "1. Fire" << endl;
    cout << "2. Water" << endl;
    cout << "3. Earth" << endl;
    cout << "4. Air" << endl;
    cout << "5. Light" << endl;
    cout << "6. Dark" << endl;
    cout << "Enter a choice (1-6): ";

    int choice;
    cin >> choice;
    return choice;
}

string getElement(int choice) {
    switch(choice) {
        case 1:
            return "Fire";
        case 2:
            return "Water";
        case 3:
            return "Earth";
        case 4:
            return "Air";
        case 5:
            return "Light";
        case 6:
            return "Dark";
        default:
            return "No Element";
    }
}

double Element::getDamageMultiplier(const Element& enemyElement) const {
    string enemyType = enemyElement.getType();

    if (enemyType == strength) {
        return 2.0; // Super effective
    } else if (enemyType == weakness) {
        return 0.5; // Not very effective
    } else {
        return 1.0; // Neutral
    }
}
