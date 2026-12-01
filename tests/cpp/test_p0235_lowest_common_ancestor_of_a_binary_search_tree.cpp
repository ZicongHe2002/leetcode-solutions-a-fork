#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

struct TreeNode {
    int val = 0;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
};

#include "../../cpp/p0235_lowest_common_ancestor_of_a_binary_search_tree.cpp"

int ancestorOracle(int p, int q, const std::vector<int>& parents) {
    std::vector<bool> seen(parents.size());
    for (int node = p; node != -1; node = parents[node]) seen[node] = true;
    for (int node = q; node != -1; node = parents[node]) if (seen[node]) return node;
    assert(false);
    return -1;
}

void checkOrder(const std::vector<int>& order, int& queries) {
    const int n = static_cast<int>(order.size());
    std::vector<TreeNode> nodes(n);
    std::vector<int> parents(n, -1);
    for (int i = 0; i < n; ++i) nodes[i].val = i - 3;
    TreeNode* root = &nodes[order[0]];
    for (int position = 1; position < n; ++position) {
        const int index = order[position];
        TreeNode* current = root;
        while (true) {
            TreeNode*& next = nodes[index].val < current->val ? current->left : current->right;
            if (next == nullptr) {
                next = &nodes[index];
                parents[index] = static_cast<int>(current - nodes.data());
                break;
            }
            current = next;
        }
    }
    const auto before = nodes;
    Solution solution;
    for (int p = 0; p < n; ++p) for (int q = 0; q < n; ++q) if (p != q) {
        const int expected = ancestorOracle(p, q, parents);
        assert(solution.lowestCommonAncestor(root, &nodes[p], &nodes[q]) == &nodes[expected]);
        ++queries;
    }
    for (int i = 0; i < n; ++i) {
        assert(nodes[i].val == before[i].val);
        assert(nodes[i].left == before[i].left && nodes[i].right == before[i].right);
    }
}

void checkChain(bool increasing) {
    const int n = 100000;
    std::vector<TreeNode> nodes(n);
    for (int i = 0; i < n; ++i) {
        nodes[i].val = increasing ? i : n-i;
        if (i+1 < n) (increasing ? nodes[i].right : nodes[i].left) = &nodes[i+1];
    }
    Solution solution;
    for (int index : {0,50000,99998}) {
        assert(solution.lowestCommonAncestor(&nodes[0], &nodes[index], &nodes.back()) == &nodes[index]);
        assert(solution.lowestCommonAncestor(&nodes[0], &nodes.back(), &nodes[index]) == &nodes[index]);
    }
    for (int i = 0; i < n; ++i) {
        TreeNode* next = i+1 < n ? &nodes[i+1] : nullptr;
        assert(nodes[i].left == (increasing ? nullptr : next));
        assert(nodes[i].right == (increasing ? next : nullptr));
        assert(nodes[i].val == (increasing ? i : n-i));
    }
}

int main() {
    int trees = 0, queries = 0;
    for (int n = 2; n <= 7; ++n) {
        std::vector<int> order(n);
        std::iota(order.begin(), order.end(), 0);
        do { checkOrder(order, queries); ++trees; } while (std::next_permutation(order.begin(), order.end()));
    }
    assert(trees == 5912 && queries == 236008);
    checkChain(true);
    checkChain(false);
    TreeNode root, left, right;
    left.val = -1000000000;
    right.val = 1000000000;
    root.left = &left;
    root.right = &right;
    Solution solution;
    assert(solution.lowestCommonAncestor(&root, &left, &right) == &root);
    assert(solution.lowestCommonAncestor(&root, &right, &left) == &root);
    std::cout << "5912 insertion orders and 236008 ordered node pairs, 12 deep-chain queries and 2 extreme-value queries passed\n";
}
