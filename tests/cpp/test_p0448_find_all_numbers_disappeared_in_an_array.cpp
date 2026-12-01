#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

#include "../../cpp/p0448_find_all_numbers_disappeared_in_an_array.cpp"

std::vector<int> membershipOracle(const std::vector<int>& values) {
    std::vector<int> missing;
    for (int value = 1; value <= static_cast<int>(values.size()); ++value) {
        if (std::find(values.begin(), values.end(), value) == values.end()) {
            missing.push_back(value);
        }
    }
    return missing;
}

int main() {
    Solution solution;
    const auto expect = [&](std::vector<int> values, const std::vector<int>& expected) {
        assert(solution.findDisappearedNumbers(values) == expected);
    };
    expect({4, 3, 2, 7, 8, 2, 3, 1}, {5, 6});
    expect({1, 1}, {2});
    expect({1}, {});
    expect({2, 2}, {1});
    expect({2, 1}, {});
    expect({3, 3, 3}, {1, 2});

    int exhaustive = 0;
    for (int length = 1; length <= 6; ++length) {
        int combinations = 1;
        for (int index = 0; index < length; ++index) combinations *= length;
        for (int encoding = 0; encoding < combinations; ++encoding) {
            int remaining = encoding;
            std::vector<int> values(length);
            for (int& value : values) {
                value = remaining % length + 1;
                remaining /= length;
            }
            expect(values, membershipOracle(values));
            ++exhaustive;
        }
    }
    assert(exhaustive == 50069);

    std::vector<int> permutation(100000);
    std::iota(permutation.begin(), permutation.end(), 1);
    expect(permutation, {});
    std::vector<int> expected(99999);
    std::iota(expected.begin(), expected.end(), 2);
    expect(std::vector<int>(100000, 1), expected);
    std::iota(expected.begin(), expected.end(), 1);
    expect(std::vector<int>(100000, 100000), expected);
    permutation.back() = 1;
    expect(permutation, {100000});
    std::cout << "6 literal, " << exhaustive
              << " membership-oracle and 4 maximum-length cases passed\n";
}
