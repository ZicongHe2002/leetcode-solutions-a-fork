#include <algorithm>
#include <cstdlib>
#include <vector>

// TreeNode is provided by the caller / LeetCode.
class Solution {
    struct Frame {
        TreeNode* node;
        int stage;
        int leftHeight;
        int rightHeight;
    };

public:
    bool isBalanced(TreeNode* root) {
        if (root == nullptr) return true;
        std::vector<Frame> pending{{root, 0, 0, 0}};
        while (!pending.empty()) {
            auto& frame = pending.back();
            if (frame.stage == 0) {
                frame.stage = 1;
                if (frame.node->left) pending.push_back({frame.node->left, 0, 0, 0});
                continue;
            }
            if (frame.stage == 1) {
                frame.stage = 2;
                if (frame.node->right) pending.push_back({frame.node->right, 0, 0, 0});
                continue;
            }
            if (std::abs(frame.leftHeight - frame.rightHeight) > 1) return false;
            const int height = 1 + std::max(frame.leftHeight, frame.rightHeight);
            pending.pop_back();
            if (!pending.empty()) {
                if (pending.back().stage == 1) pending.back().leftHeight = height;
                else pending.back().rightHeight = height;
            }
        }
        return true;
    }
};
