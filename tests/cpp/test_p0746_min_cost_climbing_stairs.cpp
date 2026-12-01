#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <vector>

#include "../../cpp/p0746_min_cost_climbing_stairs.cpp"

void paths(const std::vector<int>& cost, int step, int paid, int& best) {
    if (step >= static_cast<int>(cost.size())) {
        best = std::min(best, paid);
        return;
    }
    paths(cost, step + 1, paid + cost[step], best);
    paths(cost, step + 2, paid + cost[step], best);
}

int reference(const std::vector<int>& cost) {
    int best = INT_MAX;
    paths(cost, 0, 0, best);
    paths(cost, 1, 0, best);
    return best;
}

void check(std::vector<int> cost, int expected) {
    const auto original = cost;
    Solution solution;
    assert(solution.minCostClimbingStairs(cost) == expected);
    assert(cost == original);
}

int main() {
    check({10, 15, 20}, 15);
    check({1, 100, 1, 1, 1, 100, 1, 1, 100, 1}, 6);
    check({0, 0}, 0);
    check({5, 1}, 1);
    check({1, 5}, 1);
    check({0, 99, 0, 99, 0}, 0);
    check({2, 2, 2}, 2);
    check({999, 999}, 999);
    const int values[] = {0, 1, 7};
    int combinations = 3, count = 0;
    for (int n = 2; n <= 8; ++n) {
        combinations *= 3;
        for (int code = 0; code < combinations; ++code) {
            int remaining = code;
            std::vector<int> cost(n);
            for (int& value : cost) {
                value = values[remaining % 3];
                remaining /= 3;
            }
            check(cost, reference(cost));
            ++count;
        }
    }
    assert(count == 9837);
    check(std::vector<int>(1000, 999), 499500);
    check(std::vector<int>(999, 999), 498501);
    check(std::vector<int>(1000, 0), 0);
    std::vector<int> alternating(1000, 999);
    for (int i = 0; i < 1000; i += 2) alternating[i] = 0;
    check(alternating, 0);
    std::cout << "8 literals, 9837 exhaustive-path oracle arrays and 4 near-limit cases passed\n";
}
