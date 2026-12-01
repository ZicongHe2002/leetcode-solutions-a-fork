#include <utility>
#include <vector>

// TreeNode is provided by the caller / LeetCode.
class Solution {
public:
    bool isSymmetric(TreeNode* root) {
        if (root == nullptr) return true;
        std::vector<std::pair<TreeNode*, TreeNode*>> pending{{root->left, root->right}};
        while (!pending.empty()) {
            const auto [a, b] = pending.back();
            pending.pop_back();
            if (a == nullptr || b == nullptr) {
                if (a != b) return false;
                continue;
            }
            if (a->val != b->val) return false;
            pending.emplace_back(a->left, b->right);
            pending.emplace_back(a->right, b->left);
        }
        return true;
    }
};
