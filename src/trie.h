#pragma once
#include <map>
#include <set>
#include <string>
#include <vector>

class Trie {
public:
    Trie() : children(), docIDs() {}
    ~Trie();

    // Insert a single term for document docID
    void insert(const std::string& term, int docID);

    // Return the set of docIDs containing exactly term
    const std::set<int>& search(const std::string& term) const;

private:
    std::map<char, Trie*> children;
    std::set<int> docIDs;

    // Helper for recursive deletion
    void destroy();
};
