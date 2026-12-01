#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>

#include "../../cpp/p0162_find_peak_element.cpp"

std::vector<int> allPeaks(const std::vector<int>& nums) {
    std::vector<int> peaks;
    for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
        const bool higherThanLeft = i == 0 || nums[i] > nums[i - 1];
        const bool higherThanRight = i + 1 == static_cast<int>(nums.size()) || nums[i] > nums[i + 1];
        if (higherThanLeft && higherThanRight) peaks.push_back(i);
    }
    return peaks;
}

void check(Solution& solution, std::vector<int> nums, const std::vector<int>& expected) {
    assert(std::adjacent_find(nums.begin(), nums.end()) == nums.end());
    assert(!expected.empty() && allPeaks(nums) == expected);
    const auto original = nums;
    const int actual = solution.findPeakElement(nums);
    assert(std::find(expected.begin(), expected.end(), actual) != expected.end());
    assert(nums == original);
}

int main() {
    Solution solution;
    const int low = std::numeric_limits<std::int32_t>::min();
    const int high = std::numeric_limits<std::int32_t>::max();
    check(solution, {1,2,3,1}, {2});
    check(solution, {1,2,1,3,5,6,4}, {1,5});
    check(solution, {1}, {0});
    check(solution, {1,2}, {1});
    check(solution, {2,1}, {0});
    check(solution, {2,1,2}, {0,2});
    check(solution, {low,high}, {1});
    check(solution, {high,low,0}, {0,2});
    const int values[] = {-2,-1,0,1,2};
    int cases = 0, combinations = 5;
    for (int n = 1; n <= 8; ++n, combinations *= 5) {
        for (int code = 0; code < combinations; ++code) {
            int encoded = code;
            std::vector<int> nums(n);
            for (int& value : nums) { value = values[encoded % 5]; encoded /= 5; }
            if (std::adjacent_find(nums.begin(), nums.end()) != nums.end()) continue;
            check(solution, nums, allPeaks(nums));
            ++cases;
        }
    }
    assert(cases == 109225);
    std::vector<int> rising, falling, alternating;
    for (int i = 0; i < 1000; ++i) {
        rising.push_back(i - 500);
        falling.push_back(500 - i);
        alternating.push_back(i % 2 ? high : low);
    }
    check(solution, rising, {999});
    check(solution, falling, {0});
    check(solution, alternating, allPeaks(alternating));
    std::cout << "109225 exhaustive adjacent-distinct arrays, 8 literals and 3 length-1000 cases passed; input unchanged\n";
}
