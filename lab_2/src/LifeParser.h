#ifndef LIFE_PARSER_H
#define LIFE_PARSER_H

#include "Game.h"
#include <iosfwd>
#include <string>

std::istream& operator>>(std::istream& in, Game& game);
std::ostream& operator<<(std::ostream& out, const Game& game);

class LifeParser {
public:
    static Game load(const std::string& filename);
    static void save(const std::string& filename, const Game& game);
};

#endif
