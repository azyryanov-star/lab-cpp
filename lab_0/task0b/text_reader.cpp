#include "text_reader.h"

using namespace std;

TextReader::TextReader(const string& in_filename)
    : filename(in_filename) {
}

bool TextReader::open() {
    file.open(filename);
    return file.is_open();
}

bool TextReader::isOpen() const {
    return file.is_open();
}

bool TextReader::readLine(string& line) {
    return static_cast<bool>(getline(file, line));
}

void TextReader::close() {
    if (file.is_open()) {
        file.close();
    }
}
