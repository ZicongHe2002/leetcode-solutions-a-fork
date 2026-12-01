#include <cassert>
#include <iostream>
#include <vector>

#include "../../cpp/p0724_find_pivot_index.cpp"

int reference(const std::vector<int>& nums) {
    const int n = static_cast<int>(nums.size());
    for (int pivot = 0; pivot < n; ++pivot) {
        long long left = 0, right = 0;
        for (int i = 0; i < pivot; ++i) left += nums[i];
        for (int i = pivot + 1; i < n; ++i) right += nums[i];
        if (left == right) return pivot;
    }
    return -1;
}

void check(std::vector<int> nums, int expected) {
    const auto original = nums;
    Solution solution;
    assert(solution.pivotIndex(nums) == expected);
    assert(nums == original);
}

int main() {
    check({1, 7, 3, 6, 5, 6}, 3);
    check({1, 2, 3}, -1);
    check({2, 1, -1}, 0);
    check({0}, 0);
    check({-1, -1, -1, -1, -1, 0}, 2);
    check({0, 0, 0}, 0);
    check({1, -1, 2}, 2);
    check({-1, 0, 1}, -1);
    check({1000}, 0);
    int count = 0, combinations = 1;
    for (int n = 1; n <= 7; ++n) {
        combinations *= 5;
        for (int code = 0; code < combinations; ++code) {
            int value = code;
            std::vector<int> nums(n);
            for (int& x : nums) {
                x = value % 5 - 2;
                value /= 5;
            }
            check(nums, reference(nums));
            ++count;
        }
    }
    assert(count == 97655);
    check(std::vector<int>(10000, 0), 0);
    check(std::vector<int>(10000, 1000), -1);
    check(std::vector<int>(9999, -1000), 4999);
    std::vector<int> edge(10000, 0);
    edge.front() = 1000;
    check(edge, 0);
    edge.front() = 0;
    edge.back() = 1000;
    check(edge, 9999);
    std::cout << "9 literals, 97655 explicit-sum oracle arrays and 5 near-limit cases passed\n";
}
