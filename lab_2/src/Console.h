#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include "Game.h"
#include <string>

class ConsoleUI {
private:
    Game& game_;

    void render() const;
    void showHelp() const;
    bool processCommand(const std::string& commandLine);

public:
    explicit ConsoleUI(Game& game);
    void run();
};

#endif