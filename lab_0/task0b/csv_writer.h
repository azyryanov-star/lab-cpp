#ifndef CSV_WRITER_H
#define CSV_WRITER_H

#include <string>
#include <fstream>
#include "word_entry.h"
#include "word_stat.h"

using namespace std;

class CsvWriter {
private:
    string filename;
    ofstream file;
    bool open();
    bool isOpen() const;
    void writeHeader();
    void writeRow(const WordEntry& entry, int total_words);
    void close();

public:
    CsvWriter(const string& out_filename);

    bool write(const WordStat& stat);

    
};

#endif
