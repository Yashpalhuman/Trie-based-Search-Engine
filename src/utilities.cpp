#include "utilities.h"
#include <sstream>
#include <fstream>
#include <algorithm>
#include <cctype>

std::vector<std::string> split_by_space(const std::string& text) {
    std::vector<std::string> tokens;
    std::stringstream ss(text);
    std::string word;
    while (ss >> word) {
        tokens.push_back(word);
    }
    return tokens;
}

std::string to_lowercase(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        out.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    }
    return out;
}

void load_stopwords(const std::string& filepath,
                    std::unordered_set<std::string>& stopwords) {
    std::ifstream in(filepath);
    std::string word;
    while (in >> word) {
        stopwords.insert(to_lowercase(word));
    }
}

bool is_stopword(const std::string& token,
                 const std::unordered_set<std::string>& stopwords) {
    return stopwords.find(token) != stopwords.end();
}
