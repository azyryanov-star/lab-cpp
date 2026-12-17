#include "Arguments.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

void Arguments::showUsage() {
    std::cout << "Usage: ./life [input.life] [-i n | --iterations=n] "
                 "[-o file | --output=file]\n"
                 "Offline example: ./life examples/blinker.life -i 4 -o result.life\n"
                 "With -o alone, the game advances one generation.\n"
                 "File format (one entry per line):\n"
                 "  #Life 1.06\n  #N Universe name\n  #R B3/S23\n  #S 10 8\n  2 3\n"
                 "#S gives width and height. Each x y pair marks one live cell.\n";
}

Arguments::Arguments(int argc, char* argv[]) {
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i], value;
        if (arg == "-h" || arg == "--help") {
            help = true;
            return;
        }
        auto equal = arg.find('=');
        if (!arg.empty() && arg[0] == '-' && equal != std::string::npos) {
            value = arg.substr(equal + 1);
            arg = arg.substr(0, equal);
        } else if (arg == "-i" || arg == "-o") {
            if (++i == argc) throw std::invalid_argument("Missing value for " + arg);
            value = argv[i];
        } else if (!arg.empty() && arg[0] != '-' && input.empty()) {
            input = arg;
            continue;
        }
        if (arg == "-i" || arg == "--iterations") {
            std::istringstream number(value);
            if (!(number >> iterations) || iterations < 0 || !(number >> std::ws).eof())
                throw std::invalid_argument("Invalid iteration count: " + value);
        } else if (arg == "-o" || arg == "--output") {
            if (value.empty() || value[0] == '-')
                throw std::invalid_argument("Invalid output filename");
            output = value;
        } else {
            throw std::invalid_argument("Unexpected argument: " + arg);
        }
    }
    if (iterations < 0 && output.empty()) return;
    if (output.empty() || input.empty())
        throw std::invalid_argument("Offline mode requires input and output files");
    if (iterations < 0) iterations = 1;
}
