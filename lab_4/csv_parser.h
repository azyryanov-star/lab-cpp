#pragma once

#include "csv_reader.h"

#include <cstddef>
#include <iterator>
#include <optional>
#include <sstream>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>

template <class... Types>
class CSVParser {
    static_assert(sizeof...(Types) > 0, "CSVParser requires at least one column");

public:
    using Row = std::tuple<Types...>;

private:
    using Fields = Reader::Fields;

    Reader reader_;
    std::size_t skipRows_;
    bool started_ = false;
    std::optional<Row> current_;

    template <class T>
    T convert(const Field& field, std::size_t column) const {
        if constexpr (std::is_same_v<T, std::string>) {
            return field.text;
        } else {
            std::istringstream valueStream(field.text);
            T value{};
            if (!(valueStream >> value) ||
                (valueStream >> std::ws).peek() != std::char_traits<char>::eof()) {
                throw CSVError(reader_.row(), column, field.start, "invalid field value");
            }
            return value;
        }
    }

    template <std::size_t... Indices>
    Row convertRow(const Fields& fields, std::index_sequence<Indices...>) const {
        return Row{convert<Types>(fields[Indices], Indices + 1)...};
    }

    void advance() {
        current_.reset();
        Fields fields;
        if (!reader_.read(fields)) {
            return;
        }
        if (fields.size() < sizeof...(Types)) {
            throw CSVError(reader_.row(), fields.size() + 1, reader_.endPosition(), "missing field");
        }
        if (fields.size() > sizeof...(Types)) {
            throw CSVError(reader_.row(), sizeof...(Types) + 1, fields[sizeof...(Types)].start,
                           "extra field");
        }
        current_.emplace(convertRow(fields, std::index_sequence_for<Types...>{}));
    }

public:
    class Iterator {
    private:
        CSVParser* parser_ = nullptr;

        friend class CSVParser;

        explicit Iterator(CSVParser* parser) : parser_(parser) {}

        CSVParser* activeParser() const {
            return parser_ && parser_->current_ ? parser_ : nullptr;
        }

    public:
        using iterator_category = std::input_iterator_tag;
        using value_type = Row;
        using difference_type = std::ptrdiff_t;
        using pointer = const Row*;
        using reference = const Row&;

        Iterator() = default;

        reference operator*() const { return *parser_->current_; }
        pointer operator->() const { return &**this; }

        Iterator& operator++() {
            parser_->advance();
            return *this;
        }

        struct PostfixValue {
            Row row;
            const Row& operator*() const { return row; }
        };

        PostfixValue operator++(int) {
            PostfixValue previous{**this};
            ++*this;
            return previous;
        }

        friend bool operator==(const Iterator& left, const Iterator& right) {
            return left.activeParser() == right.activeParser();
        }

        friend bool operator!=(const Iterator& left, const Iterator& right) {
            return !(left == right);
        }
    };

    explicit CSVParser(std::istream& input, std::size_t skipRows = 0, CSVFormat format = {})
        : reader_(input, format), skipRows_(skipRows) {}

    CSVParser(const CSVParser&) = delete;
    CSVParser& operator=(const CSVParser&) = delete;

    Iterator end() const { return Iterator(); }

    Iterator begin() {
        if (!started_) {
            started_ = true;
            Fields skipped;
            for (std::size_t i = 0; i < skipRows_; ++i) {
                if (!reader_.read(skipped)) {
                    return end();
                }
            }
            advance();
        }
        return current_ ? Iterator(this) : end();
    }
};
