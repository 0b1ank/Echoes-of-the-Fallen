#ifndef PLAYER_CLASS_HPP
#define PLAYER_CLASS_HPP

#include "Character.hpp"
#include <string>

class Player : public Character{
    private:
        std::string subclass;
        std::string team;
        int echoes;

    public:
        Player();
        Player(std::string name, std::string team, std::string subclass, int echoes);

        void setClass(std::string playerOption);
        void setTeam(std::string team);
        std::string getTeam();
        std::string getClass();

        void setStats();
        int getEchoes() const;
        void setEchoes(int echoes);
        void addEchoes(int echoes);
        void spendEchoes(int echoes);
        
        void printAttributes();
        void upgradeAttribute(const std::string& attributeName, int points);  // FIXED: was upgradeAttributes
};

#endif