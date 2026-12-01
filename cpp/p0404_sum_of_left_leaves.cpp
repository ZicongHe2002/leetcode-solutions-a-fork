#include <utility>
#include <vector>

// TreeNode is supplied by the caller / LeetCode.
class Solution {
public:
    int sumOfLeftLeaves(TreeNode* root) {
        if (root == nullptr) return 0;
        std::vector<std::pair<const TreeNode*,bool>> pending{{root,false}};
        int sum = 0;
        while (!pending.empty()) {
            const auto [node,isLeft] = pending.back();
            pending.pop_back();
            if (isLeft && node->left == nullptr && node->right == nullptr)
                sum += node->val;
            if (node->right != nullptr) pending.emplace_back(node->right,false);
            if (node->left != nullptr) pending.emplace_back(node->left,true);
        }
        return sum;
    }
};
