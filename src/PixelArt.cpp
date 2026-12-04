#include "PixelArt.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <ostream>
#include <string>

namespace PixelArt {
namespace {

struct PaletteEntry {
    char key;
    int r, g, b;
};

// Sprite data: one character per pixel, "." is transparent. Colours are
// looked up in PALETTE. Every sprite has an even number of rows, since
// each terminal line draws two pixel rows.

const PaletteEntry PALETTE[] = {
    {'B', 98, 62, 38},
    {'F', 38, 84, 54},
    {'G', 78, 146, 56},
    {'I', 176, 164, 136},
    {'K', 22, 18, 34},
    {'P', 204, 142, 112},
    {'R', 138, 28, 44},
    {'S', 120, 132, 156},
    {'U', 48, 62, 150},
    {'V', 100, 42, 152},
    {'X', 26, 10, 38},
    {'Y', 196, 140, 40},
    {'b', 160, 104, 60},
    {'c', 130, 236, 255},
    {'d', 68, 74, 98},
    {'e', 255, 64, 96},
    {'f', 70, 140, 82},
    {'g', 140, 206, 86},
    {'h', 40, 88, 44},
    {'i', 236, 226, 200},
    {'n', 30, 34, 88},
    {'o', 255, 152, 44},
    {'p', 246, 204, 164},
    {'r', 222, 56, 60},
    {'s', 184, 194, 210},
    {'u', 84, 116, 226},
    {'v', 176, 96, 226},
    {'w', 244, 246, 252},
    {'x', 52, 24, 70},
    {'y', 255, 214, 92},
    {'z', 170, 92, 52},
};

const char* const KNIGHT[] = {
    "...........rr...........",
    "..........rrRr.......K..",
    ".........rRrRR......KwK.",
    "........KKKKKKKK....KwK.",
    ".......KswwsssSdK...KsK.",
    ".......KwwssssSdK...KsK.",
    ".......KyyyyyyyYK...KsK.",
    ".......KsKKKKKKdK...KsK.",
    ".......KsKwKKwKdK...KsK.",
    ".......KsssssSSdK...KsK.",
    "........KddssSdK...KyyyK",
    "KKKKKKKKKKKKKKKKK...KBK.",
    "KrrryrrKswsssssSdKKKsK..",
    "KrrryrrKwwsssssSdsssK...",
    "KyyyyyyKsyyyyyyYdKKK....",
    "KrrryrrKsssyysSSdK......",
    "KrrryrrKdddyydddK.......",
    ".KrryrK.KSSSSSSdK.......",
    "..KryK..KSSdKSSdK.......",
    "...KK...KssdKssdK.......",
    "........KssdKssdK.......",
    "........KSSdKSSdK.......",
    ".......KddddKdddK.......",
    ".......KKKKKKKKKK.......",
    nullptr,
};

const char* const RANGER[] = {
    "..........KKKK.....KK...",
    ".........KfffFK....KbK..",
    "........KfffffFK...KibK.",
    ".......KfffffffFK..Ki.bK",
    ".......KffKKKKfFK..Ki.bK",
    "......KffKPppPKfFK.Ki.bK",
    "......KfKPpppppKfK.Ki.bK",
    "......KfKpKppKpKFK.Ki.bK",
    "......KfKppppppKFK.Ki.bK",
    "......KFKPpppPPKFK.Ki.bK",
    ".....KFfFKKPPKKFfFKpp.bK",
    "....KFfffFbbbbFfffpppbK.",
    "...KFfffffbFFbffffKKKbK.",
    "..KFKfffffbFFbfffK.KibK.",
    "..KFKfffffbbbbfffK.Ki.bK",
    "..KFKffffyBBBByffK.Ki.bK",
    "..KFKfffffbFFbfffK.Ki.bK",
    "...KKffffbFFFFbfFK.Ki.bK",
    "....KFffbFFKKFFbFK.Ki.bK",
    "....KFfFbFFK.KFFbK.KibK.",
    ".....KKKbbBK.KbbBK..KbK.",
    "........KbBK.KbBK....K..",
    "........KbBK.KbBK.......",
    ".......KBBBK.KBBBK......",
    ".......KKKKK.KKKKK......",
    "........................",
    nullptr,
};

const char* const SORCERER[] = {
    "...........K............",
    "..........KuK......KK...",
    ".........KuuUK....KccK..",
    ".........KuUUK...KcwwcK.",
    "........KuuyUnK..KcwwcK.",
    "........KuyyyUK...KccK..",
    ".......KuuuyUUnK...KK...",
    "......KuuuuUUUnnK..KyK..",
    "....KKyyyyyyyyyYYKKKyK..",
    "...KYYYYYYYYYYYYYYYKBK..",
    "......KPpppppppPK...KBK.",
    "......KpwKppwKpPK...KBK.",
    "......KpppppppPPK...KBK.",
    "......KpppPPppPPK...KBK.",
    ".......KPpppppPK....KBK.",
    "......KUuuuyuuuUK..KpK..",
    ".....KUuuuuyuuuuUKKppK..",
    "....KUuuuuuyuuuuuUUUKK..",
    "....KUKuuuuyuuuuuKKBK...",
    "....KpKuuuuyuuuuUK.KBK..",
    ".....KKuuuyyyuuuUK.KBK..",
    "......KuuuuyuuuuUK.KBK..",
    "......KUuuuyuuuUnK.KBK..",
    ".....KUUuuuyuuuUnnKKBK..",
    ".....KnnnnnnnnnnnnKKBK..",
    ".....KKKKKKKKKKKKKK.KK..",
    nullptr,
};

const char* const GOBLIN_MINION[] = {
    "....................",
    ".KK..............KK.",
    "KgGK....KKKK....KGgK",
    "KggGK.KKggggKK.KGggK",
    ".KggGKggggggggKGggK.",
    "..KggggKKggKKggggK..",
    "...KgggKyKgKyKgggK..",
    "...KggggggggggggK...",
    "....KgggKiKiKggK....",
    ".....KgggKKKgggK..K.",
    "......KKggggKK...KsK",
    "....KKGgKKKKgGKK.KsK",
    "...KgGKbbbbbbKGgKKsK",
    "..KgGKbbBbbBbbKKpSKK",
    "..KgKKbbbbbbbbKKKzK.",
    "..KgK.KBbBBbBK...K..",
    "...KK.KbbbbbbK......",
    "......KGgKKgGK......",
    "......KgGK.KgK......",
    ".....KhhK..KhhK.....",
    ".....KKKK..KKKK.....",
    "....................",
    nullptr,
};

const char* const GOBLIN_GENERAL[] = {
    ".........KKKKKKKK.........",
    "........KSsssssSdK........",
    ".......KSswsssSSddK.......",
    ".......KzSSSSSSSdzK.......",
    ".......KdddddddddddK......",
    "......KgKggggggggKgK......",
    ".....KgGKKKggggKKKGgK.....",
    "....KggGKeKggggKeKGggK....",
    ".....KGgggggggggggggK.....",
    "......KgggKiKKiKgggK......",
    ".......KKggggggggKK.......",
    "....KKKSSSKKKKKKSSSKKK....",
    "...KSssSSdRRRRRRdSSssSK...",
    "..KSsSSdKRSswsSSRKdSSsSK..",
    "..KsSSdKRRSSsSSdRRKdSSsK..",
    "..KSdKKRRRSzSSzSdRRKKdSK..",
    "..KgK.KRRKSSSSSSdKRRKKgK..",
    ".KggKKRRKdSSyySSdKKRRKgK..",
    "KwwwwwsSKddddddddKRRKKgK..",
    "KssSsSSddKKKKKKKKKRRKKKK..",
    ".KdKdKddKBzBBzBBzKRRK.....",
    ".......KBBBBBBBBBKRRK.....",
    ".......KhhhK.KhhhKRK......",
    ".......KdddK.KdddKK.......",
    "......KddddK.KddddK.......",
    "......KKKKKK.KKKKKK.......",
    nullptr,
};

const char* const GOBLIN_CHIEF[] = {
    "..KK...................KK...",
    ".KiIK.......KK........KIiK..",
    ".KiIK......KyyK.......KIiK..",
    "..KiIK....KyrryK.....KIiK...",
    "...KiIKKKKyyyyyyKKKKKIiK....",
    "....KKyYyYyYyYyYyYyYyKK.....",
    ".....KgggggggggggggggK......",
    "....KgGKKKggggggKKKGgK......",
    "...KggGKeeKggggKeeKGggK.....",
    "...KGgGKKKgggggKKKKGgGK.....",
    "....KGgggggggggggggggK......",
    ".....KggggKiKiKiKgggK.......",
    "......KKggKKKKKKKggKK.......",
    "....KKbBBbKyKyKyKbBBbKK.....",
    "...KbBbbBbbKyyyKbbBbbBbK.KK.",
    "..KbBbKggggggggggggKbBbKKiiK",
    "..KbBKgggGggggGggggKbBKiKKiK",
    "..KbBKgGGKyYyYyKGGgKKbBKKeeK",
    "..KbKKggGKYyYyYKGggKKKbKiKKK",
    "..KbKKKggGKKKKKGggK.KKK.KBK.",
    "..KbKKKBBBrrrrrBBBKK...KBK..",
    "...KK.KBrBBrrrBBrBK...KBK...",
    "......KBBBBBBBBBBBK..KBK....",
    ".......KggK...KggK..KBK.....",
    ".......KggK...KggK.KBK......",
    "......KhhhK...KhhhK.K.......",
    "......KKKKK...KKKKK.........",
    "............................",
    nullptr,
};

const char* const BOSS[] = {
    "..............KKKKKK..............",
    "............KKyyYYyyKK............",
    "...........KyK......KyK...........",
    "..........KY............Y.K.......",
    "...o..........KKKKKK..........u...",
    "..oyo........KxxxxxxK........ucu..",
    "...o........KxVVVVVVxK........u...",
    "...........KxVXXXXXXVxK...........",
    "..KK......KxVXXXXXXXXVxK......KK..",
    ".KvVK....KxVXXeeXXeeXXVxK....KVvK.",
    ".KvVVK...KxVXXoeXXeoXXVxK...KVVvK.",
    ".KvVVVK..KxVXXXXXXXXXXVxK..KVVVvK.",
    "..KvVVVK.KxxVXXXXXXXXVxxK.KVVVvK..",
    "..KvVvVVKKxxxVXXXXXXVxxxKKVVvVvK..",
    "...KvVvVxxVVxxxxyyxxxxVVxxVvVvK...",
    ".b..KvVKxVxxxxxxxxxxxxxxVxKVvK..s.",
    "bgb..KVKxVxxxxxxxxxxxxxxVxKVK..sws",
    ".b.....KKxVxxxxxvVVvxxxxxVxKK...s.",
    "......KxVVxxxxvVXXVvxxxxVVxK......",
    ".....KxVVxxxxvVXXXXVvxxxxVVxK.....",
    "....KxVVxxxxvVXXXXXXVvxxxxVVxK....",
    "....KxVxxxxvVXXXXXXXXVvxxxxVxK....",
    "...KxVxxxxvVXXXXXXXXXXVvxxxxVxK...",
    "...KxVxxxvVXXXXXXXXXXXXVvxxxVxK...",
    "..KxVxxxxVXXXXXXXXXXXXXXVxxxxVxK..",
    "..KxVxxxVXXXXXXXXXXXXXXXXVxxxVxK..",
    ".KxVxxxxVXXXXXXXXXXXXXXXXVxxxxVxK.",
    ".KxVxVxxVXXXXxXXXXXXxXXXXVxxVxVxK.",
    ".KxKxVxKxVXKXXXXXXXXXXKXVxKxVxKxK.",
    "..K.KxK.KxK.KXXXKKXXXK.KxK.KxK.K..",
    ".y...K...K...KXK..KXK...K...K...v.",
    "ywy............................vXv",
    ".y..............................v.",
    "..................................",
    nullptr,
};

const char TRANSPARENT = '.';

const char* const* spriteFor(Portrait portrait) {
    switch (portrait) {
        case Portrait::Knight: return KNIGHT;
        case Portrait::Ranger: return RANGER;
        case Portrait::Sorcerer: return SORCERER;
        case Portrait::GoblinMinion: return GOBLIN_MINION;
        case Portrait::GoblinGeneral: return GOBLIN_GENERAL;
        case Portrait::GoblinChief: return GOBLIN_CHIEF;
        case Portrait::Boss: return BOSS;
    }
    return KNIGHT;
}

const PaletteEntry* lookup(char key) {
    for (const PaletteEntry& entry : PALETTE) {
        if (entry.key == key) return &entry;
    }
    return nullptr;
}

bool terminalHasTrueColor() {
    const char* colorterm = std::getenv("COLORTERM");
    if (!colorterm) return false;
    return std::strstr(colorterm, "truecolor") || std::strstr(colorterm, "24bit");
}

// Nearest xterm-256 colour: the closer of the best 6x6x6 cube entry and the
// best entry on the 24-step grey ramp.
int to256(const PaletteEntry& c) {
    static const int CUBE_LEVELS[6] = {0, 95, 135, 175, 215, 255};
    auto nearestLevel = [](int v) {
        int best = 0;
        for (int i = 1; i < 6; ++i) {
            if (std::abs(CUBE_LEVELS[i] - v) < std::abs(CUBE_LEVELS[best] - v)) best = i;
        }
        return best;
    };
    auto distance = [&c](int r, int g, int b) {
        return (c.r - r) * (c.r - r) + (c.g - g) * (c.g - g) + (c.b - b) * (c.b - b);
    };

    int ri = nearestLevel(c.r), gi = nearestLevel(c.g), bi = nearestLevel(c.b);
    int cubeIndex = 16 + 36 * ri + 6 * gi + bi;
    int cubeDistance = distance(CUBE_LEVELS[ri], CUBE_LEVELS[gi], CUBE_LEVELS[bi]);

    int grey = std::min(23, std::max(0, static_cast<int>(std::lround(((c.r + c.g + c.b) / 3.0 - 8) / 10.0))));
    int greyValue = 8 + 10 * grey;
    int greyDistance = distance(greyValue, greyValue, greyValue);

    return greyDistance < cubeDistance ? 232 + grey : cubeIndex;
}

// `layer` is 38 for foreground or 48 for background.
std::string colorCode(char key, int layer, bool trueColor) {
    const PaletteEntry* c = lookup(key);
    if (!c) return "";
    if (trueColor) {
        return "\033[" + std::to_string(layer) + ";2;" + std::to_string(c->r) + ";" + std::to_string(c->g) + ";" +
               std::to_string(c->b) + "m";
    }
    return "\033[" + std::to_string(layer) + ";5;" + std::to_string(to256(*c)) + "m";
}

const char* const RESET = "\033[0m";
const char* const UPPER_HALF = "▀";  // ▀
const char* const LOWER_HALF = "▄";  // ▄

} // namespace

int width(Portrait portrait) {
    return static_cast<int>(std::strlen(spriteFor(portrait)[0]));
}

void draw(std::ostream& out, Portrait portrait, int areaWidth) {
    const char* const* rows = spriteFor(portrait);
    const int w = width(portrait);
    const std::string indent(std::max(0, (areaWidth - w) / 2), ' ');
    const bool trueColor = terminalHasTrueColor();

    for (int y = 0; rows[y]; y += 2) {
        const char* top = rows[y];
        const char* bottom = rows[y + 1];  // null if the sprite has an odd height

        out << indent;
        for (int x = 0; x < w; ++x) {
            char t = top[x];
            char b = bottom ? bottom[x] : TRANSPARENT;

            if (t == TRANSPARENT && b == TRANSPARENT) {
                out << RESET << ' ';
            } else if (b == TRANSPARENT) {
                out << RESET << colorCode(t, 38, trueColor) << UPPER_HALF;
            } else if (t == TRANSPARENT) {
                out << RESET << colorCode(b, 38, trueColor) << LOWER_HALF;
            } else {
                out << colorCode(t, 38, trueColor) << colorCode(b, 48, trueColor) << UPPER_HALF;
            }
        }
        out << RESET << '\n';
    }
}

} // namespace PixelArt
