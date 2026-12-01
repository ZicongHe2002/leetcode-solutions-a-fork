#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <vector>

#include "../../cpp/p0169_majority_element.cpp"

bool frequencyOracle(const std::vector<int>& nums, int& answer) {
    std::map<int, int> counts;
    for (int value : nums) ++counts[value];
    for (const auto& entry : counts)
        if (entry.second > static_cast<int>(nums.size()) / 2) { answer = entry.first; return true; }
    return false;
}

void check(Solution& solution, std::vector<int> nums, int expected) {
    int counted = 0;
    assert(frequencyOracle(nums, counted) && counted == expected);
    const auto original = nums;
    assert(solution.majorityElement(nums) == expected);
    assert(nums == original);
}

int main() {
    Solution solution;
    check(solution, {3,2,3}, 3);
    check(solution, {2,2,1,1,1,2,2}, 2);
    check(solution, {1}, 1);
    check(solution, {0,0,1}, 0);
    check(solution, {-1,-1,2}, -1);
    check(solution, {-1000000000,1000000000,-1000000000}, -1000000000);
    check(solution, {1000000000,1000000000,-1000000000}, 1000000000);
    check(solution, {2,1,2,1,2}, 2);
    const int values[] = {-1000000000,-1,0,1,1000000000};
    int cases = 0, combinations = 5;
    for (int n = 1; n <= 8; ++n, combinations *= 5) {
        for (int code = 0; code < combinations; ++code) {
            int encoded = code;
            std::vector<int> nums(n);
            for (int& value : nums) { value = values[encoded % 5]; encoded /= 5; }
            int expected = 0;
            if (!frequencyOracle(nums, expected)) continue;
            check(solution, nums, expected);
            ++cases;
        }
    }
    assert(cases == 35740);
    check(solution, std::vector<int>(50000, 0), 0);
    std::vector<int> nearHalf(25001, 1000000000);
    for (int i = 1; i <= 24999; ++i) nearHalf.push_back(-i);
    assert(nearHalf.size() == 50000);
    check(solution, nearHalf, 1000000000);
    std::reverse(nearHalf.begin(), nearHalf.end());
    check(solution, nearHalf, 1000000000);
    std::mt19937 rng(169);
    std::shuffle(nearHalf.begin(), nearHalf.end(), rng);
    check(solution, nearHalf, 1000000000);
    std::cout << "35740 exhaustive strict-majority arrays, 8 literals and 4 length-50000 cases passed; input unchanged\n";
}
