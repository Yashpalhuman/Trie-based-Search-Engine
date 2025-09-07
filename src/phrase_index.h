#pragma once
#include <string>
#include <map>
#include <set>
#include <vector>

// Posting structure with term positions
struct Posting {
    int docID;
    std::vector<int> positions;
};

class PhraseIndex {
public:
    // Add a term occurrence at position in docID
    void add(const std::string& term, int docID, int position);

    // Get list of postings for term
    const std::vector<Posting>& get_postings(const std::string& term) const;

    // Return all documents containing term
    std::set<int> get_documents(const std::string& term) const;

    // Number of documents containing term
    int doc_frequency(const std::string& term) const;

private:
    std::map<std::string, std::vector<Posting>> postings_map;
};
// Phrase query function declaration
std::set<int> phrase_query(const PhraseIndex& index, const std::vector<std::string>& terms);