#include "PlayerClass.hpp"

namespace {

struct ClassStats {
    const char* className;
    Attribute stats;  // health, defense, damage, speed, energy
};

const ClassStats CLASS_STATS[] = {
    {"Knight", Attribute(200, 30, 30, 5, 50)},
    {"Ranger", Attribute(130, 5, 35, 30, 80)},
    {"Sorcerer", Attribute(120, 5, 25, 15, 100)},
};

// Used when the class name is not one of the above.
const Attribute CLASSLESS_STATS(150, 10, 20, 10, 60);

} // namespace

Player::Player() = default;

Player::Player(const std::string& name, const std::string& team, const std::string& subclass, int echoes)
    : subclass(subclass), echoes(echoes) {
    this->name = name;
    this->team = team;
    setStats();
}

Player::Player(const std::string& subclass) : subclass(subclass) {
    team = "Hero";
    setStats();
}

void Player::setStats() {
    stats = CLASSLESS_STATS;
    for (const ClassStats& entry : CLASS_STATS) {
        if (subclass == entry.className) {
            stats = entry.stats;
            return;
        }
    }
}

void Player::spendEchoes(int amount) {
    if (amount <= echoes) {
        echoes -= amount;
    }
}
