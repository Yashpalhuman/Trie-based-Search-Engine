#include "utilities.h"
#include "tokenizer.h"
#include "bm25_index.h"

#include <iostream>
#include <filesystem>
#include <fstream>
#include <cmath>
#include <vector>
#include <algorithm>

namespace fs = std::filesystem;

// BM25 parameters
static constexpr double k1 = 1.2;
static constexpr double b  = 0.75;

// Compute BM25 score for a term in a document
double score_bm25(int N, int n, int f, int dl, double avgdl) {
    if (n == 0 || f == 0) return 0.0;
    double idf = std::log((N - n + 0.5) / (n + 0.5));
    double term = (f * (k1 + 1)) / (f + k1 * (1 - b + b * dl / avgdl));
    return idf * term;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: bm25 <corpus_dir> [--rank]\n";
        return 1;
    }

    bool doRank = false;
    std::string path;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--rank") {
            doRank = true;
        } else {
            path = arg;
        }
    }

    if (path.empty()) {
        std::cerr << "Error: Missing corpus directory.\n";
        return 1;
    }

    // Load stopwords and initialize tokenizer
    std::unordered_set<std::string> stops;
    load_stopwords("data/stopwords.txt", stops);
    Tokenizer tk(stops);

    // Build index structures
    InvertedIndex index;
    DocumentLengthTable dlt;
    std::vector<std::string> docs;
    int N = 0;

    for (auto& entry : fs::directory_iterator(path)) {
        if (!entry.is_regular_file()) continue;
        std::ifstream in(entry.path());
        std::string line, text;
        while (std::getline(in, line)) {
            text += line + " ";
        }
        docs.push_back(text);

        // Tokenize
        auto tokens = tk.tokenize(text);
        dlt.add(N, tokens.size());
        for (auto& t : tokens) {
            index.add(t, N);
        }
        ++N;
    }

    // Set total docs
    // (If needed in index.total_docs(), we can add a setter or adjust design.)
    // But we pass N directly to scoring.

    double avgdl = dlt.average_length();
    std::cout << "Indexed " << N << " documents; avg length = " << avgdl << "\n";

    // Interactive query loop
    std::string query;
    while (true) {
        std::cout << "Query> ";
        if (!std::getline(std::cin, query) || query.empty()) break;

        auto terms = tk.tokenize(query);
        if (terms.empty()) continue;

        if (!doRank) {
            // Simple boolean AND (like reversed_index)
            std::set<int> result = index.get_documents(terms[0]);
            for (size_t i = 1; i < terms.size(); ++i) {
                std::set<int> tmp;
                const auto& docs2 = index.get_documents(terms[i]);
                std::set_intersection(
                    result.begin(), result.end(),
                    docs2.begin(),  docs2.end(),
                    std::inserter(tmp, tmp.begin())
                );
                result.swap(tmp);
                if (result.empty()) break;
            }
            if (result.empty()) {
                std::cout << "(no matches)\n";
            } else {
                for (int id : result) {
                    std::cout << "[" << id << "] " << docs[id] << "\n";
                }
            }
        } else {
            // Ranked retrieval
            std::map<int,double> scores;
            for (auto& t : terms) {
                int n = index.doc_frequency(t);
                for (int docID : index.get_documents(t)) {
                    int f  = index.get_freq(t, docID);
                    int dl = dlt.get_length(docID);
                    scores[docID] += score_bm25(N, n, f, dl, avgdl);
                }
            }
            // Sort by score desc
            std::vector<std::pair<double,int>> ranked;
            for (auto& kv : scores) ranked.emplace_back(kv.second, kv.first);
            std::sort(ranked.begin(), ranked.end(),
                      [](auto&a, auto&b){ return a.first > b.first; });

            if (ranked.empty()) {
                std::cout << "(no matches)\n";
            } else {
                for (auto& [sc,id] : ranked) {
                    std::cout << std::fixed << std::setprecision(4) << sc << " ["<< id << "] " << docs[id] << "\n";
                }
            }
        }
    }
    return 0;
}
