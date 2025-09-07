#include "parser.h"
#include "trie.h"
#include "eval.h"
#include <cassert>
#include <iostream>

int main() {
    Trie t;
    // Build small index
    t.insert("apple", 1);
    t.insert("banana", 2);
    t.insert("cherry", 3);

    // Test expressions
    auto test = [&](const std::string& q, const std::set<int>& exp) {
        Parser p(q);
        auto ast = p.parse();
        auto res = eval(t, ast);
        assert(res == exp);
    };

    test("apple", {1});
    test("banana OR cherry", {2,3});
    test("apple AND banana", {}); 
    test("apple OR banana AND cherry", {1,2,3}); // AND precedence
    test("(apple OR banana) AND cherry", {3});
    std::cout<<"Parser tests passed\n";
    return 0;
}
