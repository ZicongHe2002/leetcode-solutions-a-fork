#include "../../cpp/p0090_subsets_ii.cpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <set>
#include <vector>

using Sets = std::vector<std::vector<int>>;

Sets canonical(Sets subsets) {
    for (auto& subset : subsets) std::sort(subset.begin(), subset.end());
    std::sort(subsets.begin(), subsets.end());
    return subsets;
}

// All positional choices followed by value-multiset deduplication.
Sets maskOracle(const std::vector<int>& nums) {
    std::set<std::vector<int>> unique;
    for (unsigned mask = 0; mask < (1u << nums.size()); ++mask) {
        std::vector<int> subset;
        for (std::size_t i = 0; i < nums.size(); ++i) {
            if (mask & (1u << i)) subset.push_back(nums[i]);
        }
        std::sort(subset.begin(), subset.end());
        unique.insert(subset);
    }
    return Sets(unique.begin(), unique.end());
}

void check(Solution& solution, std::vector<int> nums, Sets expected) {
    const auto before = nums;
    const auto actual = canonical(solution.subsetsWithDup(nums));
    assert(nums == before);
    // Do not deduplicate actual: emitting equal results is a real defect.
    assert(std::adjacent_find(actual.begin(), actual.end()) == actual.end());
    assert(actual == canonical(expected));
}

int main() {
    Solution solution;
    check(solution, {0}, {{}, {0}});
    check(solution, {2, 2}, {{}, {2}, {2, 2}});
    check(solution, {-1, -1, -1}, {{}, {-1}, {-1, -1}, {-1, -1, -1}});
    check(solution, {3, -2, 3}, {{}, {-2}, {3}, {3, 3}, {-2, 3}, {-2, 3, 3}});
    check(solution, {10, -10}, {{}, {-10}, {10}, {-10, 10}});

    const int alphabet[] = {-2, 0, 3};
    int cases = 0;
    int combinations = 1;
    for (int n = 1; n <= 7; ++n) {
        combinations *= 3;
        for (int code = 0; code < combinations; ++code) {
            std::vector<int> nums(n);
            int digits = code;
            for (int& value : nums) {
                value = alphabet[digits % 3];
                digits /= 3;
            }
            check(solution, nums, maskOracle(nums));
            ++cases;
        }
    }
    assert(cases == 3279);
    std::vector<int> equal(10, 10);
    auto expected = maskOracle(equal);
    assert(expected.size() == 11);
    check(solution, equal, expected);
    const std::vector<int> mixed{10, -10, 10, -10, 10, -10, 10, -10, 10, -10};
    expected = maskOracle(mixed);
    assert(expected.size() == 36);
    check(solution, mixed, expected);
    const std::vector<int> distinct{10, -10, 8, -8, 6, -6, 4, -4, 2, -2};
    expected = maskOracle(distinct);
    assert(expected.size() == 1024);
    check(solution, distinct, expected);
    check(solution, {4}, {{}, {4}});
    std::cout << "3279 mask-oracle inputs, 6 literal and 3 maximum-length cases passed; duplicates, input preservation and repeated calls checked\n";
}
