#include <cassert>
#include <iostream>
#include <memory>
#include <tuple>
#include <unordered_set>
#include <vector>

struct ListNode {
    int val;
    ListNode* next = nullptr;
    explicit ListNode(int value) : val(value) {}
};
#include "../../cpp/p0160_intersection_of_two_linked_lists.cpp"

struct Fixture {
    std::vector<std::unique_ptr<ListNode>> nodes;
    ListNode* a = nullptr;
    ListNode* b = nullptr;
    ListNode* intersection = nullptr;
    ListNode* prepend(int count, ListNode* tail, bool sameValue, int offset) {
        for (int i = count - 1; i >= 0; --i) {
            nodes.push_back(std::make_unique<ListNode>(sameValue ? 100000 : 1 + (i + offset) % 7));
            nodes.back()->next = tail;
            tail = nodes.back().get();
        }
        return tail;
    }
};

ListNode* addressOracle(ListNode* a, ListNode* b) {
    std::unordered_set<ListNode*> visited;
    for (auto* node = a; node != nullptr; node = node->next) visited.insert(node);
    for (auto* node = b; node != nullptr; node = node->next)
        if (visited.count(node)) return node;
    return nullptr;
}

void check(Solution& solution, int prefixA, int prefixB, int common, bool sameValue) {
    Fixture tree;
    tree.intersection = tree.prepend(common, nullptr, sameValue, 0);
    tree.a = tree.prepend(prefixA, tree.intersection, sameValue, 1);
    tree.b = tree.prepend(prefixB, tree.intersection, sameValue, 2);
    assert(addressOracle(tree.a, tree.b) == tree.intersection);
    std::vector<std::tuple<int, ListNode*>> before;
    for (const auto& node : tree.nodes) before.emplace_back(node->val, node->next);
    assert(solution.getIntersectionNode(tree.a, tree.b) == tree.intersection);
    for (std::size_t i = 0; i < tree.nodes.size(); ++i)
        assert(before[i] == std::make_tuple(tree.nodes[i]->val, tree.nodes[i]->next));
}

int main() {
    Solution solution;
    int cases = 0;
    for (int a = 0; a <= 5; ++a)
        for (int b = 0; b <= 5; ++b)
            for (int c = 0; c <= 5; ++c) {
                if (a + c == 0 || b + c == 0) continue;
                for (bool sameValue : {false,true}) {
                    check(solution, a, b, c, sameValue);
                    ++cases;
                }
            }
    assert(cases == 410);
    check(solution, 29999, 1, 1, true);
    check(solution, 1, 29999, 1, true);
    check(solution, 0, 0, 30000, false);
    check(solution, 30000, 30000, 0, true);
    check(solution, 15000, 10000, 15000, false);
    // Extra robustness: the official contract has nonempty input lists.
    check(solution, 0, 0, 0, true);
    check(solution, 0, 5, 0, true);
    check(solution, 5, 0, 0, true);
    std::cout << "410 exhaustive prefix/suffix structures, 5 large cases and 3 empty-head robustness cases passed; nodes and links unchanged\n";
}
