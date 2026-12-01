#include <vector>

// TreeNode is provided by the caller / LeetCode.
class Solution {
public:
    TreeNode* buildTree(std::vector<int>& preorder, std::vector<int>& inorder) {
        if (preorder.empty()) return nullptr;
        auto* root = new TreeNode(preorder[0]);
        std::vector<TreeNode*> pending{root};
        std::size_t inPos = 0;
        for (std::size_t i = 1; i < preorder.size(); ++i) {
            auto* parent = pending.back();
            auto* node = new TreeNode(preorder[i]);
            if (parent->val != inorder[inPos]) {
                parent->left = node;
            } else {
                while (!pending.empty() && pending.back()->val == inorder[inPos]) {
                    parent = pending.back();
                    pending.pop_back();
                    ++inPos;
                }
                parent->right = node;
            }
            pending.push_back(node);
        }
        return root;
    }
};
