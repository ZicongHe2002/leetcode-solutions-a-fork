#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

#include "../../cpp/p0268_missing_number.cpp"

int presenceOracle(const std::vector<int>& values) {
    std::vector<bool> present(values.size()+1);
    for (int value : values) {
        assert(value >= 0 && value < static_cast<int>(present.size()) && !present[value]);
        present[value] = true;
    }
    for (int value = 0; value < static_cast<int>(present.size()); ++value)
        if (!present[value]) return value;
    assert(false);
    return -1;
}

void check(const std::vector<int>& values, int expected) {
    assert(presenceOracle(values) == expected);
    auto input = values;
    Solution solution;
    assert(solution.missingNumber(input) == expected);
    assert(input == values);
}

int main() {
    check({3,0,1},2);
    check({0,1},2);
    check({9,6,4,2,3,5,7,0,1},8);
    check({0},1);
    check({1},0);
    int exhaustive = 0;
    for (int n = 1; n <= 7; ++n) for (int missing = 0; missing <= n; ++missing) {
        std::vector<int> values;
        for (int value = 0; value <= n; ++value) if (value != missing) values.push_back(value);
        do { check(values,missing); ++exhaustive; } while (std::next_permutation(values.begin(),values.end()));
    }
    assert(exhaustive == 46232);
    std::mt19937 rng(268);
    for (int missing : {0,5000,10000}) {
        std::vector<int> values;
        for (int value = 0; value <= 10000; ++value) if (value != missing) values.push_back(value);
        std::shuffle(values.begin(),values.end(),rng);
        check(values,missing);
    }
    std::cout << "5 literals, 46232 exhaustive missing-position/permutation cases and 3 shuffled maximum-size cases passed\n";
}
