#pragma once

#include <cstddef>
#include <istream>
#include <stdexcept>
#include <string>
#include <vector>

struct CSVFormat {
    char rowSeparator = '\n';
    char columnSeparator = ',';
    char quote = '"';
};

struct Position {
    std::size_t line = 1;
    std::size_t column = 1;
};

struct Field {
    std::string text;
    Position start;
};

class CSVError : public std::runtime_error {
public:
    CSVError(std::size_t row, std::size_t column, Position position,
             const std::string& message);

    std::size_t row() const noexcept { return row_; }
    std::size_t column() const noexcept { return column_; }
    std::size_t line() const noexcept { return position_.line; }
    std::size_t byteColumn() const noexcept { return position_.column; }

private:
    std::size_t row_;
    std::size_t column_;
    Position position_;
};

class Reader {
public:
    using Fields = std::vector<Field>;

    Reader(std::istream& input, CSVFormat format);
    bool read(Fields& fields);
    std::size_t row() const { return row_; }
    Position endPosition() const { return current_; }

private:
    bool startsWindowsNewline(int ch, bool quoted);
    bool isFieldEnd(int ch) const;
    int readFromStream(std::size_t column, bool quoted);
    int readChar(std::size_t column, bool quoted = false);
    int readQuoted(std::string& text, std::size_t column);

    std::istream& input_;
    CSVFormat format_;
    std::size_t row_ = 0;
    Position current_;
    Position next_;
};
