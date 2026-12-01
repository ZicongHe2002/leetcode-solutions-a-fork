#include <algorithm>
#include <cassert>
#include <iostream>
#include <iterator>
#include <set>
#include <vector>

#include "../../cpp/p0349_intersection_of_two_arrays.cpp"

std::vector<int> run(std::vector<int> a, std::vector<int> b) {
    const auto beforeA = a;
    const auto beforeB = b;
    Solution solution;
    auto actual = solution.intersection(a,b);
    assert(a == beforeA && b == beforeB);
    std::sort(actual.begin(),actual.end());
    return actual;
}

void check(const std::vector<int>& a, const std::vector<int>& b) {
    const std::set<int> left(a.begin(),a.end()), right(b.begin(),b.end());
    std::vector<int> expected;
    std::set_intersection(left.begin(),left.end(),right.begin(),right.end(),std::back_inserter(expected));
    // Sorting actual allows any order, but does not hide duplicate output.
    assert(run(a,b) == expected);
}

int main() {
    assert((run({1,2,2,1},{2,2}) == std::vector<int>{2}));
    assert((run({4,9,5},{9,4,9,8,4}) == std::vector<int>{4,9}));
    assert((run({1},{2}) == std::vector<int>{}));
    assert((run({0,0},{0}) == std::vector<int>{0}));
    assert((run({0,1000},{1000,0,1000}) == std::vector<int>{0,1000}));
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
    check(std::vector<int>(1000,0),std::vector<int>(1000,1000));
    std::vector<int> a(1000), b(1000);
    for (int i = 0; i < 1000; ++i) { a[i] = i; b[i] = 1000-i; }
    check(a,b);
    std::cout << "5 literal cases, 14400 exhaustive array pairs and 3 maximum-length cases passed; input preservation checked\n";
}
