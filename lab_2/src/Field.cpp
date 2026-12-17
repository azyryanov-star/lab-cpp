#include "Field.h"

#include <stdexcept>

static int wrap(int value, int size) {
    int remainder = value % size;
    return remainder < 0 ? remainder + size : remainder;
}

Field::Field(int width, int height) : width_(width), height_(height) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("field size must be positive");
    }
    cells_.assign(height, std::vector<bool>(width, false));
}

int Field::width() const {
    return width_;
}

int Field::height() const {
    return height_;
}

bool Field::isAlive(int x, int y) const {
    return cells_[wrap(y, height_)][wrap(x, width_)];
}

void Field::setAlive(int x, int y, bool alive) {
    cells_[wrap(y, height_)][wrap(x, width_)] = alive;
}

int Field::countNeighbours(int x, int y) const {
    x = wrap(x, width_);
    y = wrap(y, height_);
    int count = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) {
                continue;
            }
            if (isAlive(x + dx, y + dy)) {
                ++count;
            }
        }
    }
    return count;
}

std::string Field::toString() const {
    std::string result;
    for (const auto& row : cells_) {
        for (bool alive : row) result += alive ? "██" : "░░";
        result += '\n';
    }
    return result;
}
