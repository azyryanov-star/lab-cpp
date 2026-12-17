#ifndef WORD_STAT_H
#define WORD_STAT_H

#include <unordered_map>
#include <list>
#include <string>
#include "word_entry.h"

using namespace std;

class WordStat {
private:
    unordered_map<string, int> word_counts;
    int total_words;

    void finishWord(string& word);

public:
    WordStat();

    bool readInput(const string& filename);

    void addLine(const string& line);

    int getTotalWords() const;

    list<WordEntry> getSortedList() const;
};

#endif
