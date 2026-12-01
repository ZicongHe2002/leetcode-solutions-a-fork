#include <cassert>
#include <climits>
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
#include "../../cpp/p0098_validate_binary_search_tree.cpp"

using Arena = std::vector<std::unique_ptr<TreeNode>>;

TreeNode* build(const std::string& shape, std::size_t& pos, const std::vector<int>& values,
                std::size_t& index, Arena& arena) {
    const char token = shape.at(pos++);
    if (token == '.') return nullptr;
    assert(token == '(');
    arena.push_back(std::make_unique<TreeNode>(values.at(index++)));
    auto* node = arena.back().get();
    node->left = build(shape, pos, values, index, arena);
    node->right = build(shape, pos, values, index, arena);
    assert(shape.at(pos++) == ')');
    return node;
}

bool boundOracle(TreeNode* node, long long lower = LLONG_MIN, long long upper = LLONG_MAX) {
    if (!node) return true;
    return lower < node->val && node->val < upper
        && boundOracle(node->left, lower, node->val)
        && boundOracle(node->right, node->val, upper);
}

void check(Solution& solution, TreeNode* root, bool expected) {
    std::vector<std::tuple<TreeNode*, int, TreeNode*, TreeNode*>> original;
    std::vector<TreeNode*> pending;
    if (root) pending.push_back(root);
    while (!pending.empty()) {
        auto* node = pending.back(); pending.pop_back();
        original.emplace_back(node, node->val, node->left, node->right);
        if (node->left) pending.push_back(node->left);
        if (node->right) pending.push_back(node->right);
    }
    assert(solution.isValidBST(root) == expected);
    for (const auto& [node, value, left, right] : original)
        assert(node->val == value && node->left == left && node->right == right);
}

void literal(Solution& solution, const std::string& shape, const std::vector<int>& values, bool expected) {
    Arena arena;
    std::size_t pos = 0, index = 0;
    auto* root = build(shape, pos, values, index, arena);
    assert(pos == shape.size() && index == values.size());
    check(solution, root, expected);
}

int main() {
    Solution solution;
    literal(solution, "(..)", {INT_MIN}, true);
    literal(solution, "(..)", {INT_MAX}, true);
    literal(solution, "((..)(..))", {0, INT_MIN, INT_MAX}, true);
    literal(solution, "((..)(..))", {2, 1, 3}, true);
    literal(solution, "((..).)", {1, 1}, false);
    literal(solution, "(.(..))", {1, 1}, false);
    literal(solution, "((..)((..)(..)))", {10, 5, 15, 6, 20}, false);
    literal(solution, "((..)((..)(..)))", {10, 5, 15, 10, 20}, false);
    literal(solution, "((.(..)).)", {10, 5, 12}, false);
    check(solution, nullptr, true); // Outside official nonempty input; harmless extension.
    std::vector<std::vector<std::string>> shapes(6);
    shapes[0] = {"."};
    int cases = 0, assignments = 1;
    for (int size = 1; size <= 5; ++size) {
        for (int leftSize = 0; leftSize < size; ++leftSize)
            for (const auto& left : shapes[leftSize])
                for (const auto& right : shapes[size - 1 - leftSize])
                    shapes[size].push_back("(" + left + right + ")");
        assignments *= 3;
        for (const auto& shape : shapes[size]) {
            for (int code = 0; code < assignments; ++code) {
                int encoded = code;
                std::vector<int> values(size);
                for (int& value : values) { value = encoded % 3 - 1; encoded /= 3; }
                Arena arena;
                std::size_t pos = 0, index = 0;
                auto* root = build(shape, pos, values, index, arena);
                check(solution, root, boundOracle(root));
                ++cases;
            }
        }
    }
    assert(cases == 11496);
    for (bool rightward : {false, true}) {
        Arena arena;
        for (int i = 0; i < 10000; ++i) {
            arena.push_back(std::make_unique<TreeNode>(rightward ? i - 5000 : 5000 - i));
            if (i > 0) {
                if (rightward) arena[i - 1]->right = arena[i].get();
                else arena[i - 1]->left = arena[i].get();
            }
        }
        check(solution, arena[0].get(), true);
        arena.back()->val = arena[0]->val;
        check(solution, arena[0].get(), false);
    }
    std::cout << "11496 exhaustive labeled trees, 9 literals, 1 empty extension and 4 depth-10000 cases passed; input unchanged\n";
}
