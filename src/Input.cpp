#include "Input.hpp"
#include <iostream>
#include <limits>

namespace Input {

bool readInt(int& out) {
    if (std::cin >> out) return true;

    if (!std::cin.eof()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return false;
}

void waitForEnter() {
    if (std::cin.eof()) return;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (std::cin.eof()) return;
    std::cin.get();
}

} // namespace Input
