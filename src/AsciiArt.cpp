#include "AsciiArt.hpp"
#include "PixelArt.hpp"
#include <iostream>

namespace {

// ANSI styling. Raw string literals do not process escapes, so colours are
// concatenated around each art block rather than embedded inside it.
const char* const RESET = "\033[0m";
const char* const BOLD = "\033[1m";

const char* const GOLD = "\033[93m";
const char* const CYAN = "\033[96m";
const char* const GREEN = "\033[32m";
const char* const VIOLET = "\033[35m";
const char* const RED = "\033[91m";
const char* const CRIMSON = "\033[31m";

const char* const TITLE_FRAME_TOP = R"(
╔════════════════════════════════════════════════════════╗)";

const char* const TITLE_LETTERS = R"(
║   ███████╗ ██████╗██╗  ██╗ ██████╗ ███████╗███████╗    ║
║   ██╔════╝██╔════╝██║  ██║██╔═══██╗██╔════╝██╔════╝    ║
║   █████╗  ██║     ███████║██║   ██║█████╗  ███████╗    ║
║   ██╔══╝  ██║     ██╔══██║██║   ██║██╔══╝  ╚════██║    ║
║   ███████╗╚██████╗██║  ██║╚██████╔╝███████╗███████║    ║
║   ╚══════╝ ╚═════╝╚═╝  ╚═╝ ╚═════╝ ╚══════╝╚══════╝    ║)";

const char* const TITLE_SUBTITLE = R"(
║               o f   t h e   F A L L E N                ║
║        · six realms · one shattered balance ·          ║)";

const char* const TITLE_FRAME_BOTTOM = R"(
╚════════════════════════════════════════════════════════╝
)";

const char* const VICTORY_ART = R"(
    ⚜ · ───────────────────────────────────────────── · ⚜
    ██╗   ██╗██╗ ██████╗████████╗ ██████╗ ██████╗ ██╗   ██╗
    ██║   ██║██║██╔════╝╚══██╔══╝██╔═══██╗██╔══██╗╚██╗ ██╔╝
    ╚██╗ ██╔╝██║██║        ██║   ██║   ██║██████╔╝ ╚████╔╝
     ╚████╔╝ ██║██║        ██║   ██║   ██║██╔══██╗  ╚██╔╝
      ╚██╔╝  ██║╚██████╗   ██║   ╚██████╔╝██║  ██║   ██║
       ╚═╝   ╚═╝ ╚═════╝   ╚═╝    ╚═════╝ ╚═╝  ╚═╝   ╚═╝
    ⚜ · ───────────────────────────────────────────── · ⚜
)";

const char* const DEFEAT_ART = R"(
                     _______________
                    /   ╱▔▔▔▔▔▔╲    \
                   /   ╱  ▄  ▄  ╲    \
                  |   |    ╲╱    |    |
                  |   |   ╷╷╷╷   |    |
                   \   ╲________╱    /
                    \___╱      ╲____/
                        ╲  ╱╲  ╱
                         ╲╱  ╲╱
              Y O U   H A V E   F A L L E N
)";

} // namespace

void AsciiArt::printTitle() {
    std::cout << BOLD << GOLD << TITLE_FRAME_TOP;
    std::cout << CYAN << TITLE_LETTERS;
    std::cout << GOLD << TITLE_SUBTITLE;
    std::cout << TITLE_FRAME_BOTTOM << RESET;
}

void AsciiArt::printKnight() {
    std::cout << "\n";
    PixelArt::draw(std::cout, PixelArt::Portrait::Knight);
    std::cout << BOLD << GOLD << "                        THE KNIGHT\n" << RESET;
}

void AsciiArt::printRanger() {
    std::cout << "\n";
    PixelArt::draw(std::cout, PixelArt::Portrait::Ranger);
    std::cout << BOLD << GREEN << "                        THE RANGER\n" << RESET;
}

void AsciiArt::printSorcerer() {
    std::cout << "\n";
    PixelArt::draw(std::cout, PixelArt::Portrait::Sorcerer);
    std::cout << BOLD << CYAN << "                       THE SORCERER\n" << RESET;
}

void AsciiArt::printEnemy(const std::string& rankName) {
    std::cout << "\n";

    if (rankName == "The Fallen One" || rankName == "Boss") {
        PixelArt::draw(std::cout, PixelArt::Portrait::Boss);
        std::cout << BOLD << VIOLET << "                   T H E   F A L L E N   O N E\n" << RESET;
        std::cout << CRIMSON << "             The heart of the corruption awakens...\n" << RESET;
    } else if (rankName == "Goblin General") {
        PixelArt::draw(std::cout, PixelArt::Portrait::GoblinGeneral);
        std::cout << GREEN << "         Plated in scrap, it hefts a notched cleaver.\n" << RESET;
    } else if (rankName == "Goblin Chief") {
        PixelArt::draw(std::cout, PixelArt::Portrait::GoblinChief);
        std::cout << GOLD << "         The horned chieftain raises its totem staff.\n" << RESET;
    } else {
        PixelArt::draw(std::cout, PixelArt::Portrait::GoblinMinion);
        std::cout << RED << "          A scrawny scout bares its rusted dagger.\n" << RESET;
    }
}

void AsciiArt::printVictory() {
    std::cout << BOLD << GOLD << VICTORY_ART << RESET;
}

void AsciiArt::printDefeat() {
    std::cout << BOLD << CRIMSON << DEFEAT_ART << RESET;
}
