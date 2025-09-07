#pragma once
#include <string>
#include <vector>
#include <memory>
#include <set>

// AST node types
enum class NodeType { TERM, AND, OR, NOT };

struct Node {
    NodeType type;
    std::string term;                   // for TERM nodes
    std::vector<std::shared_ptr<Node>> children;
    Node(NodeType t) : type(t) {}
    Node(const std::string& w) : type(NodeType::TERM), term(w) {}
};

class Parser {
public:
    explicit Parser(const std::string& input);
    std::shared_ptr<Node> parse();      // parse full Expr

private:
    std::vector<std::string> tokens;
    size_t pos = 0;

    std::shared_ptr<Node> parse_expr();
    std::shared_ptr<Node> parse_term();
    std::shared_ptr<Node> parse_factor();
    std::shared_ptr<Node> parse_primary();

    bool match(const std::string& tok);
    std::string peek() const;
    std::string consume();
};
