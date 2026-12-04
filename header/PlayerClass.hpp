#ifndef PLAYER_CLASS_HPP
#define PLAYER_CLASS_HPP

#include "Character.hpp"
#include <string>

class Player : public Character {
public:
    Player();
    Player(const std::string& name, const std::string& team, const std::string& subclass, int echoes);

    void setClass(const std::string& playerOption) { subclass = playerOption; }
    std::string getClass() const { return subclass; }

    // Resets stats to the starting values for this player's class.
    void setStats();

    int getEchoes() const { return echoes; }
    void setEchoes(int amount) { echoes = amount; }
    void addEchoes(int amount) { echoes += amount; }
    // Does nothing if the player cannot afford `amount`.
    void spendEchoes(int amount);

protected:
    // For hero subclasses: sets the class name, joins team "Hero", applies class stats.
    explicit Player(const std::string& subclass);

private:
    std::string subclass;
    int echoes = 0;
};

#endif
