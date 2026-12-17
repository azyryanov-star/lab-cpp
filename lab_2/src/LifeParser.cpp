#include "LifeParser.h"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <vector>

static Rule readRule(std::istream& input) {
    std::string text;
    std::string extra;
    if (input >> text && !(input >> extra)) {
        std::string cleaned;
        bool seen[9]{};
        bool repeated = false;
        for (char c : text) {
            if (c == '/') std::fill(std::begin(seen), std::end(seen), false);
            if (c >= '0' && c <= '8') {
                if (seen[c - '0']) {
                    repeated = true;
                    continue;
                }
                seen[c - '0'] = true;
            }
            cleaned += c;
        }
        try {
            Rule rule(cleaned);
            if (repeated) std::cerr << "Warning: repeated rule digits; using " << cleaned << '\n';
            return rule;
        } catch (const std::invalid_argument&) {}
    }
    std::cerr << "Warning: invalid rule; using B3/S23\n";
    return Rule();
}

static Field buildField(int width, int height,
                        const std::vector<std::pair<int, int>>& cells) {
    Field field(width, height);
    for (const auto& [x, y] : cells) {
        if (field.isAlive(x, y)) std::cerr << "Warning: duplicate cell\n";
        field.setAlive(x, y, true);
    }
    return field;
}

static std::pair<int, int> readCoordinates(const std::string& line, std::size_t lineNumber) {
    std::istringstream input(line);
    int x, y;
    if (!(input >> x >> y) || !(input >> std::ws).eof()) {
        throw std::runtime_error("Line " + std::to_string(lineNumber) + ": invalid coordinates");
    }
    return {x, y};
}

static Game readUniverse(std::istream& in) {
    std::string line;
    std::getline(in, line);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line != "#Life 1.06") throw std::runtime_error("Expected #Life 1.06");

    std::string name = "Untitled";
    Rule rule;
    int width = 40, height = 20;
    bool hasName = false;
    bool hasRule = false;
    bool hasSize = false;
    std::size_t lineNumber = 1;
    std::vector<std::pair<int, int>> aliveCells;

    while (std::getline(in, line)) {
        ++lineNumber;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        std::istringstream input(line);
        std::string tag;
        if (!(input >> tag)) continue;

        if (tag == "#N") {
            if (hasName) std::cerr << "Warning: repeated #N; using last value\n";
            hasName = static_cast<bool>(std::getline(input >> std::ws, name));
            if (!hasName) name = "Untitled";
        } else if (tag == "#R") {
            if (hasRule) std::cerr << "Warning: repeated #R; using last value\n";
            rule = readRule(input);
            hasRule = true;
        } else if (tag == "#S") {
            if (hasSize) std::cerr << "Warning: repeated #S; using last value\n";
            if (!(input >> width >> height) || width <= 0 || height <= 0 ||
                !(input >> std::ws).eof()) {
                throw std::runtime_error("Line " + std::to_string(lineNumber) +
                                         ": invalid field size");
            }
            hasSize = true;
        } else if (tag.front() != '#') {
            aliveCells.push_back(readCoordinates(line, lineNumber));
        }
    }
    if (in.bad() || !in.eof()) {
        throw std::runtime_error("Error reading universe");
    }
    in.clear(std::ios::eofbit);
    if (!hasName) std::cerr << "Warning: missing #N; using Untitled\n";
    if (!hasRule) std::cerr << "Warning: missing #R; using B3/S23\n";
    if (!hasSize) std::cerr << "Warning: missing #S; using 40x20\n";

    return Game(name, rule, buildField(width, height, aliveCells));
}

std::istream& operator>>(std::istream& in, Game& game) {
    game = readUniverse(in);
    return in;
}

Game LifeParser::load(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) throw std::runtime_error("Cannot read: " + filename);
    return readUniverse(file);
}

std::ostream& operator<<(std::ostream& out, const Game& game) {
    out << "#Life 1.06\n#N " << game.getName()
         << "\n#R " << game.getRule().toString() << "\n";
    const Field& field = game.getField();
    out << "#S " << field.width() << " " << field.height() << "\n";
    for (int y = 0; y < field.height(); ++y) {
        for (int x = 0; x < field.width(); ++x) {
            if (field.isAlive(x, y)) out << x << " " << y << "\n";
        }
    }
    return out;
}

void LifeParser::save(const std::string& filename, const Game& game) {
    std::ofstream file(filename);
    if (!file) throw std::runtime_error("Cannot write: " + filename);
    file << game;
    file.close();
    if (!file) {
        throw std::runtime_error("Error writing or closing file: " + filename);
    }
}
