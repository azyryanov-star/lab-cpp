#ifndef ARGUMENTS_H
#define ARGUMENTS_H

#include <string>

class Arguments {
public:
    Arguments(int argc, char* argv[]);
    static void showUsage();

    std::string input;
    std::string output;
    int iterations = -1;
    bool help = false;
};

#endif
