#include <algorithm>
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
    explicit TreeNode(int value = 0) : val(value), left(nullptr), right(nullptr) {}
};
#include "../../cpp/p0102_binary_tree_level_order_traversal.cpp"

struct Fixture {
    std::vector<std::unique_ptr<TreeNode>> nodes;
    TreeNode* root = nullptr;
    TreeNode* add(int value) {
        nodes.push_back(std::make_unique<TreeNode>(value));
        return nodes.back().get();
    }
};

TreeNode* parse(const std::string& encoded, std::size_t& pos, Fixture& tree) {
    const char token = encoded.at(pos++);
    if (token == '.') return nullptr;
    assert('0' <= token && token <= '9');
    auto* node = tree.add(token - '0');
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

void depthOracle(TreeNode* node, std::size_t depth, std::vector<std::vector<int>>& result) {
    if (!node) return;
    if (result.size() == depth) result.emplace_back();
    result[depth].push_back(node->val);
    depthOracle(node->left, depth + 1, result);
    depthOracle(node->right, depth + 1, result);
}

void check(Solution& solution, Fixture& tree, const std::vector<std::vector<int>>& expected) {
    std::vector<std::tuple<int, TreeNode*, TreeNode*>> before;
    for (const auto& node : tree.nodes) before.emplace_back(node->val, node->left, node->right);
    assert(solution.levelOrder(tree.root) == expected);
    for (std::size_t i = 0; i < tree.nodes.size(); ++i)
        assert(before[i] == std::make_tuple(tree.nodes[i]->val, tree.nodes[i]->left, tree.nodes[i]->right));
}

void literal(Solution& solution, const std::string& encoded, const std::vector<std::vector<int>>& expected) {
    auto tree = makeTree(encoded);
    check(solution, tree, expected);
}

int main() {
    Solution solution;
    literal(solution, ".", {});
    literal(solution, "7..", {{7}});
    literal(solution, "12..3..", {{1}, {2, 3}});
    literal(solution, "12.4..35...", {{1}, {2, 3}, {4, 5}});
    literal(solution, "124..5..36..7..", {{1}, {2, 3}, {4, 5, 6, 7}});
    literal(solution, "12.3...", {{1}, {2}, {3}});
    std::vector<std::vector<std::string>> bySize(7);
    bySize[0] = {"."};
    int cases = 0;
    for (int size = 0; size <= 6; ++size) {
        if (size > 0)
            for (int leftSize = 0; leftSize < size; ++leftSize)
                for (const auto& left : bySize[leftSize])
                    for (const auto& right : bySize[size - 1 - leftSize])
                        for (char value : {'0', '1'})
                            bySize[size].push_back(std::string(1, value) + left + right);
        for (const auto& encoded : bySize[size]) {
            auto tree = makeTree(encoded);
            std::vector<std::vector<int>> expected;
            depthOracle(tree.root, 0, expected);
            check(solution, tree, expected);
            ++cases;
        }
    }
    assert(cases == 10067);
    for (bool rightward : {false, true}) {
        Fixture tree;
        std::vector<std::vector<int>> expected;
        for (int i = 0; i < 2000; ++i) {
            tree.add(i - 1000);
            expected.push_back({i - 1000});
            if (i > 0) {
                if (rightward) tree.nodes[i - 1]->right = tree.nodes[i].get();
                else tree.nodes[i - 1]->left = tree.nodes[i].get();
            }
        }
        tree.root = tree.nodes[0].get();
        check(solution, tree, expected);
    }
    Fixture wide;
    for (int i = 0; i < 2000; ++i) wide.add(i - 1000);
    wide.root = wide.nodes[0].get();
    for (int i = 0; i < 2000; ++i) {
        if (2 * i + 1 < 2000) wide.nodes[i]->left = wide.nodes[2 * i + 1].get();
        if (2 * i + 2 < 2000) wide.nodes[i]->right = wide.nodes[2 * i + 2].get();
    }
    std::vector<std::vector<int>> expected;
    for (int first = 0, width = 1; first < 2000; first += width, width *= 2) {
        std::vector<int> level;
        for (int i = first; i < std::min(first + width, 2000); ++i) level.push_back(i - 1000);
        expected.push_back(level);
    }
    check(solution, wide, expected);
    auto extrema = makeTree("01..1..");
    extrema.nodes[0]->val = -1000;
    extrema.nodes[1]->val = extrema.nodes[2]->val = 1000;
    check(solution, extrema, {{-1000}, {1000, 1000}});
    std::cout << "10067 exhaustive trees, 6 literals, 3 size-2000 and 1 value-boundary cases passed; input unchanged\n";
}
