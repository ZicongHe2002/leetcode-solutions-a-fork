#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <vector>

#include "../../cpp/p0643_maximum_average_subarray_i.cpp"

double windowsOracle(const std::vector<int>& nums, int k) {
    long long best = std::numeric_limits<long long>::lowest();
    for (int left = 0; left + k <= static_cast<int>(nums.size()); ++left) {
        long long sum = 0;
        for (int i = left; i < left + k; ++i) sum += nums[i];
        best = std::max(best, sum);
    }
    return static_cast<double>(best) / k;
}

int main() {
    Solution solution;
    const auto expect = [&](std::vector<int> nums, int k, double expected) {
        const auto original = nums;
        assert(std::abs(solution.findMaxAverage(nums, k) - expected) < 1e-9);
        assert(nums == original);
    };
    expect({1, 12, -5, -6, 50, 3}, 4, 12.75);
    expect({5}, 1, 5.0);
    expect({-8, -3, -5}, 2, -4.0);
    expect({0, 1}, 2, 0.5);
    expect({-100, -100, 1, 2}, 2, 1.5);
    expect({-5, 7, 1}, 1, 7.0);
    const int values[] = {-3, 0, 4};
    int cases = 0;
    int combinations = 1;
    for (int size = 1; size <= 7; ++size) {
        combinations *= 3;
        for (int code = 0; code < combinations; ++code) {
            int remaining = code;
            std::vector<int> nums(size);
            for (int& value : nums) {
                value = values[remaining % 3];
                remaining /= 3;
            }
            for (int k = 1; k <= size; ++k) {
                expect(nums, k, windowsOracle(nums, k));
                ++cases;
            }
        }
    }
    assert(cases == 21324);
    std::vector<int> large(100000, 10000);
    expect(large, 100000, 10000.0);
    std::fill(large.begin(), large.end(), -10000);
    expect(large, 100000, -10000.0);
    for (int i = 0; i < 100000; ++i) large[i] = (i % 2 ? -10000 : 10000);
    expect(large, 99999, 10000.0 / 99999);
    expect(large, 100000, 0.0);
    std::cout << "6 literal, " << cases << " direct-window oracle and 4 maximum-length cases passed\n";
}
