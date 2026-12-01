#include <string>
#include <vector>

// TreeNode is supplied by the caller / LeetCode.
class Solution {
    static void visit(const TreeNode* node, std::string& path, std::vector<std::string>& result) {
        const std::size_t previousLength = path.size();
        if (!path.empty()) path += "->";
        path += std::to_string(node->val);
        if (node->left == nullptr && node->right == nullptr) {
            result.push_back(path);
        } else {
            if (node->left != nullptr) visit(node->left, path, result);
            if (node->right != nullptr) visit(node->right, path, result);
        }
        path.resize(previousLength);
    }

public:
    std::vector<std::string> binaryTreePaths(TreeNode* root) {
        std::vector<std::string> result;
        std::string path;
        visit(root, path, result);
        return result;
    }
};
