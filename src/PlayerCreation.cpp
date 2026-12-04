#include "PlayerCreation.hpp"
#include "AsciiArt.hpp"
#include "Input.hpp"
#include "fighter/Knight.hpp"
#include "mage/Sorcerer.hpp"
#include "ranger/Ranger.hpp"
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

using std::cin;
using std::cout;

namespace {

const char* const RULE = "==============================================\n";

struct ClassOption {
    const char* name;
    const char* summary;
    const char* ability;
    std::unique_ptr<Player> (*create)();
    void (*printArt)();
};

const ClassOption CLASS_OPTIONS[] = {
    {"Knight", "200 HP, 30 DEF, 30 DMG",
     "Resilience (25% chance to take half damage)",
     [] { return std::unique_ptr<Player>(new Knight()); }, AsciiArt::printKnight},
    {"Ranger", "130 HP, 5 DEF, 35 DMG",
     "Bullseye (25% chance to deal double damage)",
     [] { return std::unique_ptr<Player>(new Ranger()); }, AsciiArt::printRanger},
    {"Sorcerer", "120 HP, 5 DEF, 25 DMG, 100 Energy",
     "Siphon (25% chance to steal 50% of damage as health)",
     [] { return std::unique_ptr<Player>(new Sorcerer()); }, AsciiArt::printSorcerer},
};
constexpr int CLASS_COUNT = sizeof(CLASS_OPTIONS) / sizeof(CLASS_OPTIONS[0]);

// Icons in the same order as Element::NAMES.
const char* const ELEMENT_ICONS[] = {"🔥", "💧", "🌍", "💨", "✨", "🌑"};
constexpr int ELEMENT_COUNT = sizeof(ELEMENT_ICONS) / sizeof(ELEMENT_ICONS[0]);

} // namespace

std::unique_ptr<Player> PlayerCreation::createPlayer() {
    cout << "\n" << RULE;
    cout << "           CHARACTER CREATION\n";
    cout << RULE;

    cout << "\nChoose your class:\n";
    for (int i = 0; i < CLASS_COUNT; ++i) {
        const ClassOption& option = CLASS_OPTIONS[i];
        cout << i + 1 << " - " << option.name << " (" << option.summary << ")\n";
        cout << "   + Special: " << option.ability << "\n\n";
    }
    cout << "> ";

    int choice = 0;
    Input::readInt(choice);

    const ClassOption* option = &CLASS_OPTIONS[0];
    if (choice >= 1 && choice <= CLASS_COUNT) {
        option = &CLASS_OPTIONS[choice - 1];
        cout << "\n✅ You have chosen the " << option->name << " class!\n";
    } else {
        cout << "\n❌ Invalid choice. Defaulting to " << option->name << ".\n";
    }

    std::unique_ptr<Player> player = option->create();
    option->printArt();

    selectElement(*player);
    setName(*player);

    return player;
}

void PlayerCreation::setName(Player& player) {
    cout << "\nEnter your character's name: ";

    std::string name;
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(cin, name);

    if (name.empty()) {
        name = "Unnamed Hero";
    }

    player.setName(name);
    cout << "\n✅ Welcome, " << name << "!\n";
}

void PlayerCreation::selectElement(Player& player) {
    cout << "\n" << RULE;
    cout << "Choose your elemental type:\n";
    cout << RULE;
    for (int i = 0; i < ELEMENT_COUNT; ++i) {
        Element element;
        element.setElement(Element::NAMES[i]);
        cout << i + 1 << " - " << ELEMENT_ICONS[i] << " " << std::left << std::setw(7) << element.getType()
             << "(Strong vs " << element.getStrength() << ", Weak vs " << element.getWeakness() << ")\n";
    }
    cout << std::right;
    cout << "\nType advantage = 2x damage!\n";
    cout << "Type disadvantage = 0.5x damage!\n";
    cout << "> ";

    int choice = 0;
    Input::readInt(choice);

    Element element;
    if (choice >= 1 && choice <= ELEMENT_COUNT) {
        element.setElement(Element::NAMES[choice - 1]);
        cout << "\n✅ You have chosen " << ELEMENT_ICONS[choice - 1] << " " << element.getType() << " element!\n";
    } else {
        cout << "\n❌ Invalid choice. Defaulting to Fire.\n";
        element.setFire();
    }

    player.setElement(element);
}
