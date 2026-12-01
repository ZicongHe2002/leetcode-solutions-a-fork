#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <vector>

#include "../../cpp/p0628_maximum_product_of_three_numbers.cpp"

int triplesOracle(const std::vector<int>& nums) {
    long long best = std::numeric_limits<long long>::lowest();
    for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
        for (int j = i + 1; j < static_cast<int>(nums.size()); ++j) {
            for (int k = j + 1; k < static_cast<int>(nums.size()); ++k) {
                best = std::max(best, 1LL * nums[i] * nums[j] * nums[k]);
            }
        }
    }
    return static_cast<int>(best);
}

int main() {
    Solution solution;
    const auto expect = [&](std::vector<int> nums, int expected) {
        const auto original = nums;
        assert(solution.maximumProduct(nums) == expected);
        assert(nums == original);
    };
    expect({1, 2, -3}, -6);
    expect({1, 2, 3, 4}, 24);
    expect({-1, -2, -3}, -6);
    expect({-10, -10, 1, 3, 2}, 300);
    expect({-5, -4, -3, -2}, -24);
    expect({-5, 0, 1, 2}, 0);
    expect({2, 2, 2, 2}, 8);
    expect({-1000, -1000, 1000}, 1000000000);
    const int values[] = {-3, -1, 0, 2, 4};
    int cases = 0;
    int combinations = 25;
    for (int size = 3; size <= 6; ++size) {
        combinations *= 5;
        for (int code = 0; code < combinations; ++code) {
            int remaining = code;
            std::vector<int> nums(size);
            for (int& value : nums) {
                value = values[remaining % 5];
                remaining /= 5;
            }
            expect(nums, triplesOracle(nums));
            ++cases;
        }
    }
    assert(cases == 19500);
    std::vector<int> large(10000, -1000);
    expect(large, -1000000000);
    std::fill(large.begin(), large.end(), 1000);
    expect(large, 1000000000);
    std::fill(large.begin(), large.end(), 0);
    expect(large, 0);
    large.front() = -1000;
    large[5000] = -999;
    large.back() = 1000;
    expect(large, 999000000);
    std::cout << "8 literal, " << cases << " triple-oracle and 4 maximum-length cases passed\n";
}
