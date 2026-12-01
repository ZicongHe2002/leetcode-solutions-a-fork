#include <algorithm>
#include <cassert>
#include <iostream>
#include <memory>
#include <vector>

struct ListNode {
    int val;
    ListNode* next;
    explicit ListNode(int value = 0, ListNode* successor = nullptr)
        : val(value), next(successor) {}
};
#include "../../cpp/p0086_partition_list.cpp"

void checkExpected(Solution& solution, const std::vector<int>& values, int x,
                   const std::vector<std::size_t>& expectedIndices) {
    assert(expectedIndices.size() == values.size());
    std::vector<std::unique_ptr<ListNode>> storage;
    for (int value : values) {
        storage.push_back(std::make_unique<ListNode>(value));
        if (storage.size() > 1) storage[storage.size() - 2]->next = storage.back().get();
    }
    auto* cursor = solution.partition(storage.empty() ? nullptr : storage[0].get(), x);
    for (std::size_t index : expectedIndices) {
        assert(index < values.size());
        assert(cursor == storage[index].get()); // Identity checks stability even for equal values.
        assert(cursor->val == values[index]);
        cursor = cursor->next;
    }
    assert(cursor == nullptr); // Finite traversal catches extra nodes and cycles.
    for (std::size_t i = 0; i < values.size(); ++i) assert(storage[i]->val == values[i]);
}

void check(Solution& solution, const std::vector<int>& values, int x) {
    // Declarative two-pass oracle; it never modifies or follows linked-list pointers.
    std::vector<std::size_t> expected;
    for (std::size_t i = 0; i < values.size(); ++i) if (values[i] < x) expected.push_back(i);
    for (std::size_t i = 0; i < values.size(); ++i) if (values[i] >= x) expected.push_back(i);
    checkExpected(solution, values, x, expected);
}

int main() {
    Solution solution;
    checkExpected(solution, {}, 0, {});
    checkExpected(solution, {1}, 1, {0});
    checkExpected(solution, {2, 1}, 2, {1, 0});
    checkExpected(solution, {1, 4, 3, 2, 5, 2}, 3, {0, 3, 5, 1, 2, 4});
    checkExpected(solution, {3, 1, 3, 1, 3}, 3, {1, 3, 0, 2, 4});
    checkExpected(solution, {-100, 100, -100, 100}, 0, {0, 2, 1, 3});
    checkExpected(solution, {0, 1, 2}, -200, {0, 1, 2});
    checkExpected(solution, {2, 1, 0}, 200, {0, 1, 2});
    int cases = 0, combinations = 1;
    for (int length = 0; length <= 7; ++length, combinations *= 3) {
        for (int code = 0; code < combinations; ++code) {
            int encoded = code;
            std::vector<int> values(length);
            for (int& value : values) { value = encoded % 3 - 1; encoded /= 3; }
            for (int x = -2; x <= 2; ++x) { check(solution, values, x); ++cases; }
        }
    }
    assert(cases == 16400);
    check(solution, std::vector<int>(200, -100), 0);
    check(solution, std::vector<int>(200, 100), 0);
    std::vector<int> alternating, ascending;
    for (int i = 0; i < 200; ++i) {
        alternating.push_back(i % 2 ? -100 : 100);
        ascending.push_back(i - 100);
    }
    check(solution, alternating, 0);
    check(solution, ascending, 0);
    std::reverse(ascending.begin(), ascending.end());
    check(solution, ascending, 0);
    check(solution, alternating, -200);
    check(solution, alternating, 200);
    std::cout << "16400 exhaustive partitions, 8 literals and 7 length-200 cases passed; stable node identities and null termination checked\n";
}
