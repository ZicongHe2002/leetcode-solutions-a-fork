#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <vector>

#include "../../cpp/p0414_third_maximum_number.cpp"

int sortedOracle(std::vector<int> values) {
    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());
    return values.size() >= 3 ? values[values.size() - 3] : values.back();
}

int main() {
    Solution solution;
    const auto expect = [&](std::vector<int> values, int expected) {
        assert(solution.thirdMax(values) == expected);
    };
    expect({3, 2, 1}, 1);
    expect({1}, 1);
    expect({1, 2}, 2);
    expect({2, 2, 3, 1}, 1);
    expect({2, 2, 2}, 2);
    expect({INT_MIN}, INT_MIN);
    expect({1, INT_MIN, 2}, INT_MIN);
    expect({INT_MIN, 0, INT_MAX}, INT_MIN);
    expect({INT_MAX, INT_MIN}, INT_MAX);
    expect({-2, -2, -3, -1}, -3);
    expect({3, 2, 1, 0}, 1);
    expect({5, 2, 2, 1, 5}, 1);

    const int alphabet[] = {INT_MIN, -1, 0, 1, INT_MAX};
    int exhaustive = 0;
    int combinations = 1;
    for (int length = 1; length <= 7; ++length) {
        combinations *= 5;
        for (int encoding = 0; encoding < combinations; ++encoding) {
            int remaining = encoding;
            std::vector<int> values(length);
            for (int& value : values) {
                value = alphabet[remaining % 5];
                remaining /= 5;
            }
            expect(values, sortedOracle(values));
            ++exhaustive;
        }
    }
    assert(exhaustive == 97655);

    expect(std::vector<int>(10000, INT_MIN), INT_MIN);
    std::vector<int> values;
    for (int value = -5000; value < 5000; ++value) values.push_back(value);
    expect(values, 4997);
    std::reverse(values.begin(), values.end());
    expect(values, 4997);
    for (int index = 0; index < 10000; ++index) {
        values[index] = index % 3 == 0 ? INT_MIN : (index % 3 == 1 ? 0 : INT_MAX);
    }
    expect(values, INT_MIN);
    std::cout << "12 literal, " << exhaustive
              << " exhaustive and 4 maximum-length cases passed\n";
}
