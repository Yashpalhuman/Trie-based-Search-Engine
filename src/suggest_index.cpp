#include "suggest_index.h"
#include <queue>

SuggestTrie::~SuggestTrie() {
    for (auto& [c, child] : children) delete child;
}

SuggestIndex::SuggestIndex() {
    root = new SuggestTrie();
}

SuggestIndex::~SuggestIndex() {
    delete root;
}

void SuggestIndex::insert(const std::string& word) {
    SuggestTrie* cur = root;
    for (char c : word) {
        if (!cur->children.count(c)) cur->children[c] = new SuggestTrie();
        cur = cur->children[c];
    }
    cur->isWord = true;
}

std::vector<std::string> SuggestIndex::get_suggestions(const std::string& prefix, int max_suggestions) const {
    std::vector<std::string> results;
    SuggestTrie* cur = root;
    for (char c : prefix) {
        auto it = cur->children.find(c);
        if (it == cur->children.end()) return results;
        cur = it->second;
    }
    collect(cur, prefix, results, max_suggestions);
    return results;
}

void SuggestIndex::collect(SuggestTrie* node, const std::string& prefix,
                           std::vector<std::string>& results, int max_suggestions) const {
    if (!node || results.size() >= max_suggestions) return;
    if (node->isWord) results.push_back(prefix);
    for (auto& [c, child] : node->children) {
        if (results.size() >= max_suggestions) break;
        collect(child, prefix + c, results, max_suggestions);
    }
}
