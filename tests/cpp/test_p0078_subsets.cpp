#include "../../cpp/p0078_subsets.cpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

using Sets = std::vector<std::vector<int>>;

Sets canonical(Sets sets) {
    for (auto& set : sets) std::sort(set.begin(), set.end());
    std::sort(sets.begin(), sets.end());
    return sets;
}

// Independent enumeration: each mask specifies membership directly.
Sets maskOracle(const std::vector<int>& nums) {
    Sets expected;
    for (unsigned mask = 0; mask < (1u << nums.size()); ++mask) {
        std::vector<int> selected;
        for (std::size_t i = 0; i < nums.size(); ++i) {
            if (mask & (1u << i)) selected.push_back(nums[i]);
        }
        expected.push_back(selected);
    }
    return canonical(expected);
}

void check(Solution& solution, std::vector<int> nums, Sets expected) {
    const auto before = nums;
    const auto actual = canonical(solution.subsets(nums));
    assert(nums == before);
    assert(std::adjacent_find(actual.begin(), actual.end()) == actual.end());
    assert(actual == canonical(expected));
}

int main() {
    Solution solution;
    // Detect omission of the empty subset and singleton.
    check(solution, {0}, {{}, {0}});
    check(solution, {-10, 10}, {{}, {-10}, {10}, {-10, 10}});
    check(solution, {3, -1, 0},
          {{}, {3}, {-1}, {0}, {3, -1}, {3, 0}, {-1, 0}, {3, -1, 0}});

    const std::vector<int> alphabet{-10, -3, 0, 4, 10};
    // Permutations of every nonempty selection, not only sorted inputs.
    int cases = 0;
    for (unsigned chosen = 1; chosen < (1u << alphabet.size()); ++chosen) {
        std::vector<int> nums;
        for (std::size_t i = 0; i < alphabet.size(); ++i) {
            if (chosen & (1u << i)) nums.push_back(alphabet[i]);
        }
        do {
            check(solution, nums, maskOracle(nums));
            ++cases;
        } while (std::next_permutation(nums.begin(), nums.end()));
    }
    assert(cases == 325);

    std::vector<int> maximum{-10, -8, -6, -4, -2, 0, 2, 4, 6, 10};
    const auto expected = maskOracle(maximum);
    assert(expected.size() == 1024);
    check(solution, maximum, expected);
    std::reverse(maximum.begin(), maximum.end());
    check(solution, maximum, expected);
    // A later singleton on the same object must not retain earlier results.
    check(solution, {7}, {{}, {7}});
    std::cout << "325 mask-oracle cases, 4 literal cases and 2 maximum-length cases passed; input and repeated calls checked\n";
}
