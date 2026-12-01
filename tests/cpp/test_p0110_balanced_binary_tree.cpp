#include <cassert>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <queue>
#include <string>
#include <tuple>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(int value = 0) : val(value), left(nullptr), right(nullptr) {}
};
#include "../../cpp/p0110_balanced_binary_tree.cpp"

struct Fixture {
    std::vector<std::unique_ptr<TreeNode>> nodes;
    TreeNode* root = nullptr;
    TreeNode* add(int value) {
        nodes.push_back(std::make_unique<TreeNode>(value));
        return nodes.back().get();
    }
};

TreeNode* parse(const std::string& shape, std::size_t& pos, Fixture& tree) {
    const char token = shape.at(pos++);
    if (token == '.') return nullptr;
    assert(token == 'N');
    auto* node = tree.add(tree.nodes.size() % 2 ? -10000 : 10000);
    node->left = parse(shape, pos, tree);
    node->right = parse(shape, pos, tree);
    return node;
}

Fixture makeTree(const std::string& shape) {
    Fixture tree;
    std::size_t pos = 0;
    tree.root = parse(shape, pos, tree);
    assert(pos == shape.size());
    return tree;
}

int heightByLevels(TreeNode* root) {
    std::queue<TreeNode*> pending;
    if (root) pending.push(root);
    int levels = 0;
    while (!pending.empty()) {
        const auto count = pending.size();
        ++levels;
        for (std::size_t i = 0; i < count; ++i) {
            auto* node = pending.front(); pending.pop();
            if (node->left) pending.push(node->left);
            if (node->right) pending.push(node->right);
        }
    }
    return levels;
}

bool oracle(const Fixture& tree) {
    for (const auto& node : tree.nodes)
        if (std::abs(heightByLevels(node->left) - heightByLevels(node->right)) > 1) return false;
    return true;
}

void check(Solution& solution, Fixture& tree, bool expected) {
    std::vector<std::tuple<int, TreeNode*, TreeNode*>> before;
    for (const auto& node : tree.nodes) before.emplace_back(node->val, node->left, node->right);
    assert(solution.isBalanced(tree.root) == expected);
    for (std::size_t i = 0; i < tree.nodes.size(); ++i)
        assert(before[i] == std::make_tuple(tree.nodes[i]->val, tree.nodes[i]->left, tree.nodes[i]->right));
}

void literal(Solution& solution, const std::string& shape, bool expected) {
    auto tree = makeTree(shape);
    check(solution, tree, expected);
}

int main() {
    Solution solution;
    literal(solution, ".", true);
    literal(solution, "N..", true);
    literal(solution, "NN...", true);
    literal(solution, "N.N..", true);
    literal(solution, "NNN....", false);
    literal(solution, "N.N.N..", false);
    literal(solution, "NN..N..", true);
    literal(solution, std::string("N") + "NNN...." + "N.N.N..", false);
    std::vector<std::vector<std::string>> shapes(9);
    shapes[0] = {"."};
    int cases = 0;
    for (int size = 0; size <= 8; ++size) {
        if (size > 0)
            for (int leftSize = 0; leftSize < size; ++leftSize)
                for (const auto& left : shapes[leftSize])
                    for (const auto& right : shapes[size - 1 - leftSize])
                        shapes[size].push_back("N" + left + right);
        for (const auto& shape : shapes[size]) {
            auto tree = makeTree(shape);
            check(solution, tree, oracle(tree));
            ++cases;
        }
    }
    assert(cases == 2056);
    for (bool rightward : {false, true}) {
        Fixture tree;
        for (int i = 0; i < 5000; ++i) {
            tree.add(i % 2 ? -10000 : 10000);
            if (i > 0) {
                if (rightward) tree.nodes[i - 1]->right = tree.nodes[i].get();
                else tree.nodes[i - 1]->left = tree.nodes[i].get();
            }
        }
        tree.root = tree.nodes[0].get();
        check(solution, tree, false);
    }
    Fixture wide;
    for (int i = 0; i < 5000; ++i) wide.add(0);
    wide.root = wide.nodes[0].get();
    for (int i = 0; i < 5000; ++i) {
        if (2 * i + 1 < 5000) wide.nodes[i]->left = wide.nodes[2 * i + 1].get();
        if (2 * i + 2 < 5000) wide.nodes[i]->right = wide.nodes[2 * i + 2].get();
    }
    check(solution, wide, true);
    std::cout << "2056 exhaustive shapes, 8 literals and 3 size-5000 cases passed; input unchanged\n";
}
