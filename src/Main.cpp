#include "header/GameManager.hpp"
#include <cstdlib>
#include <ctime>

int main() {
    // Seed random number generator
    srand(static_cast<unsigned int>(time(0)));
    
    GameManager game;
    game.startGame();
    
    return 0;
}