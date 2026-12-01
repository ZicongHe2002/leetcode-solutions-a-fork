#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>

#include "../../cpp/p0152_maximum_product_subarray.cpp"

int intervalOracle(const std::vector<int>& nums) {
    std::int64_t best = nums.front();
    for (std::size_t left = 0; left < nums.size(); ++left) {
        std::int64_t product = 1;
        for (std::size_t right = left; right < nums.size(); ++right) {
            product *= nums[right];
            assert(product >= std::numeric_limits<std::int32_t>::min());
            assert(product <= std::numeric_limits<std::int32_t>::max());
            best = std::max(best, product);
        }
    }
    return static_cast<int>(best);
}

void check(Solution& solution, std::vector<int> nums, int expected) {
    const auto original = nums;
    assert(solution.maxProduct(nums) == expected);
    assert(nums == original);
}

int main() {
    Solution solution;
    check(solution, {2,3,-2,4}, 6);
    check(solution, {-2,0,-1}, 0);
    check(solution, {-2,3,-4}, 24);
    check(solution, {-2}, -2);
    check(solution, {0}, 0);
    check(solution, {-1,-1,-1}, 1);
    check(solution, {0,2}, 2);
    check(solution, {-2,-3,7}, 42);
    check(solution, {-2,0,-3,0,-4}, 0);
    const int alphabet[] = {-2,-1,0,1,2};
    int cases = 0, combinations = 5;
    for (int n = 1; n <= 8; ++n, combinations *= 5) {
        for (int code = 0; code < combinations; ++code) {
            int encoded = code;
            std::vector<int> nums(n);
            for (int& value : nums) { value = alphabet[encoded % 5]; encoded /= 5; }
            check(solution, nums, intervalOracle(nums));
            ++cases;
        }
    }
    assert(cases == 488280);
    std::vector<int> positiveBoundary(30, 2), negativeBoundary(31, 2);
    negativeBoundary[0] = -2;
    assert(intervalOracle(positiveBoundary) == 1073741824);
    assert(intervalOracle(negativeBoundary) == 1073741824);
    check(solution, positiveBoundary, 1073741824);
    check(solution, negativeBoundary, 1073741824);
    check(solution, std::vector<int>(20000, 1), 1);
    check(solution, std::vector<int>(20000, 0), 0);
    std::vector<int> alternating, zeroSeparated;
    for (int i = 0; i < 20000; ++i) {
        alternating.push_back(i % 2 ? 1 : -1);
        zeroSeparated.push_back(i % 3 == 2 ? 0 : -10);
    }
    check(solution, alternating, 1);
    check(solution, zeroSeparated, 100);
    std::cout << "488280 exhaustive arrays, 9 literals, 2 product boundaries and 4 length-20000 cases passed; input unchanged\n";
}
