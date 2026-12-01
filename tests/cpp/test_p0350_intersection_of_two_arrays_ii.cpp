#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

#include "../../cpp/p0350_intersection_of_two_arrays_ii.cpp"

std::vector<int> run(std::vector<int> a, std::vector<int> b) {
    const auto beforeA = a;
    const auto beforeB = b;
    Solution solution;
    auto actual = solution.intersect(a,b);
    assert(a == beforeA && b == beforeB);
    std::sort(actual.begin(),actual.end());
    return actual;
}

void check(const std::vector<int>& a, const std::vector<int>& b) {
    // Pair occurrences one by one; no frequency table is used by this oracle.
    std::vector<bool> used(b.size(),false);
    std::vector<int> expected;
    for (int value : a) {
        for (std::size_t j = 0; j < b.size(); ++j) {
            if (!used[j] && b[j] == value) {
                used[j] = true;
                expected.push_back(value);
                break;
            }
        }
    }
    std::sort(expected.begin(),expected.end());
    assert(run(a,b) == expected);
}

int main() {
    assert((run({1,2,2,1},{2,2}) == std::vector<int>{2,2}));
    assert((run({4,9,5},{9,4,9,8,4}) == std::vector<int>{4,9}));
    assert((run({2,2,2},{2}) == std::vector<int>{2}));
    assert((run({2},{2,2,2}) == std::vector<int>{2}));
    assert((run({1},{2}) == std::vector<int>{}));
    assert((run({0,1000,1000},{1000,0,1000,1000}) == std::vector<int>{0,1000,1000}));
    const std::vector<int> alphabet{0,1,1000};
    std::vector<std::vector<int>> inputs;
    int combinations = 1;
    for (int length = 1; length <= 4; ++length) {
        combinations *= 3;
        for (int code = 0; code < combinations; ++code) {
            int digits = code;
            std::vector<int> input(length);
            for (int& value : input) { value = alphabet[digits%3]; digits /= 3; }
            inputs.push_back(input);
        }
    }
    assert(inputs.size() == 120);
    for (const auto& a : inputs) for (const auto& b : inputs) check(a,b);
    check(std::vector<int>(1000,1000),std::vector<int>(1000,1000));
    check(std::vector<int>(1000,1000),{1000});
    check(std::vector<int>(1000,0),std::vector<int>(1000,1000));
    std::vector<int> a(1000), b(1000);
    for (int i = 0; i < 1000; ++i) { a[i] = i%10; b[i] = (i+5)%15; }
    check(a,b);
    std::cout << "6 literal cases, 14400 exhaustive array pairs and 4 size-boundary cases passed; multiplicity and inputs checked\n";
}
