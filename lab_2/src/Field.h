#ifndef FIELD_H
#define FIELD_H

#include <string>
#include <vector>

class Field {
public:
    explicit Field(int width = 40, int height = 20);

    int width() const;
    int height() const;

    bool isAlive(int x, int y) const;
    void setAlive(int x, int y, bool alive);

    std::string toString() const;
    int countNeighbours(int x, int y) const;

private:
    int width_;
    int height_;
    std::vector<std::vector<bool>> cells_;
};

#endif
