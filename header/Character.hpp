#ifndef CHARACTER_HPP
#define CHARACTER_HPP

#include <string>
#include "Attribute.hpp"
#include "Element.hpp"

struct AttackData;

// Energy costs and scaling caps shared by every combatant.
namespace Combat {
    constexpr int ATTACK_COST = 3;
    constexpr int SPECIAL_COST = 15;
    constexpr int DEFEND_COST = 8;
    constexpr int HEAL_COST = 10;
    constexpr int REST_GAIN = 30;

    constexpr int MAX_DEFEND_BONUS = 15;  // defense gained by defending at full energy
    constexpr int MAX_HEAL = 25;          // health gained by healing at full energy
}

class Character {
public:
    Character() = default;
    Character(const std::string& name, const std::string& team, const Element& element, const Attribute& attributes);
    virtual ~Character() = default;

    std::string getName() const { return name; }
    std::string getTeam() const { return team; }
    Element getElement() const { return element; }
    Attribute& getAttributes() { return stats; }
    const Attribute& getAttributes() const { return stats; }

    void setName(const std::string& n) { name = n; }
    void setTeam(const std::string& t) { team = t; }
    void setElement(const Element& e) { element = e; }

    bool isAlive() const;

    // Defense is subtracted from `amount` before it is applied.
    virtual void takeDamage(int amount);

    virtual AttackData attack();
    virtual AttackData specialAttack();

    // Raises defense until clearDefenseBuff() is called at the end of the turn.
    virtual void defend();
    void clearDefenseBuff();

    // Returns the amount heal() would restore (before capping at max health).
    int healAmount() const;
    virtual void heal();
    virtual void rest();

    // Adds health, capped at max health.
    void restoreHealth(int amount);

protected:
    std::string name;
    std::string team;
    Element element;
    Attribute stats;
    // Portion of `stats` defense granted by defend(), removed when the turn ends.
    int defenseBuff = 0;

    // Current energy as a fraction of max energy, 0.0 to 1.0.
    double energyRatio() const;
    // Lowers energy by `amount`, never below zero.
    void spendEnergy(int amount);

    // An attack whose damage scales with remaining energy, up to 2x damage.
    // With no energy left it deals `emptyDamage` and costs nothing.
    AttackData chargedAttack(int emptyDamage, int cost);

    // True with the given percent chance, using rand().
    static bool rollChance(int percent);
};

#endif
