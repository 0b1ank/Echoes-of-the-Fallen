#include "../header/Element.hpp"
#include <iostream>
#include <algorithm>
#include <cctype>

using std::cout;
using std::endl;
using std::cin;
using std::transform;

string Element::getType() const { return type; }

string Element::getWeakness() const { return weakness; }

string Element::getStrength() const { return strength; }

void Element::setType(string t) { type = t; }

void Element::setWeakness(string w) { weakness = w; }

void Element::setStrength(string s) { strength = s; }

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
        return 1.5;
    } else if (enemyType == weakness) {
        return 0.75;
    } else {
        return 1.0;
    }
}

void Element::setElement(string elementType) {
    transform(elementType.begin(), elementType.end(), elementType.begin(), [](unsigned char c) { return std::tolower(c); });

    if (elementType == "fire") {
        type = "Fire";
        weakness = "Water";
        strength = "Earth";
    } else if(elementType == "water") {
        type = "Water";
        weakness = "Fire";
        strength = "Earth";
    } else if(elementType == "earth") {
        type = "Earth";
        weakness = "Air";
        strength = "Fire";
    } else if(elementType == "air") {
        type = "Air";
        weakness = "Water";
        strength = "Earth";
    } else if(elementType == "light") {
        type = "Light";
        weakness = "Dark";
        strength = "Dark";
    } else if(elementType == "dark") {
        type = "Dark";
        weakness = "Light";
        strength = "Light";
    } else {
        type = "No Element";
        weakness = "No Element";
        strength = "No Element";
    }
}

Element::Element() {
    type = "No Element";
    weakness = "No Element";
    strength = "No Element";
}

Element::Element(const string& type, const string& weakness, const string& strength)
    : type(type), weakness(weakness), strength(strength) {}

void Element::setFire() { setElement("Fire"); }
void Element::setWater() { setElement("Water"); }
void Element::setEarth() { setElement("Earth"); }
void Element::setAir() { setElement("Air"); }
void Element::setLight() { setElement("Light"); }
void Element::setDark() { setElement("Dark"); }

bool Element::isFire() const { return type == "Fire"; }
bool Element::isWater() const { return type == "Water"; }
bool Element::isEarth() const { return type == "Earth"; }
bool Element::isAir() const { return type == "Air"; }
bool Element::isLight() const { return type == "Light"; }
bool Element::isDark() const { return type == "Dark"; }