#pragma once
#include <vector>
#include <string>
#include <map>
#include <set>
#include <algorithm>
#include <unordered_set>


// giving term-frequency map for each doc, cluster docs by shared top terms
std::map<std::string, std::vector<int>> cluster_by_top_terms(
    const std::vector<std::map<std::string,int>>& doc_term_freqs,
    int top_k_terms,const std::unordered_set<std::string>& stopwords);
