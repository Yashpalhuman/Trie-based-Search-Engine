#pragma once
#include "utilities.h"
#include "tokenizer.h"
#include "trie.h"
#include "eval.h"
#include "parser.h"
#include <iostream>
#include <filesystem>
#include <fstream>
#include <vector>
#include <set>
#include <algorithm>

static std::set<int> eval(const Trie& root, const std::shared_ptr<Node>& node) {
    switch (node->type) {
        case NodeType::TERM:
            return root.search(node->term);
        case NodeType::AND: {
            auto left  = eval(root, node->children[0]);
            auto right = eval(root, node->children[1]);
            std::set<int> out;
            std::set_intersection(left.begin(), left.end(),
                                  right.begin(), right.end(),
                                  std::inserter(out, out.begin()));
            return out;
        }
        case NodeType::OR: {
            auto left  = eval(root, node->children[0]);
            auto right = eval(root, node->children[1]);
            std::set<int> out;
            std::set_union(left.begin(), left.end(),
                           right.begin(), right.end(),
                           std::inserter(out, out.begin()));
            return out;
        }
        case NodeType::NOT:
            return eval(root, node->children[0]);
    }
    return {};
}
