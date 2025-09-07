#include "phrase_index.h"
#include <algorithm>
#include <set>
#include <vector>
#include <map>

// Check if positions in first vector are followed by positions+1 in second vector
static bool positions_follow(const std::vector<int>& positions1, const std::vector<int>& positions2) {
    size_t i = 0, j = 0;
    while (i < positions1.size() && j < positions2.size()) {
        if (positions1[i] + 1 == positions2[j]) {
            return true;
        } else if (positions1[i] + 1 < positions2[j]) {
            i++;
        } else {
            j++;
        }
    }
    return false;
}

// Phrase query for k terms
std::set<int> phrase_query(const PhraseIndex& index, const std::vector<std::string>& terms) {
    if (terms.empty()) return {};

    // Get postings of first term
    auto postings = index.get_postings(terms[0]);
    std::map<int, std::vector<int>> candidates; // docID -> positions for first term
    
    for (const auto& p : postings) {
        candidates[p.docID] = p.positions;
    }

    // Iterate through remaining terms to verify consecutive positions
    for (size_t i = 1; i < terms.size(); ++i) {
        std::map<int, std::vector<int>> next_candidates;
        auto postings_i = index.get_postings(terms[i]);

        // Map docID to positions for current term
        std::map<int, std::vector<int>> positions_map;
        for (const auto& p : postings_i) {
            positions_map[p.docID] = p.positions;
        }

        // For each candidate docID, check if positions follow
        for (const auto& [docID, posList] : candidates) {
            if (positions_map.find(docID) == positions_map.end()) continue;

            if (positions_follow(posList, positions_map[docID])) {
                next_candidates[docID] = positions_map[docID];
            }
        }
        candidates.swap(next_candidates);

        if (candidates.empty()) break; // No match early exit
    }

    // The remaining keys are docIDs matching full phrase
    std::set<int> result;
    for (auto& [docID, _] : candidates) result.insert(docID);
    return result;
}


void PhraseIndex::add(const std::string& term, int docID, int position) {
    auto& postings = postings_map[term];

    if (!postings.empty() && postings.back().docID == docID) {
        postings.back().positions.push_back(position);
    } else {
        postings.push_back({docID, {position}});
    }
}

const std::vector<Posting>& PhraseIndex::get_postings(const std::string& term) const {
    static const std::vector<Posting> empty;
    auto it = postings_map.find(term);
    return it != postings_map.end() ? it->second : empty;
}

std::set<int> PhraseIndex::get_documents(const std::string& term) const {
    std::set<int> docs;
    auto it = postings_map.find(term);
    if (it == postings_map.end()) return docs;
    for (const auto& post : it->second) {
        docs.insert(post.docID);
    }
    return docs;
}

int PhraseIndex::doc_frequency(const std::string& term) const {
    auto it = postings_map.find(term);
    if (it == postings_map.end()) return 0;
    return static_cast<int>(it->second.size());
}
