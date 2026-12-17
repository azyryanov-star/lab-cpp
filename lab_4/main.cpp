#include "csv_parser.h"
#include "tuple_print.h"

#include <fstream>
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <csv-file>\n";
        return 1;
    }

    std::ifstream input(argv[1]);
    if (!input) {
        std::cerr << "Cannot open " << argv[1] << '\n';
        return 1;
    }

    try {
        CSVParser<int, std::string> parser(input);
        for (const auto& row : parser) {
            std::cout << row << '\n';
        }
    } catch (const CSVError& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
