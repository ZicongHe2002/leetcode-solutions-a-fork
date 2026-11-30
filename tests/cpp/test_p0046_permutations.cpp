#include "../../cpp/p0046_permutations.cpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

using Permutations = std::vector<std::vector<int>>;

Permutations lexicalOracle(std::vector<int> nums) {
    std::sort(nums.begin(), nums.end());
    Permutations result;
    do {
        result.push_back(nums);
    } while (std::next_permutation(nums.begin(), nums.end()));
    return result;
}

void check(Solution& solution, std::vector<int> nums, Permutations expected) {
    const auto before = nums;
    auto actual = solution.permute(nums);
    assert(nums == before);
    // Sorting entries inside a permutation would erase the order being tested.
    std::sort(actual.begin(), actual.end());
    std::sort(expected.begin(), expected.end());
    assert(std::adjacent_find(actual.begin(), actual.end()) == actual.end());
    assert(actual == expected);
}

int main() {
    Solution solution;
    check(solution, {0}, {{0}});
    check(solution, {-10, 10}, {{-10, 10}, {10, -10}});
    check(solution, {2, 0, -1},
          {{2, 0, -1}, {2, -1, 0}, {0, 2, -1},
           {0, -1, 2}, {-1, 2, 0}, {-1, 0, 2}});

    const std::vector<int> values{-10, -4, 0, 1, 7, 10};
    const std::size_t factorial[] = {1, 1, 2, 6, 24, 120, 720};
    int cases = 0;
    for (unsigned mask = 1; mask < (1u << values.size()); ++mask) {
        std::vector<int> nums;
        for (std::size_t i = 0; i < values.size(); ++i) {
            if (mask & (1u << i)) nums.push_back(values[i]);
        }
        const auto expected = lexicalOracle(nums);
        assert(expected.size() == factorial[nums.size()]);
        do {
            check(solution, nums, expected);
            ++cases;
        } while (std::next_permutation(nums.begin(), nums.end()));
    }
    assert(cases == 1956);
    check(solution, {8}, {{8}});
    std::cout << "1956 lexicographic-oracle inputs and 4 literal cases passed; maximum length, input preservation and reused instance checked\n";
}
