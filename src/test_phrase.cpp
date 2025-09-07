#include "phrase_index.h"
#include "tokenizer.h"
#include <cassert>
#include <iostream>

int main() {
    PhraseIndex index;
    Tokenizer tokenizer({});

    // Add mock docs
    // doc 0: "the quick brown fox"
    index.add("the", 0, 0);
    index.add("quick", 0, 1);
    index.add("brown", 0, 2);
    index.add("fox", 0, 3);

    // doc 1: "quick brown fox jumps"
    index.add("quick", 1, 0);
    index.add("brown", 1, 1);
    index.add("fox", 1, 2);
    index.add("jumps", 1, 3);

    std::vector<std::string> phrase1 = {"quick", "brown", "fox"};
    auto res1 = phrase_query(index, phrase1);
    assert(res1.count(0) == 1);
    assert(res1.count(1) == 1);

    std::vector<std::string> phrase2 = {"brown", "fox", "jumps"};
    auto res2 = phrase_query(index, phrase2);
    assert(res2.count(0) == 0);
    assert(res2.count(1) == 1);

    std::vector<std::string> phrase3 = {"fox", "brown"};
    auto res3 = phrase_query(index, phrase3);
    assert(res3.empty());

    std::cout << "Phrase query tests passed.\n";
    return 0;
}
