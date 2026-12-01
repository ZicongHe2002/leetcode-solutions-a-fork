#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <random>
#include <vector>

#include "../../cpp/p0137_single_number_ii.cpp"

int frequencyOracle(const std::vector<int>& nums) {
    std::map<int, int> counts;
    for (int value : nums) ++counts[value];
    int answer = 0, singles = 0;
    for (const auto& entry : counts) {
        assert(entry.second == 1 || entry.second == 3);
        if (entry.second == 1) { answer = entry.first; ++singles; }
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
    const int low = std::numeric_limits<std::int32_t>::min();
    const int high = std::numeric_limits<std::int32_t>::max();
    Solution solution;
    check(solution, {2,2,3,2}, 3);
    check(solution, {0,1,0,1,0,1,99}, 99);
    check(solution, {low}, low);
    check(solution, {high}, high);
    check(solution, {0}, 0);
    check(solution, {-1,-1,-1,0}, 0);
    check(solution, {low,low,low,high}, high);
    check(solution, {high,high,high,low}, low);
    check(solution, {-7,4,4,4}, -7);

    const int values[] = {low,-1,0,1,high};
    int cases = 0;
    for (int single = 0; single < 5; ++single) {
        for (int mask = 0; mask < 32; ++mask) {
            if (mask & (1 << single)) continue;
            int triples = 0;
            for (int i = 0; i < 5; ++i) if (mask & (1 << i)) ++triples;
            if (triples > 3) continue;
            std::vector<int> nums{values[single]};
            for (int i = 0; i < 5; ++i)
                if (mask & (1 << i)) nums.insert(nums.end(), 3, values[i]);
            std::sort(nums.begin(), nums.end());
            do { check(solution, nums, values[single]); ++cases; }
            while (std::next_permutation(nums.begin(), nums.end()));
        }
    }
    assert(cases == 340285);
    std::vector<int> large;
    for (int value = 1; value <= 9999; ++value) large.insert(large.end(), 3, value);
    large.push_back(low);
    assert(large.size() == 29998);
    check(solution, large, low);
    std::reverse(large.begin(), large.end());
    check(solution, large, low);
    std::mt19937 rng(137);
    std::shuffle(large.begin(), large.end(), rng);
    check(solution, large, low);
    std::cout << "340285 exhaustive valid permutations, 9 literals and 3 length-29998 orderings passed; input unchanged\n";
}
