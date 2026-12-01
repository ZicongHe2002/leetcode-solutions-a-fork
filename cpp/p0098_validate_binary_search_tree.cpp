#include <vector>

// TreeNode is provided by the caller / LeetCode.
class Solution {
public:
    bool isValidBST(TreeNode* root) {
        std::vector<TreeNode*> pending;
        TreeNode* previous = nullptr;
        auto* current = root;
        while (current != nullptr || !pending.empty()) {
            while (current != nullptr) {
                pending.push_back(current);
                current = current->left;
            }
            current = pending.back();
            pending.pop_back();
            if (previous != nullptr && current->val <= previous->val) return false;
            previous = current;
            current = current->right;
        }
        return true;
    }
};
