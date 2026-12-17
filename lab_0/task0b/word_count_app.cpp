#include "word_count_app.h"
#include "csv_writer.h"

using namespace std;

WordCountApp::WordCountApp(const string& in_file, const string& out_file)
    : input_filename(in_file), output_filename(out_file) {
}

bool WordCountApp::run() {
    if (!stat.readInput(input_filename)) {
        return false;
    }

    CsvWriter writer(output_filename);
    return writer.write(stat);
}
