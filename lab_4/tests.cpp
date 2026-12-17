#include "csv_parser.h"
#include "tuple_print.h"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

using Row = std::tuple<int, std::string>;

static void check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

static void testTupleOutput() {
    std::ostringstream out;
    out << std::tuple<>{} << ' ' << Row{7, "hello"} << ' ' << std::tuple<int>{3};
    check(out.str() == "() (7, hello) (3)", "Не совпал вывод кортежей");

    std::wostringstream wide;
    wide << std::tuple<int, int>{1, 2};
    check(wide.str() == L"(1, 2)", "Не совпал вывод в широкий поток");

    std::ostringstream nested;
    nested << std::make_tuple(std::make_tuple(5));
    check(nested.str() == "((5))", "Не совпал вывод вложенного кортежа");
}

static void testLazyIteration() {
    std::istringstream input("id,name\n1,one\n2,two\n");
    CSVParser<int, std::string> parser(input, 1);
    check(input.tellg() == 0, "Конструктор начал чтение");

    auto it = parser.begin();
    auto copy = parser.begin();
    check(it == copy && input.peek() == '2', "begin прочитал лишнюю запись");
    check(*it++ == Row{1, "one"}, "Постфиксный ++ потерял старую запись");
    check(*copy == Row{2, "two"}, "Копии итератора расходятся");
    check(std::get<0>(*it.operator->()) == 2, "operator-> вернул другую запись");
    ++it;
    check(it == parser.end() && copy == parser.end(), "Итераторы не дошли до конца");
    check(parser.begin() == parser.end(), "Повторный begin перезапустил чтение");
}

static void testQuotedFields() {
    std::istringstream input("1,\"red,blue\"\r\n2,\"two\r\nlines\"\n"
                             "3,\"say \"\"hi\"\"\"\n4,");
    CSVParser<int, std::string> parser(input);
    const std::vector<Row> rows(parser.begin(), parser.end());
    const std::vector<Row> expected{
        {1, "red,blue"}, {2, "two\r\nlines"}, {3, "say \"hi\""}, {4, ""}
    };
    check(rows == expected, "Ошибка чтения кавычек, переноса строки или пустого поля");
}

static void testCustomFormat() {
    std::istringstream input("header|'two;lines';1|'it''s|ok';2|yes;");
    CSVParser<int, std::string> parser(input, 1, {';', '|', '\''});
    const std::vector<Row> rows(parser.begin(), parser.end());
    check(rows == std::vector<Row>{{1, "it's|ok"}, {2, "yes"}}, "Ошибка настройки формата");
}

static void testFieldTypes() {
    using Sample = std::tuple<std::string, double, int>;
    std::istringstream input(" sample ,1.25,-3\n");
    CSVParser<std::string, double, int> parser(input);
    check(*parser.begin() == Sample{" sample ", 1.25, -3}, "Ошибка преобразования типов");
}

static void testEmptyInput() {
    std::istringstream empty;
    CSVParser<int> emptyParser(empty);
    check(emptyParser.begin() == emptyParser.end(), "Пустой поток дал запись");

    std::istringstream header("header");
    CSVParser<int> skipParser(header, 2);
    check(skipParser.begin() == skipParser.end(), "Ошибка пропуска записей до EOF");

    std::istringstream blankLine("\n");
    CSVParser<std::string> blankParser(blankLine);
    auto it = blankParser.begin();
    check(it != blankParser.end() && std::get<0>(*it).empty(), "Пустая строка потеряна");
    check(++it == blankParser.end(), "Лишняя запись после последнего переноса");
}

static void expectError(const std::string& record, std::size_t field,
                 std::size_t line, std::size_t byteColumn) {
    std::istringstream input("1,\"two\nlines\"\r\n" + record);
    CSVParser<int, std::string> parser(input);
    auto it = parser.begin();
    check(*it == Row{1, "two\nlines"}, "Первая корректная запись потеряна");
    try {
        ++it;
    } catch (const CSVError& error) {
        if (error.row() != 2 || error.column() != field ||
            error.line() != line || error.byteColumn() != byteColumn) {
            throw std::runtime_error("Неверные координаты для «" + record + "»: " + error.what());
        }
        return;
    }
    throw std::runtime_error("Ожидалась ошибка CSV для «" + record + "»");
}

static void testInvalidRecords() {
    expectError("12x,oops", 1, 3, 1);
    expectError("9999999999999999999999,oops", 1, 3, 1);
    expectError("1", 2, 3, 2);
    expectError("1,a,b", 3, 3, 5);
    expectError("1,\"ab\ncd", 2, 4, 3);
    expectError("1,\"ok\"x", 2, 3, 7);
    expectError("1,un\"quoted", 2, 3, 5);
}

static void testInvalidFormat() {
    std::istringstream input;
    for (CSVFormat format : {CSVFormat{';', ';', '"'}, CSVFormat{';', ',', ';'},
                             CSVFormat{'\n', ',', ','}}) {
        try {
            CSVParser<int> parser(input, 0, format);
        } catch (const std::invalid_argument&) {
            continue;
        }
        throw std::runtime_error("Принят формат с совпадающими служебными символами");
    }
}

int main() {
    try {
        testTupleOutput();
        testLazyIteration();
        testQuotedFields();
        testCustomFormat();
        testFieldTypes();
        testEmptyInput();
        testInvalidRecords();
        testInvalidFormat();
    } catch (const std::exception& error) {
        std::cerr << "Тест не прошёл: " << error.what() << '\n';
        return 1;
    }
    std::cout << "Все тесты CSV прошли\n";
}
