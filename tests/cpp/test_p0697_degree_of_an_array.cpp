#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <vector>

#include "../../cpp/p0697_degree_of_an_array.cpp"

int degree(const std::vector<int>& nums, int left, int right) {
    std::map<int, int> counts;
    int result = 0;
    for (int i = left; i <= right; ++i) result = std::max(result, ++counts[nums[i]]);
    return result;
}

int subarrayOracle(const std::vector<int>& nums) {
    const int size = static_cast<int>(nums.size());
    const int target = degree(nums, 0, size - 1);
    int best = size;
    for (int left = 0; left < size; ++left) {
        for (int right = left; right < size; ++right) {
            if (degree(nums, left, right) == target) best = std::min(best, right - left + 1);
        }
    }
    return best;
}

int main() {
    Solution solution;
    const auto expect = [&](std::vector<int> nums, int expected) {
        const auto original = nums;
        assert(solution.findShortestSubArray(nums) == expected);
        assert(nums == original);
    };
    expect({1, 2, 2, 3, 1}, 2);
    expect({1, 2, 2, 3, 1, 4, 2}, 6);
    expect({1}, 1);
    expect({7, 7, 7}, 3);
    expect({1, 2, 3}, 1);
    expect({1, 2, 1, 3, 2}, 3);
    expect({2, 1, 1, 2, 1, 3, 3, 3}, 3);
    expect({0, 49999, 0}, 3);
    const int values[] = {0, 1, 49999};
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
            expect(nums, subarrayOracle(nums));
            ++cases;
        }
    }
    assert(cases == 9840);
    std::vector<int> large(50000, 49999);
    expect(large, 50000);
    std::iota(large.begin(), large.end(), 0);
    expect(large, 1);
    large.back() = 0;
    expect(large, 50000);
    for (int i = 0; i < 50000; ++i) large[i] = i % 2;
    expect(large, 49999);
    std::cout << "8 literal, " << cases << " subarray-degree oracle and 4 maximum-length cases passed\n";
}
