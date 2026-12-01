#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(int value = 0) : val(value), left(nullptr), right(nullptr) {}
};
#include "../../cpp/p0105_construct_binary_tree_from_preorder_and_inorder_traversal.cpp"

void fromShape(const std::string& shape, std::size_t& pos, int& label,
               std::vector<int>& preorder, std::vector<int>& inorder) {
    const char token = shape.at(pos++);
    if (token == '.') return;
    assert(token == 'N');
    const int value = (label % 2 ? -label : label) * 7;
    ++label;
    preorder.push_back(value);
    fromShape(shape, pos, label, preorder, inorder);
    inorder.push_back(value);
    fromShape(shape, pos, label, preorder, inorder);
}

void check(Solution& solution, std::vector<int> preorder, std::vector<int> inorder,
           const std::string& expectedShape) {
    const auto originalPreorder = preorder, originalInorder = inorder;
    auto* root = solution.buildTree(preorder, inorder);
    assert(preorder == originalPreorder && inorder == originalInorder);
    std::unordered_set<TreeNode*> seen;
    std::vector<TreeNode*> pending{root}, allocated;
    std::vector<int> actualPreorder, actualInorder;
    std::string actualShape;
    while (!pending.empty()) {
        auto* node = pending.back(); pending.pop_back();
        if (!node) { actualShape += '.'; continue; }
        assert(seen.insert(node).second); // No cycles or reused child nodes.
        allocated.push_back(node);
        assert(allocated.size() <= preorder.size());
        actualShape += 'N';
        actualPreorder.push_back(node->val);
        pending.push_back(node->right);
        pending.push_back(node->left);
    }
    assert(actualShape == expectedShape);
    assert(actualPreorder == preorder && allocated.size() == preorder.size());
    auto* current = root;
    while (current || !pending.empty()) {
        while (current) { pending.push_back(current); current = current->left; }
        current = pending.back(); pending.pop_back();
        actualInorder.push_back(current->val);
        current = current->right;
    }
    assert(actualInorder == inorder);
    for (auto* node : allocated) delete node;
}

int main() {
    Solution solution;
    check(solution, {-1}, {-1}, "N..");
    check(solution, {3, 9, 20, 15, 7}, {9, 3, 15, 20, 7}, "NN..NN..N..");
    check(solution, {1, 2, 3, 4, 5}, {3, 2, 4, 1, 5}, "NNN..N..N..");
    check(solution, {1, 2, 3}, {3, 2, 1}, "NNN....");
    check(solution, {1, 2, 3}, {1, 2, 3}, "N.N.N..");
    check(solution, {-3000, 3000}, {3000, -3000}, "NN...");
    check(solution, {}, {}, "."); // Separate extension beyond the official nonempty contract.
    std::vector<std::vector<std::string>> shapes(8);
    shapes[0] = {"."};
    int cases = 0;
    for (int size = 1; size <= 7; ++size) {
        for (int leftSize = 0; leftSize < size; ++leftSize)
            for (const auto& left : shapes[leftSize])
                for (const auto& right : shapes[size - 1 - leftSize])
                    shapes[size].push_back("N" + left + right);
        for (const auto& shape : shapes[size]) {
            std::vector<int> preorder, inorder;
            std::size_t pos = 0;
            int label = 0;
            fromShape(shape, pos, label, preorder, inorder);
            assert(pos == shape.size() && label == size);
            check(solution, preorder, inorder, shape);
            ++cases;
        }
    }
    assert(cases == 625);
    std::vector<int> preorder;
    for (int i = 0; i < 3000; ++i) preorder.push_back(i);
    auto inorder = preorder;
    std::reverse(inorder.begin(), inorder.end());
    check(solution, preorder, inorder, std::string(3000, 'N') + std::string(3001, '.'));
    std::string rightShape;
    for (int i = 0; i < 3000; ++i) rightShape += "N.";
    check(solution, preorder, preorder, rightShape + '.');
    std::cout << "625 shapes, 6 literals, 1 empty extension and 2 size-3000 chains passed; shape/traversals/ownership/input preservation checked\n";
}
