#pragma once
#include <string>
#include <vector>
#include <map>

// Trie node for suggestions
class SuggestTrie {
public:
    bool isWord = false;
    std::map<char, SuggestTrie*> children;
    ~SuggestTrie();
};

class SuggestIndex {
public:
    SuggestIndex();
    ~SuggestIndex();
    void insert(const std::string& word);
    std::vector<std::string> get_suggestions(const std::string& prefix, int max_suggestions = 5) const;

private:
    SuggestTrie* root;
    void collect(SuggestTrie* node, const std::string& prefix, std::vector<std::string>& results, int max_suggestions) const;
};
