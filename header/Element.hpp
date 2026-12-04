#ifndef ELEMENT_HPP
#define ELEMENT_HPP

#include <string>

class Element {
public:
    // The six elements, in the order they are offered to the player.
    static const char* const NAMES[6];

    Element();
    Element(const std::string& type, const std::string& weakness, const std::string& strength);

    std::string getType() const { return type; }
    std::string getWeakness() const { return weakness; }
    std::string getStrength() const { return strength; }

    void setType(const std::string& t) { type = t; }
    void setWeakness(const std::string& w) { weakness = w; }
    void setStrength(const std::string& s) { strength = s; }

    // Case-insensitive; unknown names become "No Element".
    void setElement(std::string elementType);

    void setFire() { setElement("Fire"); }
    void setWater() { setElement("Water"); }
    void setEarth() { setElement("Earth"); }
    void setAir() { setElement("Air"); }
    void setLight() { setElement("Light"); }
    void setDark() { setElement("Dark"); }

    bool isFire() const { return type == "Fire"; }
    bool isWater() const { return type == "Water"; }
    bool isEarth() const { return type == "Earth"; }
    bool isAir() const { return type == "Air"; }
    bool isLight() const { return type == "Light"; }
    bool isDark() const { return type == "Dark"; }

    // 2.0 against the element this one is strong against, 0.5 against its
    // weakness, otherwise 1.0. Strength is checked first, so Light and Dark
    // (whose strength and weakness are the same) deal 2.0 to each other.
    double getDamageMultiplier(const Element& other) const;

private:
    std::string type;
    std::string weakness;
    std::string strength;
};

#endif
