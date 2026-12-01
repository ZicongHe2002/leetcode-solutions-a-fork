#include <cassert>
#include <iostream>
#include <map>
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
#include "../../cpp/p0101_symmetric_tree.cpp"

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
    assert(token == '0' || token == '1');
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

bool pathOracle(TreeNode* root) {
    std::map<std::string, int> positions;
    std::vector<std::pair<TreeNode*, std::string>> pending;
    if (root) pending.emplace_back(root, "");
    while (!pending.empty()) {
        auto [node, path] = pending.back(); pending.pop_back();
        positions.emplace(path, node->val);
        if (node->left) pending.emplace_back(node->left, path + 'L');
        if (node->right) pending.emplace_back(node->right, path + 'R');
    }
    for (const auto& [path, value] : positions) {
        auto mirror = path;
        for (char& step : mirror) step = step == 'L' ? 'R' : 'L';
        const auto found = positions.find(mirror);
        if (found == positions.end() || found->second != value) return false;
    }
    return true;
}

void check(Solution& solution, Fixture& tree, bool expected) {
    std::vector<std::tuple<int, TreeNode*, TreeNode*>> before;
    for (const auto& node : tree.nodes) before.emplace_back(node->val, node->left, node->right);
    assert(solution.isSymmetric(tree.root) == expected);
    for (std::size_t i = 0; i < tree.nodes.size(); ++i)
        assert(before[i] == std::make_tuple(tree.nodes[i]->val, tree.nodes[i]->left, tree.nodes[i]->right));
}

void literal(Solution& solution, const std::string& encoded, bool expected) {
    auto tree = makeTree(encoded);
    check(solution, tree, expected);
}

int main() {
    Solution solution;
    literal(solution, "0..", true);
    literal(solution, "01..1..", true);
    literal(solution, "00..1..", false);
    literal(solution, "00...", false);
    literal(solution, "0.0..", false);
    literal(solution, "00.1..01...", true); // LR mirrors RL.
    literal(solution, "00.1..0.1..", false); // LR has no RL counterpart.
    literal(solution, "001...0.1..", true); // LL mirrors RR.
    literal(solution, ".", true); // Separate extension beyond official nonempty contract.
    std::vector<std::vector<std::string>> bySize(7);
    bySize[0] = {"."};
    int cases = 0;
    for (int size = 1; size <= 6; ++size) {
        for (int leftSize = 0; leftSize < size; ++leftSize)
            for (const auto& left : bySize[leftSize])
                for (const auto& right : bySize[size - 1 - leftSize])
                    for (char value : {'0', '1'})
                        bySize[size].push_back(std::string(1, value) + left + right);
        for (const auto& encoded : bySize[size]) {
            auto tree = makeTree(encoded);
            check(solution, tree, pathOracle(tree.root));
            ++cases;
        }
    }
    assert(cases == 10066);
    Fixture deep;
    deep.root = deep.add(0);
    auto* left = deep.root;
    auto* right = deep.root;
    for (int depth = 1; depth <= 499; ++depth) {
        left->left = deep.add(depth % 2 ? -100 : 100);
        right->right = deep.add(depth % 2 ? -100 : 100);
        left = left->left; right = right->right;
    }
    check(solution, deep, true);
    right->val = 0;
    check(solution, deep, false);
    right->val = left->val;
    left->left = deep.add(0);
    assert(deep.nodes.size() == 1000);
    check(solution, deep, false);
    Fixture wide;
    for (int i = 0; i < 511; ++i) wide.add(0);
    wide.root = wide.nodes[0].get();
    for (int i = 0; i < 255; ++i) {
        wide.nodes[i]->left = wide.nodes[2 * i + 1].get();
        wide.nodes[i]->right = wide.nodes[2 * i + 2].get();
    }
    check(solution, wide, true);
    wide.nodes.back()->val = 100;
    check(solution, wide, false);
    std::cout << "10066 exhaustive trees, 8 literals, 1 empty extension, 3 deep and 2 wide cases passed; input unchanged\n";
}
