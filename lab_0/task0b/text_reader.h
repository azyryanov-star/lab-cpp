#ifndef TEXT_READER_H
#define TEXT_READER_H

#include <string>
#include <fstream>

using namespace std;

class TextReader {
private:
    string filename;
    ifstream file;

public:
    TextReader(const string& in_filename);

    bool open();
    bool isOpen() const;
    bool readLine(string& line);
    void close();
};

#endif
