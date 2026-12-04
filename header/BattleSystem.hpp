#ifndef BATTLESYSTEM_HPP
#define BATTLESYSTEM_HPP

#include "Character.hpp"
#include "AttackData.hpp"

// Runs one fight between the player and an enemy. Does not own either.
class BattleSystem {
public:
    BattleSystem(Character* p, Character* e);

    void startBattle();
    void battleLoop();

    void playerTurn();
    void enemyTurn();

    // Applies the attacker's elemental multiplier and announces it.
    int calculateDamage(const AttackData& attack, const Element& defenderElement);
    // Announces and returns true once either side has fallen.
    bool checkVictory();

    // Returns false if the player backs out without attacking.
    bool attackMenu();
    void printStatus();

    int getTurnCount() const { return turnCount; }

private:
    Character* player;
    Character* enemy;
    int turnCount = 0;

    // Prints the "not enough energy" line and returns false if the player
    // cannot pay `cost`. `action` completes "Not enough energy ...".
    bool canAfford(int cost, const char* action);
    void defend();
    void heal();
    void rest();
    void resolvePlayerAttack(const AttackData& atk);
};

#endif
