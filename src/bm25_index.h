#pragma once
#include <string>
#include <map>
#include <set>
#include <vector>

class DocumentLengthTable {
public:
    // Add document length
    void add(int docID, int length);
    // Get length of a document
    int get_length(int docID) const;
    // Compute average document length
    double average_length() const;

private:
    std::map<int,int> lengths;
};

class InvertedIndex {
public:
    // Add occurrence of term in docID
    void add(const std::string& term, int docID);
    // Get set of docIDs containing term
    const std::set<int>& get_documents(const std::string& term) const;
    // Get term frequency of term in docID
    int get_freq(const std::string& term, int docID) const;
    // Get document frequency of term
    int doc_frequency(const std::string& term) const;
    // Get total indexed documents
    int total_docs() const;

private:
    // term → (docID → term frequency)
    std::map<std::string, std::map<int,int>> tf;    
    // term → set of docIDs
    std::map<std::string, std::set<int>> postings;
    int N = 0;  // number of documents
};
