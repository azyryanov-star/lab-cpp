#include "Arguments.h"
#include "Console.h"
#include <iostream>
#include "LifeParser.h"

static Game defaultGame() {
    Field field;
    field.setAlive(2, 1, true);
    field.setAlive(3, 2, true);
    field.setAlive(1, 3, true);
    field.setAlive(2, 3, true);
    field.setAlive(3, 3, true);
    return Game("Glider", Rule(), field);
}

int main(int argc, char* argv[]) {
    try {
        Arguments args(argc, argv);
        if (args.help) {
            Arguments::showUsage();
            return 0;
        }
        Game game = args.input.empty() ? defaultGame() : LifeParser::load(args.input);
        if (args.iterations >= 0) {
            game.step(args.iterations);
            LifeParser::save(args.output, game);
        } else {
            ConsoleUI console(game);
            console.run();
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        Arguments::showUsage();
        return 1;
    }
}
