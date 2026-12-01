#include <algorithm>
#include <cassert>
#include <iostream>
#include <memory>
#include <queue>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
    explicit TreeNode(int value) : val(value) {}
};
#include "../../cpp/p0145_binary_tree_postorder_traversal.cpp"

struct Fixture {
    std::vector<std::unique_ptr<TreeNode>> nodes;
    TreeNode* root = nullptr;
    TreeNode* add(int value) {
        nodes.push_back(std::make_unique<TreeNode>(value));
        return nodes.back().get();
    }
};

TreeNode* parse(const std::string& shape, std::size_t& cursor, Fixture& tree) {
    const char token = shape.at(cursor++);
    if (token == '.') return nullptr;
    auto* node = tree.add(token - '0');
    node->left = parse(shape, cursor, tree);
    node->right = parse(shape, cursor, tree);
    return node;
}

Fixture makeTree(const std::string& shape) {
    Fixture tree;
    std::size_t cursor = 0;
    tree.root = parse(shape, cursor, tree);
    assert(cursor == shape.size());
    return tree;
}

std::vector<int> pathOracle(TreeNode* root) {
    std::vector<std::pair<std::string, int>> paths;
    std::queue<std::pair<TreeNode*, std::string>> pending;
    if (root) pending.emplace(root, "");
    while (!pending.empty()) {
        const auto entry = pending.front(); pending.pop();
        auto* node = entry.first;
        paths.emplace_back(entry.second + 'Z', node->val);
        if (node->left) pending.emplace(node->left, entry.second + 'L');
        if (node->right) pending.emplace(node->right, entry.second + 'R');
    }
    std::sort(paths.begin(), paths.end());
    std::vector<int> result;
    for (const auto& entry : paths) result.push_back(entry.second);
    return result;
}

void check(Solution& solution, Fixture& tree, const std::vector<int>& expected) {
    assert(pathOracle(tree.root) == expected);
    std::vector<std::tuple<int, TreeNode*, TreeNode*>> before;
    for (const auto& node : tree.nodes) before.emplace_back(node->val, node->left, node->right);
    assert(solution.postorderTraversal(tree.root) == expected);
    for (std::size_t i = 0; i < tree.nodes.size(); ++i)
        assert(before[i] == std::make_tuple(tree.nodes[i]->val, tree.nodes[i]->left, tree.nodes[i]->right));
}

void literal(Solution& solution, const std::string& shape, const std::vector<int>& expected) {
    auto tree = makeTree(shape);
    check(solution, tree, expected);
}

int main() {
    Solution solution;
    literal(solution, ".", {});
    literal(solution, "7..", {7});
    literal(solution, "1.23...", {3,2,1});
    literal(solution, "12..3..", {2,3,1});
    literal(solution, "124..5..36..7..", {4,5,2,6,7,3,1});
    literal(solution, "12.4..35...", {4,2,5,3,1});
    std::vector<std::vector<std::string>> shapes(7);
    shapes[0] = {"."};
    int cases = 0;
    for (int size = 0; size <= 6; ++size) {
        if (size > 0)
            for (int left = 0; left < size; ++left)
                for (const auto& a : shapes[left])
                    for (const auto& b : shapes[size - 1 - left])
                        for (char value : {'0','1'}) shapes[size].push_back(std::string(1, value) + a + b);
        for (const auto& shape : shapes[size]) {
            auto tree = makeTree(shape);
            check(solution, tree, pathOracle(tree.root));
            ++cases;
        }
    }
    assert(cases == 10067);
    for (bool rightward : {false,true}) {
        Fixture tree;
        std::vector<int> expected;
        for (int i = 0; i < 100; ++i) {
            tree.add(i - 50); expected.push_back(i - 50);
            if (i > 0) {
                if (rightward) tree.nodes[i - 1]->right = tree.nodes[i].get();
                else tree.nodes[i - 1]->left = tree.nodes[i].get();
            }
        }
        tree.root = tree.nodes[0].get();
        std::reverse(expected.begin(), expected.end());
        check(solution, tree, expected);
    }
    Fixture wide;
    for (int i = 0; i < 100; ++i) wide.add(i - 50);
    for (int i = 0; i < 100; ++i) {
        if (2 * i + 1 < 100) wide.nodes[i]->left = wide.nodes[2 * i + 1].get();
        if (2 * i + 2 < 100) wide.nodes[i]->right = wide.nodes[2 * i + 2].get();
    }
    wide.root = wide.nodes[0].get();
    check(solution, wide, pathOracle(wide.root));
    auto extrema = makeTree("01..1..");
    extrema.nodes[0]->val = -100;
    extrema.nodes[1]->val = extrema.nodes[2]->val = 100;
    check(solution, extrema, {100,100,-100});
    std::cout << "10067 exhaustive labelled trees, 6 literals, 3 size-100 and 1 value-boundary cases passed; tree unchanged\n";
}
