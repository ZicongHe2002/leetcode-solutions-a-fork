#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <vector>

#include "../../cpp/p0136_single_number.cpp"

int frequencyOracle(const std::vector<int>& nums) {
    std::map<int, int> counts;
    for (int value : nums) ++counts[value];
    int singles = 0, answer = 0;
    for (const auto& entry : counts) {
        assert(entry.second == 1 || entry.second == 2);
        if (entry.second == 1) { ++singles; answer = entry.first; }
    }
    assert(singles == 1);
    return answer;
}

void check(Solution& solution, std::vector<int> nums, int expected) {
    assert(frequencyOracle(nums) == expected);
    const auto original = nums;
    assert(solution.singleNumber(nums) == expected);
    assert(nums == original);
}

int main() {
    Solution solution;
    check(solution, {2,2,1}, 1);
    check(solution, {4,1,2,1,2}, 4);
    check(solution, {1}, 1);
    check(solution, {-30000}, -30000);
    check(solution, {0,-1,-1}, 0);
    check(solution, {-30000,30000,30000}, -30000);
    check(solution, {30000,-30000,-30000}, 30000);

    const int values[] = {-30000,-1,0,1,30000};
    int cases = 0;
    for (int single = 0; single < 5; ++single) {
        for (int mask = 0; mask < 32; ++mask) {
            if (mask & (1 << single)) continue;
            std::vector<int> nums{values[single]};
            for (int i = 0; i < 5; ++i)
                if (mask & (1 << i)) { nums.push_back(values[i]); nums.push_back(values[i]); }
            std::sort(nums.begin(), nums.end());
            do { check(solution, nums, values[single]); ++cases; }
            while (std::next_permutation(nums.begin(), nums.end()));
        }
    }
    assert(cases == 126965);
    std::vector<int> large;
    for (int value = -14999; value < 0; ++value) {
        large.push_back(value); large.push_back(value);
    }
    large.push_back(30000);
    assert(large.size() == 29999);
    check(solution, large, 30000);
    std::reverse(large.begin(), large.end());
    check(solution, large, 30000);
    std::mt19937 rng(136);
    std::shuffle(large.begin(), large.end(), rng);
    check(solution, large, 30000);
    std::cout << "126965 exhaustive valid permutations, 7 literals and 3 length-29999 orderings passed; input unchanged\n";
}
