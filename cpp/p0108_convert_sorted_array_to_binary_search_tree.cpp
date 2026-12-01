#include <vector>

// TreeNode is provided by the caller / LeetCode.
class Solution {
    static TreeNode* build(const std::vector<int>& nums, std::size_t first, std::size_t last) {
        if (first == last) return nullptr;
        const auto middle = first + (last - first) / 2;
        auto* root = new TreeNode(nums[middle]);
        root->left = build(nums, first, middle);
        root->right = build(nums, middle + 1, last);
        return root;
    }

public:
    TreeNode* sortedArrayToBST(std::vector<int>& nums) {
        return build(nums, 0, nums.size());
    }
};
