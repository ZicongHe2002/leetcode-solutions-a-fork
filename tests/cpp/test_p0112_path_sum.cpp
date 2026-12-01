#include <cassert>
#include <iostream>
#include <memory>
#include <set>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(int value = 0) : val(value), left(nullptr), right(nullptr) {}
};
#include "../../cpp/p0112_path_sum.cpp"

struct Fixture {
    std::vector<std::unique_ptr<TreeNode>> nodes;
    std::unordered_map<TreeNode*, TreeNode*> parent;
    TreeNode* root = nullptr;
};

TreeNode* parse(const std::string& shape, std::size_t& pos, const std::vector<int>& values,
                std::size_t& index, TreeNode* parent, Fixture& tree) {
    const char token = shape.at(pos++);
    if (token == '.') return nullptr;
    assert(token == 'N');
    tree.nodes.push_back(std::make_unique<TreeNode>(values.at(index++)));
    auto* node = tree.nodes.back().get();
    tree.parent.emplace(node, parent);
    node->left = parse(shape, pos, values, index, node, tree);
    node->right = parse(shape, pos, values, index, node, tree);
    return node;
}

Fixture makeTree(const std::string& shape, const std::vector<int>& values) {
    Fixture tree;
    std::size_t pos = 0, index = 0;
    tree.root = parse(shape, pos, values, index, nullptr, tree);
    assert(pos == shape.size() && index == values.size());
    return tree;
}

std::set<int> oracle(const Fixture& tree) {
    std::set<int> sums;
    for (const auto& node : tree.nodes) {
        if (node->left || node->right) continue;
        int sum = 0;
        for (auto* ancestor = node.get(); ancestor; ancestor = tree.parent.at(ancestor)) sum += ancestor->val;
        sums.insert(sum);
    }
    return sums;
}

void check(Solution& solution, Fixture& tree, int target, bool expected) {
    std::vector<std::tuple<int, TreeNode*, TreeNode*>> before;
    for (const auto& node : tree.nodes) before.emplace_back(node->val, node->left, node->right);
    assert(solution.hasPathSum(tree.root, target) == expected);
    for (std::size_t i = 0; i < tree.nodes.size(); ++i)
        assert(before[i] == std::make_tuple(tree.nodes[i]->val, tree.nodes[i]->left, tree.nodes[i]->right));
}

void literal(Solution& solution, const std::string& shape, const std::vector<int>& values,
             int target, bool expected) {
    auto tree = makeTree(shape, values);
    check(solution, tree, target, expected);
}

int main() {
    Solution solution;
    literal(solution, ".", {}, 0, false);
    literal(solution, "N..", {0}, 0, true);
    literal(solution, "N..", {1000}, 1000, true);
    literal(solution, "NN...", {1, 2}, 1, false);
    literal(solution, "N.N..", {1, 2}, 1, false);
    literal(solution, "NN...", {5, -5}, 0, true);
    literal(solution, "N.N..", {-5, 5}, 0, true);
    literal(solution, "NN..N..", {1, 2, 3}, 5, false);
    literal(solution, "NN..N..", {1, 2, 3}, 4, true);
    std::vector<std::vector<std::string>> shapes(6);
    shapes[0] = {"."};
    int cases = 0, assignments = 1;
    for (int size = 0; size <= 5; ++size) {
        if (size > 0) {
            assignments *= 3;
            for (int leftSize = 0; leftSize < size; ++leftSize)
                for (const auto& left : shapes[leftSize])
                    for (const auto& right : shapes[size - 1 - leftSize])
                        shapes[size].push_back("N" + left + right);
        }
        for (const auto& shape : shapes[size]) {
            for (int code = 0; code < assignments; ++code) {
                int encoded = code;
                std::vector<int> values(size);
                for (int& value : values) { value = encoded % 3 - 1; encoded /= 3; }
                auto tree = makeTree(shape, values);
                const auto sums = oracle(tree);
                for (int target = -6; target <= 6; ++target) {
                    check(solution, tree, target, sums.count(target) != 0);
                    ++cases;
                }
            }
        }
    }
    assert(cases == 149461);
    for (int mode = 0; mode < 3; ++mode) {
        Fixture tree;
        for (int i = 0; i < 5000; ++i) {
            const int value = mode == 0 ? (i < 2500 ? 1000 : -1000) : (mode == 1 ? 1000 : -1000);
            tree.nodes.push_back(std::make_unique<TreeNode>(value));
            if (i > 0) {
                if (mode == 1) tree.nodes[i - 1]->left = tree.nodes[i].get();
                else tree.nodes[i - 1]->right = tree.nodes[i].get();
            }
        }
        tree.root = tree.nodes[0].get();
        if (mode == 0) {
            check(solution, tree, 0, true);
            check(solution, tree, 1, false);
        } else check(solution, tree, mode == 1 ? 1000 : -1000, false);
    }
    std::cout << "149461 exhaustive tree-target cases, 9 literals and 4 size-5000 checks passed; input unchanged\n";
}
