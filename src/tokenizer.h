#pragma once
#include <string>
#include <vector>
#include <unordered_set>

class Tokenizer {
public:
    explicit Tokenizer(const std::unordered_set<std::string>& stopwords);
    std::vector<std::string> tokenize(const std::string& text);

private:
    std::unordered_set<std::string> stopwords_;
    std::string normalize(const std::string& token);
    bool valid(const std::string& token);
};
