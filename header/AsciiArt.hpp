#ifndef ASCIIART_HPP
#define ASCIIART_HPP

#include <string>

// Banners (title, victory, defeat) and character portraits. The portraits
// are pixel art; see PixelArt.hpp.
class AsciiArt {
public:
    static void printTitle();

    static void printKnight();
    static void printRanger();
    static void printSorcerer();

    // Dispatches on the enemy's displayed name, e.g. "Goblin Chief".
    static void printEnemy(const std::string& rankName);

    static void printVictory();
    static void printDefeat();
};

#endif
