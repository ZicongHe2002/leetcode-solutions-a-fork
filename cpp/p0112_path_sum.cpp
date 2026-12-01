#include <utility>
#include <vector>

// TreeNode is provided by the caller / LeetCode.
class Solution {
public:
    bool hasPathSum(TreeNode* root, int targetSum) {
        if (root == nullptr) return false;
        std::vector<std::pair<TreeNode*, int>> pending{{root, root->val}};
        while (!pending.empty()) {
            const auto [node, sum] = pending.back();
            pending.pop_back();
            if (node->left == nullptr && node->right == nullptr && sum == targetSum) return true;
            if (node->right != nullptr) pending.emplace_back(node->right, sum + node->right->val);
            if (node->left != nullptr) pending.emplace_back(node->left, sum + node->left->val);
        }
        return false;
    }
};
