#include <queue>
#include <vector>

// TreeNode is provided by the caller / LeetCode.
class Solution {
public:
    std::vector<std::vector<int>> levelOrder(TreeNode* root) {
        if (root == nullptr) return {};
        std::vector<std::vector<int>> result;
        std::queue<TreeNode*> pending;
        pending.push(root);
        while (!pending.empty()) {
            const auto count = pending.size();
            result.emplace_back();
            auto& level = result.back();
            level.reserve(count);
            for (std::size_t i = 0; i < count; ++i) {
                auto* node = pending.front();
                pending.pop();
                level.push_back(node->val);
                if (node->left != nullptr) pending.push(node->left);
                if (node->right != nullptr) pending.push(node->right);
            }
        }
        return result;
    }
};
