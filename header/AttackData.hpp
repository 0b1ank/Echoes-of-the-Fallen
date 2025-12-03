#ifndef ATTACKDATA_HPP
#define ATTACKDATA_HPP

#include "Element.hpp"

// Simple data container for carrying damage + element info
struct AttackData {
    int damage = 0;
    Element element;
    bool isSiphon = false;
    bool isBullseye = false;
};

#endif
