#include "csv_reader.h"

#include <utility>

CSVError::CSVError(std::size_t row, std::size_t column, Position position,
                   const std::string& message)
    : std::runtime_error("CSV row " + std::to_string(row) +
                         ", column " + std::to_string(column) +
                         " (file line " + std::to_string(position.line) +
                         ", byte column " + std::to_string(position.column) + "): " + message),
      row_(row), column_(column), position_(position) {}

using Traits = std::char_traits<char>;

Reader::Reader(std::istream& input, CSVFormat format)
    : input_(input), format_(format) {
    if (format.rowSeparator == format.columnSeparator ||
        format.rowSeparator == format.quote || format.columnSeparator == format.quote) {
        throw std::invalid_argument("CSV separators and quote must be distinct");
    }
}

bool Reader::startsWindowsNewline(int ch, bool quoted) {
    if (quoted || ch != '\r' || format_.rowSeparator != '\n') {
        return false;
    }
    if (format_.columnSeparator == '\r' || format_.quote == '\r') {
        return false;
    }
    return input_.peek() == '\n';
}

bool Reader::isFieldEnd(int ch) const {
    return ch == Traits::eof() ||
           ch == Traits::to_int_type(format_.columnSeparator) ||
           ch == Traits::to_int_type(format_.rowSeparator);
}

int Reader::readFromStream(std::size_t column, bool quoted) {
    int ch = Traits::eof();
    try {
        ch = input_.get();
        if (startsWindowsNewline(ch, quoted)) {
            ch = input_.get();
        }
    } catch (const std::ios_base::failure&) {
        if (!input_.eof() || input_.bad()) {
            throw CSVError(row_, column, current_, "input stream failed");
        }
    }
    if (input_.bad() || (input_.fail() && !input_.eof())) {
        throw CSVError(row_, column, current_, "input stream failed");
    }
    return ch;
}

int Reader::readChar(std::size_t column, bool quoted) {
    current_ = next_;
    const int ch = readFromStream(column, quoted);
    if (ch == Traits::eof()) {
        return ch;
    }

    if (ch == '\n') {
        ++next_.line;
        next_.column = 1;
    } else {
        ++next_.column;
    }
    return ch;
}

int Reader::readQuoted(std::string& text, std::size_t column) {
    const int quote = Traits::to_int_type(format_.quote);
    while (true) {
        const int ch = readChar(column, true);
        if (ch == Traits::eof()) {
            throw CSVError(row_, column, current_, "unclosed quoted field");
        }
        if (ch != quote) {
            text += Traits::to_char_type(ch);
            continue;
        }

        const int next = readChar(column);
        if (next != quote) {
            return next;
        }
        text += format_.quote;
    }
}

bool Reader::read(Fields& fields) {
    fields.clear();
    ++row_;
    int ch = readChar(1);
    if (ch == Traits::eof()) {
        return false;
    }

    const int columnSeparator = Traits::to_int_type(format_.columnSeparator);
    const int quote = Traits::to_int_type(format_.quote);

    while (true) {
        const auto column = fields.size() + 1;
        Field field{"", current_};
        if (ch == quote) {
            ch = readQuoted(field.text, column);
            if (!isFieldEnd(ch)) {
                throw CSVError(row_, column, current_, "expected a separator after closing quote");
            }
        } else {
            while (!isFieldEnd(ch)) {
                if (ch == quote) {
                    throw CSVError(row_, column, current_, "quote inside an unquoted field");
                }
                field.text += Traits::to_char_type(ch);
                ch = readChar(column);
            }
        }

        fields.push_back(std::move(field));
        if (ch != columnSeparator) {
            return true;
        }
        ch = readChar(column + 1);
    }
}
