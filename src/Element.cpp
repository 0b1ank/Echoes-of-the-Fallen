#include "Element.hpp"
#include <algorithm>
#include <cctype>

namespace {

const char* const NO_ELEMENT = "No Element";

struct Matchup {
    const char* type;
    const char* weakness;
    const char* strength;
};

const Matchup MATCHUPS[] = {
    {"Fire", "Water", "Earth"},
    {"Water", "Earth", "Fire"},
    {"Earth", "Air", "Water"},
    {"Air", "Fire", "Earth"},
    {"Light", "Dark", "Dark"},
    {"Dark", "Light", "Light"},
};

std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return std::tolower(c); });
    return s;
}

} // namespace

const char* const Element::NAMES[6] = {"Fire", "Water", "Earth", "Air", "Light", "Dark"};

Element::Element() : type(NO_ELEMENT), weakness(NO_ELEMENT), strength(NO_ELEMENT) {}

Element::Element(const std::string& type, const std::string& weakness, const std::string& strength)
    : type(type), weakness(weakness), strength(strength) {}

void Element::setElement(std::string elementType) {
    elementType = toLower(elementType);

    for (const Matchup& m : MATCHUPS) {
        if (elementType == toLower(m.type)) {
            type = m.type;
            weakness = m.weakness;
            strength = m.strength;
            return;
        }
    }

    type = weakness = strength = NO_ELEMENT;
}

double Element::getDamageMultiplier(const Element& other) const {
    const std::string& otherType = other.type;
    if (otherType == strength) return 2.0;
    if (otherType == weakness) return 0.5;
    return 1.0;
}
