#include "word_count_app.h"

#include <iostream>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cout << "Usage: " << argv[0] << " <input_file.txt> <output_file.csv>\n";
        return 1;
    }

    WordCountApp app(argv[1], argv[2]);

    if (!app.run()) {
        return 1;
    }

    cout << "Done! Results saved.\n";
    return 0;
}
