#include "csv_writer.h"

#include <iomanip>
#include <iostream>

using namespace std;

CsvWriter::CsvWriter(const string& out_filename)
    : filename(out_filename) {
}

bool CsvWriter::open() {
    file.open(filename);
    return file.is_open();
}

bool CsvWriter::isOpen() const {
    return file.is_open();
}

void CsvWriter::writeHeader() {
    file << "Слово,Частота,Частота (в %)\n";
    file << fixed << setprecision(2);
}

void CsvWriter::writeRow(const WordEntry& entry, int total_words) {
    double percentage = 0.0;
    if (total_words > 0) {
        percentage = (static_cast<double>(entry.getCount()) / total_words) * 100.0;
    }

    file << entry.getWord() << ","
         << entry.getCount() << ","
         << percentage << "%\n";
}

void CsvWriter::close() {
    if (file.is_open()) {
        file.close();
    }
}

bool CsvWriter::write(const WordStat& stat) {
    if (!open()) {
        cerr << "Error: Could not open output file " << filename << "\n";
        return false;
    }

    writeHeader();
    const list<WordEntry> words = stat.getSortedList();
    const int total = stat.getTotalWords();
    for (const WordEntry& entry : words) {
        writeRow(entry, total);
    }

    close();
    if (file.fail()) {
        cerr << "Error: Could not write output file " << filename << "\n";
        return false;
    }
    return true;
}
