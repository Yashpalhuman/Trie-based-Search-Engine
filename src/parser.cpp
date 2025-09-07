#include "parser.h"
#include <sstream>
#include <unordered_set>
#include <algorithm>

// Tokenizing input into words and symbols
static std::vector<std::string> tokenize(const std::string& s) {
    static const std::unordered_set<std::string> operators = {"AND", "OR", "NOT", "(", ")"};
    std::vector<std::string> out;
    std::istringstream iss(s);
    std::string w;
    while (iss >> w) {
        std::string w_upper = w;
        std::transform(w_upper.begin(), w_upper.end(), w_upper.begin(), ::toupper);
        if (operators.count(w_upper)) {
            out.push_back(w_upper);  // Keep operators uppercase
        } else {
            std::transform(w.begin(), w.end(), w.begin(), ::tolower);
            out.push_back(w);        // Lowercase terms
        }
    }
    return out;
}

Parser::Parser(const std::string& input)
    : tokens(tokenize(input)), pos(0) {}

std::shared_ptr<Node> Parser::parse() {
    return parse_expr();
}

std::shared_ptr<Node> Parser::parse_expr() {
    auto node = parse_term();
    while (match("OR")) {
        auto parent = std::make_shared<Node>(NodeType::OR);
        parent->children.push_back(node);
        parent->children.push_back(parse_term());
        node = parent;
    }
    return node;
}

std::shared_ptr<Node> Parser::parse_term() {
    auto node = parse_factor();
    while (match("AND")) {
        auto parent = std::make_shared<Node>(NodeType::AND);
        parent->children.push_back(node);
        parent->children.push_back(parse_factor());
        node = parent;
    }
    return node;
}

std::shared_ptr<Node> Parser::parse_factor() {
    if (match("NOT")) {
        auto parent = std::make_shared<Node>(NodeType::NOT);
        parent->children.push_back(parse_factor());
        return parent;
    }
    return parse_primary();
}

std::shared_ptr<Node> Parser::parse_primary() {
    if (match("(")) {
        auto node = parse_expr();
        match(")");  // consume
        return node;
    }
    // TERM
    std::string w = consume();
    return std::make_shared<Node>(w);
}

bool Parser::match(const std::string& tok) {
    if (pos < tokens.size() && tokens[pos] == tok) { pos++; return true; }
    return false;
}

std::string Parser::peek() const {
    return pos < tokens.size() ? tokens[pos] : "";
}
std::string Parser::consume() {
    return (pos < tokens.size() ? tokens[pos++] : "");
}
