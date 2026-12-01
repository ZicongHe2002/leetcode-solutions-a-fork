// TreeNode is supplied by the caller / LeetCode.
class Solution {
    static int leftHeight(const TreeNode* node) {
        int height = 0;
        while (node != nullptr) {
            ++height;
            node = node->left;
        }
        return height;
    }

public:
    int countNodes(TreeNode* root) {
        int count = 0;
        while (root != nullptr) {
            const int left = leftHeight(root->left);
            const int right = leftHeight(root->right);
            if (left == right) {
                count += 1 << left;
                root = root->right;
            } else {
                count += 1 << right;
                root = root->left;
            }
        }
        return count;
    }
};
