#include "cluster.h"
#include "utilities.h"
#include <algorithm>
#include <unordered_set>


std::map<std::string, std::vector<int>> cluster_by_top_terms(
    const std::vector<std::map<std::string,int>>& doc_term_freqs,
    int top_k_terms,
    const std::unordered_set<std::string>& stopwords)
{
    std::map<std::string, std::vector<int>> clusters;
    int N = (int)doc_term_freqs.size();

    for (int i = 0; i < N; ++i) {
        const auto& tf = doc_term_freqs[i];
        // collecting term-frequency pairs
        std::vector<std::pair<int,std::string>> vec;
        for (auto& kv : tf) {
            const auto& term = kv.first;
            // filtering stopwords and very short tokens
            if (term.size() <= 2 || is_stopword(term, stopwords)) 
                continue;
            vec.emplace_back(kv.second, term);
        }
        // sorting descending by frequency
        std::sort(vec.begin(), vec.end(),
                  [](auto &a, auto &b){ return a.first > b.first; });
        // taking up to top_k_terms
        for (int j = 0; j < (int)vec.size() && j < top_k_terms; ++j) {
            clusters[vec[j].second].push_back(i);
        }
    }
    return clusters;
}
