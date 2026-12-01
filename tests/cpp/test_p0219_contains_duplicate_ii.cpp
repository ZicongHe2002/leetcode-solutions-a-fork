#include <cassert>
#include <iostream>
#include <numeric>
#include <tuple>
#include <vector>

#include "../../cpp/p0219_contains_duplicate_ii.cpp"

bool pairOracle(const std::vector<int>& nums, int k) {
    for (int i = 0; i < static_cast<int>(nums.size()); ++i)
        for (int j = i + 1; j < static_cast<int>(nums.size()); ++j)
            if (j - i <= k && nums[i] == nums[j]) return true;
    return false;
}

void check(const std::vector<int>& values, int k, bool expected, bool useOracle = true) {
    if (useOracle) assert(pairOracle(values, k) == expected);
    auto input = values;
    Solution solution;
    assert(solution.containsNearbyDuplicate(input, k) == expected);
    assert(input == values);
}

int main() {
    const std::vector<std::tuple<std::vector<int>,int,bool>> fixtures{
        {{1,2,3,1},3,true}, {{1,0,1,1},1,true}, {{1,2,3,1,2,3},2,false},
        {{5,5},0,false}, {{-1000000000,1000000000,-1000000000},2,true}, {{9},100000,false}
    };
    for (const auto& item : fixtures)
        check(std::get<0>(item), std::get<1>(item), std::get<2>(item));
    int combinations = 1;
    int exhaustive = 0;
    for (int length = 1; length <= 7; ++length) {
        combinations *= 3;
        for (int code = 0; code < combinations; ++code) {
            int rest = code;
            std::vector<int> values(length);
            for (int& value : values) { value = rest % 3 - 1; rest /= 3; }
            for (int k = 0; k <= 8; ++k) {
                check(values, k, pairOracle(values,k));
                ++exhaustive;
            }
        }
    }
    assert(exhaustive == 29511);
    std::vector<int> large(100000);
    std::iota(large.begin(), large.end(), 0);
    check(large, 100000, false, false);
    large.back() = 0;
    check(large, 99998, false, false);
    check(large, 99999, true, false);
    std::cout << "6 fixtures, 29511 exhaustive cases and 3 maximum-size cases passed; input preserved\n";
}
