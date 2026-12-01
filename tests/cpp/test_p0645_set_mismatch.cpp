#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

#include "../../cpp/p0645_set_mismatch.cpp"

int main() {
    Solution solution;
    const auto expect = [&](std::vector<int> nums, int duplicate, int missing) {
        const auto original = nums;
        const std::vector<int> expected{duplicate, missing};
        assert(solution.findErrorNums(nums) == expected);
        assert(nums == original);
    };
    expect({1, 2, 2, 4}, 2, 3);
    expect({1, 1}, 1, 2);
    expect({2, 2}, 2, 1);
    expect({3, 2, 3, 4, 6, 5}, 3, 1);
    expect({1, 2, 3, 4, 4}, 4, 5);
    int cases = 0;
    for (int size = 2; size <= 7; ++size) {
        for (int missing = 1; missing <= size; ++missing) {
            for (int duplicate = 1; duplicate <= size; ++duplicate) {
                if (missing == duplicate) continue;
                std::vector<int> nums(size);
                std::iota(nums.begin(), nums.end(), 1);
                nums[missing - 1] = duplicate;
                std::sort(nums.begin(), nums.end());
                do {
                    expect(nums, duplicate, missing);
                    ++cases;
                } while (std::next_permutation(nums.begin(), nums.end()));
            }
        }
    }
    assert(cases == 118004);
    std::vector<int> large(10000);
    std::iota(large.begin(), large.end(), 1);
    large.front() = 2;
    std::reverse(large.begin(), large.end());
    expect(large, 2, 1);
    std::iota(large.begin(), large.end(), 1);
    large.back() = 9999;
    expect(large, 9999, 10000);
    std::cout << "5 literal, " << cases << " known-answer permutations and 2 maximum-length cases passed\n";
}
