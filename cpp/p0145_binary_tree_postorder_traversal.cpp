#include <vector>

// TreeNode is provided by the caller / LeetCode.
class Solution {
public:
    std::vector<int> postorderTraversal(TreeNode* root) {
        std::vector<int> result;
        std::vector<TreeNode*> pending;
        TreeNode* current = root;
        TreeNode* lastVisited = nullptr;
        while (current != nullptr || !pending.empty()) {
            if (current != nullptr) {
                pending.push_back(current);
                current = current->left;
            } else {
                auto* node = pending.back();
                if (node->right != nullptr && lastVisited != node->right) {
                    current = node->right;
                } else {
                    result.push_back(node->val);
                    lastVisited = node;
                    pending.pop_back();
                }
            }
        }
        return result;
    }
};
