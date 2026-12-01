#include <array>
#include <cassert>
#include <iostream>
#include <vector>

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int value = 0, ListNode* following = nullptr) : val(value), next(following) {}
};

#include "../../cpp/p0203_remove_linked_list_elements.cpp"

void check(const std::vector<int>& values, int target) {
    std::vector<ListNode> nodes;
    nodes.reserve(values.size());
    for (int value : values) nodes.emplace_back(value);
    std::vector<ListNode*> expected;
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        if (i + 1 < nodes.size()) nodes[i].next = &nodes[i + 1];
        if (values[i] != target) expected.push_back(&nodes[i]);
    }
    Solution solution;
    ListNode* current = solution.removeElements(nodes.empty() ? nullptr : &nodes[0], target);
    for (ListNode* wanted : expected) {
        assert(current == wanted);
        current = current->next;
    }
    assert(current == nullptr);
    for (std::size_t i = 0; i < nodes.size(); ++i) assert(nodes[i].val == values[i]);
}

int main() {
    check({1,2,6,3,4,5,6}, 6);
    check({}, 1);
    check({7,7,7,7}, 7);
    check({2,2,1,2,2,3,2,2}, 2);
    check({1,2,3}, 0);
    check({50}, 50);
    int combinations = 1;
    int exhaustive = 0;
    for (int length = 0; length <= 7; ++length) {
        for (int code = 0; code < combinations; ++code) {
            int rest = code;
            std::vector<int> values(length);
            for (int& value : values) { value = rest % 3 + 1; rest /= 3; }
            for (int target : std::array<int,5>{0,1,2,3,50}) {
                check(values, target);
                ++exhaustive;
            }
        }
        combinations *= 3;
    }
    assert(exhaustive == 16400);
    check(std::vector<int>(10000, 7), 7);
    check(std::vector<int>(10000, 7), 0);
    std::vector<int> mixed(10000);
    for (int i = 0; i < 10000; ++i) mixed[i] = i % 50 + 1;
    check(mixed, 1);
    std::cout << "6 fixtures, 16400 exhaustive cases and 3 maximum-size lists passed; exact node identities verified\n";
}
