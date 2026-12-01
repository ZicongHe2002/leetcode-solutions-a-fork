#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

#include "../../cpp/p0674_longest_continuous_increasing_subsequence.cpp"

int subarraysOracle(const std::vector<int>& nums) {
    int best = 0;
    for (int left = 0; left < static_cast<int>(nums.size()); ++left) {
        for (int right = left; right < static_cast<int>(nums.size()); ++right) {
            bool increasing = true;
            for (int i = left + 1; i <= right; ++i) {
                if (nums[i - 1] >= nums[i]) increasing = false;
            }
            if (increasing) best = std::max(best, right - left + 1);
        }
    }
    return best;
}

int main() {
    Solution solution;
    const auto expect = [&](std::vector<int> nums, int expected) {
        const auto original = nums;
        assert(solution.findLengthOfLCIS(nums) == expected);
        assert(nums == original);
    };
    expect({1, 3, 5, 4, 7}, 3);
    expect({2, 2, 2}, 1);
    expect({1}, 1);
    expect({-1000000000, 0, 1000000000}, 3);
    expect({5, 4, 3}, 1);
    expect({1, 2, 0, 1, 2, 3}, 4);
    expect({1, 2, 2, 3}, 2);
    expect({1, 100, 2, 3, 4}, 3);
    const int values[] = {-1000000000, 0, 1000000000};
    int cases = 0;
    int combinations = 1;
    for (int size = 1; size <= 8; ++size) {
        combinations *= 3;
        for (int code = 0; code < combinations; ++code) {
            int remaining = code;
            std::vector<int> nums(size);
            for (int& value : nums) {
                value = values[remaining % 3];
                remaining /= 3;
            }
            expect(nums, subarraysOracle(nums));
            ++cases;
        }
    }
    assert(cases == 9840);
    std::vector<int> large(10000);
    std::iota(large.begin(), large.end(), -5000);
    expect(large, 10000);
    std::reverse(large.begin(), large.end());
    expect(large, 1);
    std::fill(large.begin(), large.end(), 1000000000);
    expect(large, 1);
    for (int i = 0; i < 10000; ++i) large[i] = i % 2;
    expect(large, 2);
    std::cout << "8 literal, " << cases << " subarray-oracle and 4 maximum-length cases passed\n";
}
