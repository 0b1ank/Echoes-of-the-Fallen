#ifndef ATTACKDATA_HPP
#define ATTACKDATA_HPP

#include "Element.hpp"

// The result of an attack: how hard it hits, its element, and any class
// ability that triggered.
struct AttackData {
    int damage = 0;
    Element element;
    bool isSiphon = false;
    bool isBullseye = false;
};

#endif
