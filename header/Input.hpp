#ifndef INPUT_HPP
#define INPUT_HPP

// Console input helpers shared by the menus.
namespace Input {

// Reads an integer from std::cin. On a non-number, discards the rest of the
// line and returns false. At end of input, returns false and leaves
// std::cin.eof() set so callers can stop.
bool readInt(int& out);

// Discards the rest of the current line, then waits for the player to press
// Enter. Does nothing at end of input.
void waitForEnter();

} // namespace Input

#endif
