#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

#include "../../cpp/p0153_find_minimum_in_rotated_sorted_array.cpp"

void check(Solution& solution, std::vector<int> nums, int expected) {
    assert(*std::min_element(nums.begin(), nums.end()) == expected);
    const auto original = nums;
    assert(solution.findMin(nums) == expected);
    assert(nums == original);
}

int main() {
    Solution solution;
    check(solution, {3,4,5,1,2}, 1);
    check(solution, {4,5,6,7,0,1,2}, 0);
    check(solution, {11,13,15,17}, 11);
    check(solution, {1}, 1);
    check(solution, {2,1}, 1);
    check(solution, {-3,-2,-1}, -3);
    check(solution, {-1,-5,-3}, -5);
    check(solution, {3,1,2}, 1);
    const int values[] = {-5000,-17,-1,0,1,23,5000};
    int cases = 0;
    for (int mask = 1; mask < 128; ++mask) {
        std::vector<int> nums;
        for (int i = 0; i < 7; ++i) if (mask & (1 << i)) nums.push_back(values[i]);
        const int expected = nums.front();
        for (std::size_t shift = 0; shift < nums.size(); ++shift) {
            check(solution, nums, expected);
            std::rotate(nums.begin(), nums.begin() + 1, nums.end());
            ++cases;
        }
    }
    assert(cases == 448);
    std::vector<int> largest(5000);
    std::iota(largest.begin(), largest.end(), -2500);
    for (int shift = 0; shift < 5000; ++shift) {
        check(solution, largest, -2500);
        std::rotate(largest.begin(), largest.begin() + 1, largest.end());
    }
    std::cout << "448 exhaustive subset rotations, 8 literals and all 5000 size-5000 rotations passed; input unchanged\n";
}
