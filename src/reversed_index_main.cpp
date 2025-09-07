#include "utilities.h"
#include "tokenizer.h"
#include "phrase_index.h"
#include "suggest_index.h"
#include "trie.h"
#include "eval.h"
#include "parser.h"
#include "cluster.h"
#include "metrics.h"
#include "dashboard.h"
#include <sstream>   
#include <chrono>
#include <thread>
#include <iostream>
#include <filesystem>
#include <fstream>
#include <vector>
#include <set>
#include <algorithm>
#include <unordered_set>



using Clock = std::chrono::high_resolution_clock;
namespace fs = std::filesystem;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: reversed_index <corpus_dir>\n";
        return 1;
    }

    // Load stopwords & init tokenizer
    std::unordered_set<std::string> stops;
    load_stopwords("data/stopwords.txt", stops);
    Tokenizer tokenizer(stops);

    // Build Trie index
    Trie root;
    PhraseIndex phraseIndex;
    SuggestIndex suggIndex;
    std::vector<std::string> docs;
    int docID = 0;
    auto start_index = Clock::now();

    for (auto& entry : fs::directory_iterator(argv[1])) {
        if (!entry.is_regular_file()) continue;
        std::ifstream in(entry.path());
        std::string line, fullText;
        while (std::getline(in, line)) {
            fullText += line + " ";
        }
        docs.push_back(fullText);

        // Tokenize and insert each token
        auto tokens = tokenizer.tokenize(fullText);
         for (size_t pos = 0; pos < tokens.size(); ++pos) {
            // Add to Trie (for boolean queries)
            root.insert(tokens[pos], docID);
            // Add to PhraseIndex with position (for phrase queries)
            phraseIndex.add(tokens[pos], docID, static_cast<int>(pos));
             suggIndex.insert(tokens[pos]);
        }
        std::cout << "Doc " << docID << " tokens:";
        for (const auto& t : tokens) std::cout << " " << t;
        std::cout << "\n";

        ++docID;
    }
    auto end_index = Clock::now();
    metrics.index_build_time_ms = std::chrono::duration<double, std::milli>(end_index - start_index).count();
    std::cout << "Indexed " << docID << " documents in "
              << metrics.index_build_time_ms << " ms.\n";

    // Interactive query loop
    std::string query;
    while (true) {
        std::cout << "Query> ";
        if (!std::getline(std::cin, query) || query.empty()) 
            break;
        auto query_start = Clock::now();
        if (query == "METRICS") {
            // Build JSON string manually
            std::ostringstream js;
            js << "{\n";
            js << "  \"index_build_time_ms\": " 
            << metrics.index_build_time_ms << ",\n";
            js << "  \"num_queries\": " 
            << metrics.query_times_ms.size() << ",\n";
            js << "  \"average_query_time_ms\": " 
            << metrics.average_query_time() << ",\n";
            js << "  \"peak_memory_kb\": " 
            << get_current_memory_kb() << "\n";
            js << "}\n";
            std::cout << js.str();
            continue;
        }
        std::set<int>result;
        if (query.rfind("SUGGEST ", 0) == 0) {
            std::string prefix = query.substr(8);
            auto suggestions = suggIndex.get_suggestions(prefix);
            std::cout<< "Suggestions: \n";
            for (auto& s : suggestions) std::cout << "  " << s << "\n";
            continue;
        }
        else if (query.size() >= 2 && query.front() == '"' && query.back() == '"') {
            // Remove quotes and process as phrase
            std::string phrase = query.substr(1, query.size() - 2);
            auto terms = tokenizer.tokenize(phrase);
            
            if (terms.empty()) {
                std::cout << "(no valid terms in phrase)\n";
                continue;
            }

            result = phrase_query(phraseIndex, terms);
            
            if (result.empty()) {
                std::cout << "(no phrase matches)\n";
            } else {
                std::cout << "Phrase matches:\n";
                for (int id : result) {
                    std::cout << "[" << id << "] " << docs[id] << "\n";
                }
            }
        } else {
            // Process as boolean query using parser
            bool hasOp = (query.find("AND") != std::string::npos
               || query.find("OR")  != std::string::npos
               || query.find("NOT") != std::string::npos);
            std::string boolQuery = query;
            if (!hasOp) {
                auto toks = tokenizer.tokenize(query);
                if (toks.size() > 1) {
                    boolQuery.clear();
                    for (size_t i = 0; i < toks.size(); ++i) {
                        boolQuery += toks[i];
                        if (i + 1 < toks.size()) boolQuery += " AND ";
                    }
                }
            }
            try {
                Parser p(query);
                auto ast = p.parse();
                auto result = eval(root, ast);

                if (result.empty()) {
                    std::cout << "(no boolean matches)\n";
                } else {
                    std::cout << "Boolean matches:\n";
                    for (int id : result) {
                        std::cout << "[" << id << "] " << docs[id] << "\n";
                    }
                }
            } catch (const std::exception& e) {
                std::cout << "Parse error: " << e.what() << "\n";
            }
        }
        if (!result.empty()) {
        for (int id : result) {
            std::cout << "[" << id << "] " << docs[id] << "\n";
        }
            // 4. Clustering
            const int topN = 5;
            const int topKTerms = 3;
            // Build term-frequency maps for topN docs
            std::vector<int> topDocs;
            int count = 0;
            for (int id : result) {
                topDocs.push_back(id);
                if (++count >= topN) break;
            }
            std::vector<std::map<std::string,int>> docTFs;
            for (int id : topDocs) {
                std::map<std::string,int> tf;
                for (auto& t : tokenizer.tokenize(docs[id])) tf[t]++;
                docTFs.push_back(tf);
            }
            // Cluster by top terms
            auto clusters = cluster_by_top_terms(docTFs, topKTerms,stops);
            // Display clusters
            std::cout << "\nClusters by top " << topKTerms << " terms:\n";
            int cnum = 1;
            for (auto& kv : clusters) {
                std::cout << "Cluster " << cnum++ << " (term=\"" << kv.first << "\"):\n";
                for (int idx : kv.second) {
                    int dID = topDocs[idx];
                    std::cout << "  [" << dID << "] " << docs[dID] << "\n";
                }
                std::cout << "\n";
            }
        }
        auto query_end = Clock::now();
    double query_ms = std::chrono::duration<double, std::milli>(query_end - query_start).count();

    metrics.add_query_time(query_ms);
    }

    return 0;
}
