#include "bm25_index.h"

void DocumentLengthTable::add(int docID, int length) {
    lengths[docID] = length;
}

int DocumentLengthTable::get_length(int docID) const {
    auto it = lengths.find(docID);
    return (it != lengths.end() ? it->second : 0);
}

double DocumentLengthTable::average_length() const {
    if (lengths.empty()) return 0.0;
    long sum = 0;
    for (auto& kv : lengths) sum += kv.second;
    return static_cast<double>(sum) / lengths.size();
}

void InvertedIndex::add(const std::string& term, int docID) {
    auto& freq_map = tf[term];
    freq_map[docID] += 1;
    postings[term].insert(docID);
}

const std::set<int>& InvertedIndex::get_documents(const std::string& term) const {
    static const std::set<int> empty;
    auto it = postings.find(term);
    return (it != postings.end() ? it->second : empty);
}

int InvertedIndex::get_freq(const std::string& term, int docID) const {
    auto it = tf.find(term);
    if (it == tf.end()) return 0;
    auto jt = it->second.find(docID);
    return (jt != it->second.end() ? jt->second : 0);
}

int InvertedIndex::doc_frequency(const std::string& term) const {
    auto it = postings.find(term);
    return (it != postings.end() ? it->second.size() : 0);
}

int InvertedIndex::total_docs() const {
    return N;
}
