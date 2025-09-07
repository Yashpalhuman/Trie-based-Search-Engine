#pragma once

#include <string>
#include <vector>
#include <unordered_set>

// Split text on whitespace
std::vector<std::string> split_by_space(const std::string& text);

// Convert string to all lowercase
std::string to_lowercase(const std::string& s);

// Load one stopword per line into the set
void load_stopwords(const std::string& filepath,
                    std::unordered_set<std::string>& stopwords);

// Check if token is a stopword
bool is_stopword(const std::string& token,
                 const std::unordered_set<std::string>& stopwords);
