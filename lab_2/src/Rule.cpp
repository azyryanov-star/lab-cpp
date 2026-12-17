#include "Rule.h"

#include <stdexcept>

Rule::Rule(const std::string& text) {
    std::size_t slash = text.find('/');
    if (text.size() < 3 || text[0] != 'B' || slash == std::string::npos ||
        slash + 1 >= text.size() || text[slash + 1] != 'S') {
        throw std::invalid_argument("bad rule: " + text);
    }
    born_ = text.substr(1, slash - 1);
    survive_ = text.substr(slash + 2);
    for (const std::string* part : {&born_, &survive_}) {
        bool seen[9] = {};
        for (char digit : *part) {
            if (digit < '0' || digit > '8' || seen[digit - '0']) {
                throw std::invalid_argument("bad rule: " + text);
            }
            seen[digit - '0'] = true;
        }
    }
}

bool Rule::isBorn(int neighbours) const {
    if (neighbours < 0 || neighbours > 8) {
        return false;
    }
    return born_.find(static_cast<char>('0' + neighbours)) != std::string::npos;
}

bool Rule::survives(int neighbours) const {
    if (neighbours < 0 || neighbours > 8) {
        return false;
    }
    return survive_.find(static_cast<char>('0' + neighbours)) != std::string::npos;
}

std::string Rule::toString() const {
    return "B" + born_ + "/S" + survive_;
}
