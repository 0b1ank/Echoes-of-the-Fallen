#ifndef PLAYER
#define PLAYER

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

    void setStats();
    std::string getClass();
    int getEchoes() const;
    void setEchoes(int echoes);
    void addEchoes(int echoes);
    void printAttributes();
    void spendEchoes(int echoes);
};

#endif
