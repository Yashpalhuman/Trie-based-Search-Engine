#include "suggest_index.h"
#include <cassert>
#include <iostream>

int main() {
    SuggestIndex idx;
    std::vector<std::string> words = {"apple","app","application","banana","band","bandana"};
    for (auto& w : words) idx.insert(w);
    auto s1 = idx.get_suggestions("app");
    assert(s1.size() == 3);
    assert((s1 == std::vector<std::string>{"app","apple","application"}));
    auto s2 = idx.get_suggestions("ban");
    assert(s2.size() == 3);
    std::cout << "Suggestion tests passed\n";
    return 0;
}
