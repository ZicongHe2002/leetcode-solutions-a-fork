#include <cassert>
#include <iostream>
#include <memory>
#include <string>
#include <tuple>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(int value = 0, TreeNode* l = nullptr, TreeNode* r = nullptr)
        : val(value), left(l), right(r) {}
};
#include "../../cpp/p0100_same_tree.cpp"

struct Fixture {
    std::vector<std::unique_ptr<TreeNode>> nodes;
    TreeNode* root = nullptr;
};

TreeNode* parse(const std::string& encoded, std::size_t& pos, Fixture& tree) {
    const char token = encoded.at(pos++);
    if (token == '.') return nullptr;
    assert(token == '0' || token == '1');
    tree.nodes.push_back(std::make_unique<TreeNode>(token - '0'));
    auto* node = tree.nodes.back().get();
    node->left = parse(encoded, pos, tree);
    node->right = parse(encoded, pos, tree);
    return node;
}

Fixture makeTree(const std::string& encoded) {
    Fixture tree;
    std::size_t pos = 0;
    tree.root = parse(encoded, pos, tree);
    assert(pos == encoded.size());
    return tree;
}

void check(Solution& solution, Fixture& a, Fixture& b, bool expected) {
    std::vector<std::tuple<TreeNode*, int, TreeNode*, TreeNode*>> before;
    for (const auto* tree : {&a, &b})
        for (const auto& node : tree->nodes)
            before.emplace_back(node.get(), node->val, node->left, node->right);
    assert(solution.isSameTree(a.root, b.root) == expected);
    for (const auto& [node, value, left, right] : before)
        assert(node->val == value && node->left == left && node->right == right);
}

void literal(Solution& solution, const std::string& a, const std::string& b, bool expected) {
    auto first = makeTree(a), second = makeTree(b);
    check(solution, first, second, expected);
}

int main() {
    Solution solution;
    literal(solution, ".", ".", true);
    literal(solution, "0..", "0..", true);
    literal(solution, ".", "0..", false);
    literal(solution, "0..", ".", false);
    literal(solution, "0..", "1..", false);
    literal(solution, "01...", "0.1..", false); // Equal non-null preorder, different child side.
    literal(solution, "01..0..", "00..1..", false);
    literal(solution, "01..0..", "01..0..", true);
    std::vector<std::vector<std::string>> bySize(5);
    bySize[0] = {"."};
    std::vector<std::string> encodings = bySize[0];
    for (int size = 1; size <= 4; ++size) {
        for (int leftSize = 0; leftSize < size; ++leftSize)
            for (const auto& left : bySize[leftSize])
                for (const auto& right : bySize[size - 1 - leftSize])
                    for (char value : {'0', '1'})
                        bySize[size].push_back(std::string(1, value) + left + right);
        encodings.insert(encodings.end(), bySize[size].begin(), bySize[size].end());
    }
    assert(encodings.size() == 275);
    int cases = 0;
    for (const auto& a : encodings) {
        for (const auto& b : encodings) {
            auto first = makeTree(a), second = makeTree(b);
            check(solution, first, second, a == b);
            ++cases;
        }
    }
    assert(cases == 75625);
    auto a = makeTree("01..1.."), b = makeTree("01..1..");
    a.nodes[0]->val = b.nodes[0]->val = -10000;
    a.nodes[1]->val = b.nodes[1]->val = 10000;
    check(solution, a, b, true);
    b.nodes[2]->val = -10000;
    check(solution, a, b, false);
    for (bool rightward : {false, true}) {
        Fixture first, second;
        for (auto* tree : {&first, &second}) {
            for (int i = 0; i < 100; ++i) {
                tree->nodes.push_back(std::make_unique<TreeNode>(i - 50));
                if (i > 0) {
                    if (rightward) tree->nodes[i - 1]->right = tree->nodes[i].get();
                    else tree->nodes[i - 1]->left = tree->nodes[i].get();
                }
            }
            tree->root = tree->nodes[0].get();
        }
        check(solution, first, second, true);
        second.nodes.back()->val = -9999;
        check(solution, first, second, false);
    }
    std::cout << "75625 exhaustive tree pairs, 8 literals, 2 value-boundary and 4 depth-100 cases passed; inputs unchanged\n";
}
