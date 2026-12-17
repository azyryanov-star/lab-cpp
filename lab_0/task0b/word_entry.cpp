#include "word_entry.h"

using namespace std;

WordEntry::WordEntry(const string* entry_word, int entry_count)
    : word(entry_word), count(entry_count) {
}

const string& WordEntry::getWord() const {
    return *word;
}

int WordEntry::getCount() const {
    return count;
}

bool compareWords(const WordEntry& a, const WordEntry& b) {
    return a.getCount() > b.getCount();
}
