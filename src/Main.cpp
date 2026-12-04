#include "GameManager.hpp"
#include <cstdlib>
#include <ctime>

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    GameManager game;
    game.startGame();

    return 0;
}
