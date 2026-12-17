#ifndef WORD_COUNT_APP_H
#define WORD_COUNT_APP_H

#include <string>
#include "word_stat.h"

using namespace std;

class WordCountApp {
private:
    string input_filename;
    string output_filename;
    WordStat stat;

public:
    WordCountApp(const string& in_file, const string& out_file);

    bool run();
};

#endif
