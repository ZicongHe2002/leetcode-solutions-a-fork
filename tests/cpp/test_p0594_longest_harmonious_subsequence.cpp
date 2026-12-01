#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <vector>

#include "../../cpp/p0594_longest_harmonious_subsequence.cpp"

int subsetOracle(const std::vector<int>& nums) {
    const int n = static_cast<int>(nums.size());
    int best = 0;
    for (int mask = 1; mask < (1 << n); ++mask) {
        int low = std::numeric_limits<int>::max();
        int high = std::numeric_limits<int>::min();
        int length = 0;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                low = std::min(low, nums[i]);
                high = std::max(high, nums[i]);
                ++length;
            }
        }
        if (static_cast<long long>(high) - low == 1) best = std::max(best, length);
    }
    return best;
}

int main() {
    Solution solution;
    const auto expect = [&](std::vector<int> nums, int expected) {
        const auto original = nums;
        assert(solution.findLHS(nums) == expected);
        assert(nums == original);
    };
    expect({1, 3, 2, 2, 5, 2, 3, 7}, 5);
    expect({1, 2, 3, 4}, 2);
    expect({1, 1, 1, 1}, 0);
    expect({0}, 0);
    expect({-2, -1, -1, 0}, 3);
    expect({-1000000000, -999999999, 1000000000}, 2);
    expect({-1000000000, 1000000000}, 0);
    expect({1, 10, 2, 10, 1, 2}, 4);
    int cases = 0;
    const int values[] = {-1, 0, 1, 3};
    for (int n = 1; n <= 6; ++n) {
        const int combinations = 1 << (2 * n);
        for (int code = 0; code < combinations; ++code) {
            int remaining = code;
            std::vector<int> nums(n);
            for (int& value : nums) {
                value = values[remaining % 4];
                remaining /= 4;
            }
            expect(nums, subsetOracle(nums));
            ++cases;
        }
    }
    assert(cases == 5460);
    std::vector<int> large(20000, 1000000000);
    expect(large, 0);
    large.back() = 999999999;
    expect(large, 20000);
    for (int i = 0; i < 20000; ++i) large[i] = i;
    expect(large, 2);
    for (int i = 0; i < 20000; ++i) large[i] = (i % 2 ? 1000000000 : -1000000000);
    expect(large, 0);
    std::cout << "8 literal, " << cases << " subset-oracle and 4 maximum-length cases passed\n";
}
