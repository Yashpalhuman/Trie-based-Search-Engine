#include "trie.h"
#include <algorithm>

Trie::~Trie() {
    destroy();
}

void Trie::destroy() {
    for (auto& [c, node] : children) {
        if (node) {
            node->destroy();
            delete node;
        }
    }
    children.clear();
    docIDs.clear();
}

void Trie::insert(const std::string& term, int docID) {
    Trie* cur = this;
    for (char ch : term) {
        if (!cur->children.count(ch)) {
            cur->children[ch] = new Trie();
        }
        cur = cur->children[ch];
    }
    cur->docIDs.insert(docID);
}

const std::set<int>& Trie::search(const std::string& term) const {
    const Trie* cur = this;
    for (char ch : term) {
        auto it = cur->children.find(ch);
        if (it == cur->children.end()) {
            static const std::set<int> emptySet;
            return emptySet;
        }
        cur = it->second;
    }
    return cur->docIDs;
}
