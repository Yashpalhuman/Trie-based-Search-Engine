#include "tokenizer.h"
#include "utilities.h"
#include <cassert>
#include <iostream>

int main() {
    std::unordered_set<std::string> stops;
    load_stopwords("data/stopwords.txt", stops);
    Tokenizer tk(stops);

    std::string line = "The quick, brown FOX! jumps over the lazy dog.";
    auto tokens = tk.tokenize(line);

    // Expected: {"quick","brown","fox","jumps","over","lazy","dog"}
    std::vector<std::string> expected = 
        {"quick","brown","fox","jumps","over","lazy","dog"};
    assert(tokens == expected);

    std::cout << "Tokenizer unit test passed\n";
    return 0;
}
