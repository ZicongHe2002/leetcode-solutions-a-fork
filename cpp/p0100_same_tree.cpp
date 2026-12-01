#include <utility>
#include <vector>

// TreeNode is provided by the caller / LeetCode.
class Solution {
public:
    bool isSameTree(TreeNode* p, TreeNode* q) {
        std::vector<std::pair<TreeNode*, TreeNode*>> pending{{p, q}};
        while (!pending.empty()) {
            const auto [a, b] = pending.back();
            pending.pop_back();
            if (a == nullptr || b == nullptr) {
                if (a != b) return false;
                continue;
            }
            if (a->val != b->val) return false;
            pending.emplace_back(a->right, b->right);
            pending.emplace_back(a->left, b->left);
        }
        return true;
    }
};
