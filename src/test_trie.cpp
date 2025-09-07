#include "trie.h"
#include <bits/stdc++.h>
#include <cassert>
#include <iostream>
#include <vector>

int main() {
    Trie t;
    // Insert docIDs
    t.insert("apple", 1);
    t.insert("apple", 2);
    t.insert("banana", 2);
    t.insert("banana", 3);
    t.insert("cherry", 1);

    // Single-term queries
    auto a = t.search("apple");
    assert(a.size() == 2 && a.count(1) && a.count(2));

    auto b = t.search("banana");
    assert(b.size() == 2 && b.count(2) && b.count(3));

    auto c = t.search("cherry");
    assert(c.size() == 1 && c.count(1));

    auto none = t.search("date");
    assert(none.empty());

    // Multi-term AND behavior (simulate)
    std::vector<std::string> terms = {"apple","banana"};
    std::set<int> res = a;
    for (auto& term : terms) {
        auto s = t.search(term);
        std::set<int> tmp;
        std::set_intersection(
            res.begin(), res.end(),
            s.begin(), s.end(),
            std::inserter(tmp, tmp.begin())
        );
        res.swap(tmp);
    }
    // apple ∧ banana → docID=2 only
    assert(res.size() == 1 && res.count(2));

    std::cout << "All Trie unit tests passed.\n";
    return 0;
}
