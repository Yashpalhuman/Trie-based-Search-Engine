#include "utilities.h"
#include "tokenizer.h"
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage:\n"
                  << "  reversed_index <corpus_dir>\n"
                  << "  bm25 <corpus_dir>\n";
        return 1;
    }

    std::unordered_set<std::string> stops;
    load_stopwords("data/stopwords.txt", stops);
    Tokenizer tk(stops);

    std::cout << "Driver stub: choose either reversed_index or bm25 target.\n";
    return 0;
}
