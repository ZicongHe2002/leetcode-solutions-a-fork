#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

struct ListNode {
    int val = 0;
    ListNode* next = nullptr;
};

#include "../../cpp/p0237_delete_node_in_a_linked_list.cpp"

void check(const std::vector<int>& values, int position) {
    assert(position >= 0 && position + 1 < static_cast<int>(values.size()));
    std::vector<ListNode> nodes(values.size());
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        nodes[i].val = values[i];
        if (i + 1 < nodes.size()) nodes[i].next = &nodes[i+1];
    }
    auto expected = values;
    expected.erase(expected.begin() + position);
    Solution solution;
    solution.deleteNode(&nodes[position]);
    ListNode* current = &nodes[0];
    for (int wanted : expected) {
        assert(current != nullptr && current->val == wanted);
        current = current->next;
    }
    assert(current == nullptr);
}

int main() {
    check({4,5,1,9}, 1);
    check({4,5,1,9}, 2);
    check({-1000,1000}, 0);
    check({1,2,3}, 0);
    int exhaustive = 0;
    for (int n = 2; n <= 7; ++n) {
        std::vector<int> values(n);
        std::iota(values.begin(), values.end(), -3);
        do {
            for (int position = 0; position < n-1; ++position) {
                check(values, position);
                ++exhaustive;
            }
        } while (std::next_permutation(values.begin(), values.end()));
    }
    assert(exhaustive == 34406);
    std::vector<int> large(1000);
    std::iota(large.begin(), large.end(), -500);
    for (int position : {0,499,998}) check(large, position);
    std::cout << "4 fixtures, 34406 permutation/position cases and 3 maximum-size cases passed\n";
}
