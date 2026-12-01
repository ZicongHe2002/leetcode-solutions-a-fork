#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

struct TreeNode {
    int val = 0;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
};

#include "../../cpp/p0257_binary_tree_paths.cpp"

std::vector<std::string> verify(Solution& solution, std::vector<TreeNode>& nodes, const std::vector<int>& parents) {
    std::vector<std::string> expected;
    for (int leaf = 0; leaf < static_cast<int>(nodes.size()); ++leaf) {
        if (nodes[leaf].left != nullptr || nodes[leaf].right != nullptr) continue;
        std::vector<int> path;
        for (int current = leaf; current != -1; current = parents[current]) path.push_back(nodes[current].val);
        std::reverse(path.begin(), path.end());
        std::string text;
        for (int value : path) {
            if (!text.empty()) text += "->";
            text += std::to_string(value);
        }
        expected.push_back(text);
    }
    const auto before = nodes;
    auto actual = solution.binaryTreePaths(&nodes[0]);
    std::sort(actual.begin(), actual.end());
    std::sort(expected.begin(), expected.end());
    assert(actual == expected);
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        assert(nodes[i].val == before[i].val);
        assert(nodes[i].left == before[i].left && nodes[i].right == before[i].right);
    }
    return actual;
}

TreeNode* parse(const std::string& shape, std::size_t& position, int parent,
                std::vector<TreeNode>& nodes, std::vector<int>& parents, int& used) {
    if (shape[position++] == '#') return nullptr;
    const int index = used++;
    nodes[index].val = index % 3 - 1;
    parents[index] = parent;
    nodes[index].left = parse(shape, position, index, nodes, parents, used);
    nodes[index].right = parse(shape, position, index, nodes, parents, used);
    assert(shape[position++] == ')');
    return &nodes[index];
}

int main() {
    Solution solution;
    std::vector<TreeNode> sample(4);
    sample[0].val=1; sample[1].val=2; sample[2].val=3; sample[3].val=5;
    sample[0].left=&sample[1]; sample[0].right=&sample[2]; sample[1].right=&sample[3];
    assert((verify(solution,sample,{-1,0,0,1}) == std::vector<std::string>{"1->2->5","1->3"}));
    std::vector<TreeNode> duplicate(3);
    duplicate[1].val=duplicate[2].val=1;
    duplicate[0].left=&duplicate[1]; duplicate[0].right=&duplicate[2];
    assert((verify(solution,duplicate,{-1,0,0}) == std::vector<std::string>{"0->1","0->1"}));
    std::vector<std::vector<std::string>> shapes(8);
    shapes[0] = {"#"};
    int checked = 0;
    for (int n = 1; n <= 7; ++n) {
        for (int left = 0; left < n; ++left)
            for (const auto& a : shapes[left]) for (const auto& b : shapes[n-1-left])
                shapes[n].push_back("(" + a + b + ")");
        for (const auto& shape : shapes[n]) {
            std::vector<TreeNode> nodes(n);
            std::vector<int> parents(n);
            std::size_t position = 0;
            int used = 0;
            assert(parse(shape,position,-1,nodes,parents,used) == &nodes[0]);
            assert(position == shape.size() && used == n);
            verify(solution,nodes,parents);
            ++checked;
        }
    }
    assert(checked == 625);
    for (bool chain : {false,true}) {
        std::vector<TreeNode> nodes(100);
        std::vector<int> parents(100,-1);
        for (int i = 0; i < 100; ++i) {
            nodes[i].val = i == 99 ? 100 : i-100;
            if (i == 0) continue;
            const int parent = chain ? i-1 : (i-1)/2;
            parents[i] = parent;
            if (chain || i%2 == 1) nodes[parent].left = &nodes[i];
            else nodes[parent].right = &nodes[i];
        }
        verify(solution,nodes,parents);
    }
    std::cout << "2 literal trees, all 625 ordered shapes through 7 nodes and 2 size-100 trees passed; duplicate paths preserved\n";
}
