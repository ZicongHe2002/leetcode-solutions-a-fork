#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

struct ListNode {
    int val = 0;
    ListNode* next = nullptr;
};

#include "../../cpp/p0234_palindrome_linked_list.cpp"

void check(const std::vector<int>& values) {
    assert(!values.empty());
    const bool expected = std::equal(values.begin(), values.end(), values.rbegin());
    std::vector<ListNode> nodes(values.size());
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        nodes[i].val = values[i];
        if (i + 1 < nodes.size()) nodes[i].next = &nodes[i + 1];
    }
    Solution solution;
    for (int repeat = 0; repeat < 2; ++repeat) {
        assert(solution.isPalindrome(&nodes[0]) == expected);
        for (std::size_t i = 0; i < nodes.size(); ++i) {
            assert(nodes[i].val == values[i]);
            assert(nodes[i].next == (i+1 < nodes.size() ? &nodes[i+1] : nullptr));
        }
    }
}

int main() {
    check({9});
    check({1,2,2,1});
    check({1,2,3,2,1});
    check({1,2});
    check({1,2,3,1});
    check({1,1});
    int combinations = 1;
    int exhaustive = 0;
    for (int length = 1; length <= 8; ++length) {
        combinations *= 3;
        for (int code = 0; code < combinations; ++code) {
            int rest = code;
            std::vector<int> values(length);
            for (int& value : values) { value = rest % 3; rest /= 3; }
            check(values);
            ++exhaustive;
        }
    }
    assert(exhaustive == 9840);
    std::vector<int> even(100000);
    for (int i = 0; i < 50000; ++i) even[i] = even[99999-i] = i % 10;
    check(even);
    even.back() = 1;
    check(even);
    std::vector<int> odd(99999, 9);
    for (int i = 0; i < 49999; ++i) odd[i] = odd[99998-i] = i % 10;
    check(odd);
    std::cout << "6 fixtures, 9840 exhaustive lists and 3 large lists passed twice each; original links restored on true and false\n";
}
