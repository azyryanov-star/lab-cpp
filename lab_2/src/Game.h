#ifndef GAME_H
#define GAME_H

#include "Rule.h"
#include "Field.h"
#include <string>

class Game {
private:
    std::string name_;
    Rule rule_;
    Field field_;
    Field nextField_;
    int step_ = 0;
    void nextGeneration();
public:
    Game(const std::string& name, const Rule& rule, const Field& field);

    void step(int stepsCount = 1);

    const std::string& getName() const;
    const Rule& getRule() const;
    const Field& getField() const;
    int getStep() const;
};

#endif
