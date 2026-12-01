#include <cassert>
#include <iostream>
#include <memory>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
    explicit TreeNode(int value) : val(value) {}
};

#include "../../cpp/p0404_sum_of_left_leaves.cpp"

int structuralOracle(const std::vector<int>& values, const std::vector<int>& left,
                     const std::vector<int>& right) {
    int sum = 0;
    for (int child : left)
        if (child >= 0 && left[child] == -1 && right[child] == -1) sum += values[child];
    return sum;
}

void check(const std::vector<int>& values, const std::vector<int>& left,
           const std::vector<int>& right, int expected) {
    std::vector<std::unique_ptr<TreeNode>> nodes;
    for (int value : values) nodes.push_back(std::make_unique<TreeNode>(value));
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        if (left[i] >= 0) nodes[i]->left = nodes[left[i]].get();
        if (right[i] >= 0) nodes[i]->right = nodes[right[i]].get();
    }
    std::vector<std::tuple<int,TreeNode*,TreeNode*>> before;
    for (const auto& node : nodes) before.emplace_back(node->val,node->left,node->right);
    Solution solution;
    assert(solution.sumOfLeftLeaves(nodes[0].get()) == expected);
    for (std::size_t i = 0; i < nodes.size(); ++i)
        assert(std::make_tuple(nodes[i]->val,nodes[i]->left,nodes[i]->right) == before[i]);
}

int main() {
    check({3,9,20,15,7},{1,-1,3,-1,-1},{2,-1,4,-1,-1},24);
    check({1},{-1},{-1},0);
    check({1,7},{-1,-1},{1,-1},0);
    check({10,8,3},{1,-1,-1},{-1,2,-1},0);
    check({0,-5,6,-7},{1,3,-1,-1},{2,-1,-1,-1},-7);
    check({5,0,9},{1,-1,-1},{2,-1,-1},0);
    std::mt19937 rng(404);
    std::uniform_int_distribution<int> size(1,100), value(-1000,1000);
    for (int trial = 0; trial < 5000; ++trial) {
        const int n = size(rng);
        std::vector<int> values(n), left(n,-1), right(n,-1);
        for (int& item : values) item = value(rng);
        std::vector<std::pair<int,bool>> slots{{0,true},{0,false}};
        for (int child = 1; child < n; ++child) {
            std::uniform_int_distribution<int> choose(0,static_cast<int>(slots.size())-1);
            const int selected = choose(rng);
            const auto [parent,isLeft] = slots[selected];
            slots[selected] = slots.back();
            slots.pop_back();
            (isLeft ? left[parent] : right[parent]) = child;
            slots.emplace_back(child,true);
            slots.emplace_back(child,false);
        }
        check(values,left,right,structuralOracle(values,left,right));
    }
    for (int shape = 0; shape < 3; ++shape) {
        std::vector<int> values(1000), left(1000,-1), right(1000,-1);
        for (int i = 0; i < 1000; ++i) {
            values[i] = i%2 == 0 ? -1000 : 1000;
            if (shape == 0 && i+1 < 1000) left[i] = i+1;
            if (shape == 1 && i+1 < 1000) right[i] = i+1;
            if (shape == 2) {
                if (2*i+1 < 1000) left[i] = 2*i+1;
                if (2*i+2 < 1000) right[i] = 2*i+2;
            }
        }
        check(values,left,right,structuralOracle(values,left,right));
    }
    std::cout << "6 literal trees, 5000 seeded trees and 3 maximum-node shapes passed; all node values and links unchanged\n";
}
