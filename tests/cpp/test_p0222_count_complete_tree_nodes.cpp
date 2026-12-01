#include <cassert>
#include <iostream>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
    explicit TreeNode(int value = 0) : val(value) {}
};

#include "../../cpp/p0222_count_complete_tree_nodes.cpp"

int breadthOracle(TreeNode* root) {
    if (root == nullptr) return 0;
    std::vector<TreeNode*> queue{root};
    for (std::size_t i = 0; i < queue.size(); ++i) {
        if (queue[i]->left != nullptr) queue.push_back(queue[i]->left);
        if (queue[i]->right != nullptr) queue.push_back(queue[i]->right);
    }
    return static_cast<int>(queue.size());
}

void check(int count) {
    std::vector<TreeNode> nodes(count);
    for (int i = 0; i < count; ++i) {
        nodes[i].val = i % 17;
        if (2 * i + 1 < count) nodes[i].left = &nodes[2 * i + 1];
        if (2 * i + 2 < count) nodes[i].right = &nodes[2 * i + 2];
    }
    TreeNode* root = count == 0 ? nullptr : &nodes[0];
    assert(breadthOracle(root) == count);
    Solution solution;
    assert(solution.countNodes(root) == count);
    for (int i = 0; i < count; ++i) {
        assert(nodes[i].val == i % 17);
        assert(nodes[i].left == (2*i+1 < count ? &nodes[2*i+1] : nullptr));
        assert(nodes[i].right == (2*i+2 < count ? &nodes[2*i+2] : nullptr));
    }
}

int main() {
    for (int count = 0; count <= 1023; ++count) check(count);
    for (int exponent = 10; exponent <= 15; ++exponent)
        for (int delta = -1; delta <= 1; ++delta) check((1 << exponent) + delta);
    check(50000);
    std::cout << "1024 small sizes and 19 height-boundary/maximum cases passed; tree links and values preserved\n";
}
