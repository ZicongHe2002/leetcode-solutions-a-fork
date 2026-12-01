#include "../../cpp/p0047_permutations_ii.cpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// Lexicographic successor enumeration is independent of recursive index choices.
std::vector<std::vector<int>> oracle(std::vector<int> values) {
    std::sort(values.begin(), values.end());
    std::vector<std::vector<int>> expected;
    do {
        expected.push_back(values);
    } while (std::next_permutation(values.begin(), values.end()));
    return expected;
}

void checkExpected(Solution& solution, std::vector<int> values,
                   const std::vector<std::vector<int>>& expected) {
    const auto before = values;
    auto actual = solution.permuteUnique(values);
    assert(values == before);
    std::sort(actual.begin(), actual.end());
    assert(std::adjacent_find(actual.begin(), actual.end()) == actual.end());
    assert(actual == expected);
}

void check(Solution& solution, const std::vector<int>& values) {
    checkExpected(solution, values, oracle(values));
}

int main() {
    Solution solution;
    checkExpected(solution, {2}, {{2}});
    checkExpected(solution, {2, 2}, {{2, 2}});
    checkExpected(solution, {2, 1, 1}, {{1, 1, 2}, {1, 2, 1}, {2, 1, 1}});
    checkExpected(solution, {0, -1}, {{-1, 0}, {0, -1}});
    checkExpected(solution, {-10, -10, 10},
                  {{-10, -10, 10}, {-10, 10, -10}, {10, -10, -10}});
    int cases = 0, combinations = 1;
    for (int length = 1; length <= 6; ++length) {
        combinations *= 3;
        for (int code = 0; code < combinations; ++code) {
            int encoded = code;
            std::vector<int> values(length);
            for (int& value : values) {
                value = encoded % 3 - 1;
                encoded /= 3;
            }
            check(solution, values);
            ++cases;
        }
    }
    assert(cases == 1092);
    check(solution, std::vector<int>(8, 10));
    const std::vector<int> distinct{3, 2, 1, 0, -1, -2, -3, -4};
    assert(oracle(distinct).size() == 40320);
    check(solution, distinct);
    check(solution, {1, 0, 1, 0, 1, 0, 1, 0});
    check(solution, {-10, 0, 10, 2, -10, 0, 10, 2});
    std::cout << "1092 ternary arrays, 5 literals and 4 length-8 cases passed; no duplicate output or input mutation\n";
}
