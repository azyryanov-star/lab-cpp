#ifndef WORD_ENTRY_H
#define WORD_ENTRY_H

#include <string>

using namespace std;

class WordEntry {
private:
    const string* word;
    int count;

public:
    WordEntry(const string* entry_word, int entry_count);

    const string& getWord() const;
    int getCount() const;
};

bool compareWords(const WordEntry& a, const WordEntry& b);

#endif
