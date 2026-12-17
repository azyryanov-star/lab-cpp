#include "Console.h"
#include "LifeParser.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

ConsoleUI::ConsoleUI(Game& game) : game_(game) {}

void ConsoleUI::render() const {
    const Field& field = game_.getField();
    std::cout << "=== Universe: " << game_.getName() << " ===\n";
    std::cout << "Rule: " << game_.getRule().toString()
              << " | Step: " << game_.getStep() << "\n\n";
    std::cout << field.toString() << std::endl;
}

void ConsoleUI::showHelp() const {
    std::cout << "Available commands:\n"
              << "  tick <n> (t <n>) - calculate n steps (default: 1)\n"
              << "  dump <file>      - save universe to file\n"
              << "  load <file>      - load universe from file\n"
              << "  help             - show this help message\n"
              << "  exit             - quit the game\n\n";
}

static int optionalNumber(std::istream& input, int fallback) {
    input >> std::ws;
    if (input.eof()) return fallback;
    int value;
    if (!(input >> value) || value < 0 || !(input >> std::ws).eof())
        throw std::invalid_argument("Expected one non-negative integer");
    return value;
}

bool ConsoleUI::processCommand(const std::string& commandLine) {
    std::istringstream ss(commandLine);
    std::string cmd;
    ss >> cmd;
    if (cmd.empty()) return true;

    try {
        std::string extra;
        if (cmd == "exit" || cmd == "help") {
            if (ss >> extra) throw std::invalid_argument("Unexpected command argument");
            if (cmd == "exit") return false;
            showHelp();
        } else if (cmd == "tick" || cmd == "t") {
            game_.step(optionalNumber(ss, 1));
            render();
        } else if (cmd == "dump" || cmd == "load") {
            std::string filename;
            if (!(ss >> filename) || (ss >> extra)) {
                throw std::invalid_argument(cmd + " requires one filename");
            }
            if (cmd == "load") {
                game_ = LifeParser::load(filename);
                render();
            } else {
                LifeParser::save(filename, game_);
                std::cout << "Saved to " << filename << "\n";
            }
        } else {
            throw std::invalid_argument("Unknown command: " + cmd);
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        showHelp();
    }
    return true;
}

void ConsoleUI::run() {
    render();
    showHelp();
    for (std::string line; std::cout << "> " && std::getline(std::cin, line); ) {
        if (!processCommand(line)) break;
    }
}