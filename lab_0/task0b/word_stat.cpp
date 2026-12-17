#include "word_stat.h"

#include "text_reader.h"

#include <iostream>
#include <cctype>

using namespace std;

WordStat::WordStat()
    : total_words(0) {
}

void WordStat::finishWord(string& word) {
    if (word.empty()) return;
    word_counts[word]++;
    total_words++;
    word.clear();
}

void WordStat::addLine(const string& line) {
    string current_word;

    for (char ch : line) {
        if (isalnum(static_cast<unsigned char>(ch))) {
            current_word += ch;
        } else {
            finishWord(current_word);
        }
    }

    finishWord(current_word);
}

int WordStat::getTotalWords() const {
    return total_words;
}

list<WordEntry> WordStat::getSortedList() const {
    list<WordEntry> words_list;

    for (const auto& [word, count] : word_counts) {
        words_list.emplace_back(&word, count);
    }

    words_list.sort(compareWords);

    return words_list;
}

bool WordStat::readInput(const string& filename) {
    TextReader reader(filename);
    if (!reader.open()) {
        cerr << "Error: Could not open input file " << filename << "\n";
        return false;
    }

    word_counts.clear();
    total_words = 0;
    string line;
    while (reader.readLine(line)) {
        addLine(line);
    }
    reader.close();
    return true;
}
