#include "Game.h"
#include <stdexcept>
#include <limits>
#include <string>
#include <utility>

Game::Game(const std::string& name, 
           const Rule& rule, 
           const Field& field)
    : name_(name), rule_(rule), field_(field),
      nextField_(field.width(), field.height()) {}

const std::string& Game::getName() const { return name_; }
const Rule& Game::getRule() const { return rule_; }
const Field& Game::getField() const { return field_; }
int Game::getStep() const { return step_; }

void Game::step(int steps) {
    if (steps < 0) {
        throw std::invalid_argument("Step count cannot be negative: " + std::to_string(steps));
    }

    if (steps > std::numeric_limits<int>::max() - step_) {
        throw std::overflow_error("Iteration counter overflow");
    }

    for (int i = 0; i < steps; ++i) {
        nextGeneration();
    }
}

void Game::nextGeneration() {
    for (int y = 0; y < field_.height(); ++y) {
        for (int x = 0; x < field_.width(); ++x) {
            int neighbours = field_.countNeighbours(x, y);
            bool currentlyAlive = field_.isAlive(x, y);

            bool nextAlive = currentlyAlive
                ? rule_.survives(neighbours)
                : rule_.isBorn(neighbours);
            nextField_.setAlive(x, y, nextAlive);
        }
    }

    std::swap(field_, nextField_);
    step_++;
}
