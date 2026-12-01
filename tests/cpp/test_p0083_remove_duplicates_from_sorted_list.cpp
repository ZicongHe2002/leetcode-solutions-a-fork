#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <vector>

struct ListNode {
    int val;
    ListNode* next;
    explicit ListNode(int value = 0, ListNode* successor = nullptr)
        : val(value), next(successor) {}
};
#include "../../cpp/p0083_remove_duplicates_from_sorted_list.cpp"

void checkExpected(Solution& solution, const std::vector<int>& values,
                   const std::vector<int>& expected) {
    assert(std::is_sorted(values.begin(), values.end()));
    std::vector<std::unique_ptr<ListNode>> storage;
    std::map<int, ListNode*> first;
    for (int value : values) {
        storage.push_back(std::make_unique<ListNode>(value));
        first.emplace(value, storage.back().get());
        if (storage.size() > 1) storage[storage.size() - 2]->next = storage.back().get();
    }
    auto* cursor = solution.deleteDuplicates(storage.empty() ? nullptr : storage[0].get());
    for (int value : expected) {
        assert(cursor == first.at(value));
        assert(cursor->val == value);
        cursor = cursor->next;
    }
    assert(cursor == nullptr); // Also catches extra duplicate nodes and cycles.
    for (std::size_t i = 0; i < values.size(); ++i) assert(storage[i]->val == values[i]);
    // Storage owns detached nodes too; unlinking does not transfer allocation ownership.
}

void check(Solution& solution, const std::vector<int>& values) {
    const std::set<int> distinct(values.begin(), values.end());
    checkExpected(solution, values, {distinct.begin(), distinct.end()});
}

int main() {
    Solution solution;
    checkExpected(solution, {}, {});
    checkExpected(solution, {4}, {4});
    checkExpected(solution, {2, 2}, {2});
    checkExpected(solution, {1, 1, 1}, {1});
    checkExpected(solution, {-3, -2, -2, 0, 0}, {-3, -2, 0});
    checkExpected(solution, {-100, -100, 100, 100}, {-100, 100});
    checkExpected(solution, {-2, -1, 0, 1}, {-2, -1, 0, 1});
    const int alphabet[] = {-100, -1, 0, 1, 100};
    for (int code = 0; code < 3125; ++code) {
        int encoded = code;
        std::vector<int> values;
        for (int value : alphabet) {
            values.insert(values.end(), encoded % 5, value);
            encoded /= 5;
        }
        check(solution, values);
    }
    check(solution, std::vector<int>(300, 7));
    std::vector<int> doubled, tripled, extremes(150, -100), allValues;
    extremes.insert(extremes.end(), 150, 100);
    for (int value = -100; value < 50; ++value) doubled.insert(doubled.end(), 2, value);
    for (int value = -50; value < 50; ++value) tripled.insert(tripled.end(), 3, value);
    for (int value = -100; value <= 100; ++value) allValues.push_back(value);
    check(solution, doubled);
    check(solution, tripled);
    check(solution, extremes);
    check(solution, allValues);
    std::cout << "3125 frequency lists, 7 literals, 4 length-300 and 1 full-value-range cases passed; first-node identity retained\n";
}
