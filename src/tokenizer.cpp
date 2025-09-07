#include "tokenizer.h"
#include "utilities.h"
#include <algorithm>
#include <cctype>

Tokenizer::Tokenizer(const std::unordered_set<std::string>& stopwords)
    : stopwords_(stopwords) {}

std::string Tokenizer::normalize(const std::string& token) {
    std::string s;
    for (char c : token)
        if (std::isalnum(static_cast<unsigned char>(c)))
            s.push_back(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

bool Tokenizer::valid(const std::string& token) {
    return !token.empty() && !is_stopword(token, stopwords_);
}

std::vector<std::string> Tokenizer::tokenize(const std::string& text) {
    std::vector<std::string> out;
    for (auto& w : split_by_space(text)) {
        std::string n = normalize(w);
        if (valid(n)) out.push_back(n);
    }
    return out;
}
