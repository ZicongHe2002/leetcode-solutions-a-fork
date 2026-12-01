#include <vector>

// TreeNode is provided by the caller / LeetCode.
class Solution {
public:
    std::vector<int> preorderTraversal(TreeNode* root) {
        if (root == nullptr) return {};
        std::vector<int> result;
        std::vector<TreeNode*> pending{root};
        while (!pending.empty()) {
            auto* node = pending.back();
            pending.pop_back();
            result.push_back(node->val);
            if (node->right) pending.push_back(node->right);
            if (node->left) pending.push_back(node->left);
        }
        return result;
    }
};
