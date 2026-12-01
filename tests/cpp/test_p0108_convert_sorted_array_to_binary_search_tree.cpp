#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(int value = 0) : val(value), left(nullptr), right(nullptr) {}
};
#include "../../cpp/p0108_convert_sorted_array_to_binary_search_tree.cpp"

void check(Solution& solution, std::vector<int> values) {
    for (std::size_t i = 1; i < values.size(); ++i) assert(values[i - 1] < values[i]);
    const auto original = values;
    auto* root = solution.sortedArrayToBST(values);
    assert(values == original);
    std::vector<TreeNode*> pending, allocated;
    std::unordered_set<TreeNode*> seen;
    if (root) pending.push_back(root);
    while (!pending.empty()) {
        auto* node = pending.back(); pending.pop_back();
        assert(seen.insert(node).second);
        allocated.push_back(node);
        assert(allocated.size() <= values.size());
        if (node->left) pending.push_back(node->left);
        if (node->right) pending.push_back(node->right);
    }
    assert(allocated.size() == values.size());
    std::unordered_map<TreeNode*, int> height;
    for (auto it = allocated.rbegin(); it != allocated.rend(); ++it) {
        auto* node = *it;
        const int left = node->left ? height.at(node->left) : 0;
        const int right = node->right ? height.at(node->right) : 0;
        assert(std::abs(left - right) <= 1);
        height[node] = 1 + std::max(left, right);
    }
    std::vector<int> inorder;
    auto* current = root;
    while (current || !pending.empty()) {
        while (current) { pending.push_back(current); current = current->left; }
        current = pending.back(); pending.pop_back();
        inorder.push_back(current->val);
        current = current->right;
    }
    assert(inorder == values);
    for (auto* node : allocated) delete node;
}

int main() {
    Solution solution;
    check(solution, {0});
    check(solution, {-10, -3, 0, 5, 9});
    check(solution, {1, 3});
    check(solution, {-10000, 10000});
    check(solution, {}); // Separate extension beyond the official nonempty contract.
    const int alphabet[] = {-10000, -5000, -3, -1, 0, 1, 2, 5000, 10000};
    for (int mask = 1; mask < 512; ++mask) {
        std::vector<int> values;
        for (int bit = 0; bit < 9; ++bit) if (mask & (1 << bit)) values.push_back(alphabet[bit]);
        check(solution, values);
    }
    for (int length = 1; length <= 256; ++length) {
        std::vector<int> consecutive, spaced;
        for (int i = 0; i < length; ++i) {
            consecutive.push_back(i - length / 2);
            spaced.push_back(3 * i - 1000);
        }
        check(solution, consecutive);
        check(solution, spaced);
    }
    for (int length : {511, 512, 513, 1023, 1024, 1025, 4095, 4096, 4097, 9999, 10000}) {
        std::vector<int> values;
        for (int i = 0; i < length; ++i) values.push_back(i - 5000);
        check(solution, values);
    }
    std::cout << "511 subsets, 512 short arrays, 11 large boundaries, 4 literals and 1 empty extension passed; inorder/balance/node uniqueness/input preservation checked\n";
}
