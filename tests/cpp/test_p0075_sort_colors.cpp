#include "../../cpp/p0075_sort_colors.cpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

void checkExpected(Solution& solution, std::vector<int> values,
                   const std::vector<int>& expected) {
    const auto size = values.size(), capacity = values.capacity();
    const auto* allocation = values.data();
    solution.sortColors(values);
    assert(values == expected);
    assert(values.size() == size && values.capacity() == capacity);
    assert(values.data() == allocation);
}

void check(Solution& solution, const std::vector<int>& values) {
    auto expected = values;
    std::sort(expected.begin(), expected.end()); // Oracle only; not used by solution.
    checkExpected(solution, values, expected);
}

int main() {
    Solution solution;
    checkExpected(solution, {0}, {0});
    checkExpected(solution, {1}, {1});
    checkExpected(solution, {2}, {2});
    checkExpected(solution, {2, 0}, {0, 2});
    checkExpected(solution, {2, 0, 1}, {0, 1, 2});
    checkExpected(solution, {1, 0, 2, 0, 1}, {0, 0, 1, 1, 2});
    checkExpected(solution, {2, 2, 0, 1, 0}, {0, 0, 1, 2, 2});
    int count = 0, combinations = 1;
    for (int length = 1; length <= 9; ++length) {
        combinations *= 3;
        for (int code = 0; code < combinations; ++code) {
            int encoded = code;
            std::vector<int> values(length);
            for (int& value : values) {
                value = encoded % 3;
                encoded /= 3;
            }
            check(solution, values);
            ++count;
        }
    }
    assert(count == 29523);
    for (int color = 0; color < 3; ++color) check(solution, std::vector<int>(300, color));
    std::vector<int> descending(300), alternating(300);
    for (int i = 0; i < 300; ++i) {
        descending[i] = 2 - i / 100;
        alternating[i] = i % 3;
    }
    check(solution, descending);
    check(solution, alternating);
    std::mt19937 generator(75);
    std::uniform_int_distribution<int> color(0, 2);
    for (int caseId = 0; caseId < 1000; ++caseId) {
        std::vector<int> values(300);
        for (int& value : values) value = color(generator);
        check(solution, values);
    }
    std::cout << "29523 exhaustive arrays, 7 literals, 5 length-300 structures and 1000 seeded arrays passed in place\n";
}
