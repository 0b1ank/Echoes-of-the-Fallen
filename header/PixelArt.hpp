#ifndef PIXELART_HPP
#define PIXELART_HPP

#include <iosfwd>

// Pixel-art character portraits, drawn in the terminal with half-block
// characters: each text cell shows two vertically stacked pixels.
namespace PixelArt {

enum class Portrait {
    Knight,
    Ranger,
    Sorcerer,
    GoblinMinion,
    GoblinGeneral,
    GoblinChief,
    Boss,
};

// Width of the portrait in terminal columns.
int width(Portrait portrait);

// Draws the portrait centred within `areaWidth` columns. Uses 24-bit colour
// when $COLORTERM advertises it, otherwise the 256-colour palette.
void draw(std::ostream& out, Portrait portrait, int areaWidth = 58);

} // namespace PixelArt

#endif
