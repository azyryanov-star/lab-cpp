#ifndef RULE_H
#define RULE_H

#include <string>

class Rule {
public:
    explicit Rule(const std::string& text = "B3/S23");

    bool isBorn(int neighbours) const;
    bool survives(int neighbours) const;

    std::string toString() const;

private:
    std::string born_;
    std::string survive_;
};

#endif