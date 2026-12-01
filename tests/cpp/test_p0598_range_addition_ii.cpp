#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

#include "../../cpp/p0598_range_addition_ii.cpp"

using Operations = std::vector<std::vector<int>>;

int matrixOracle(int rows, int columns, const Operations& operations) {
    std::vector<std::vector<int>> matrix(rows, std::vector<int>(columns));
    for (const auto& operation : operations) {
        for (int row = 0; row < operation[0]; ++row) {
            for (int column = 0; column < operation[1]; ++column) ++matrix[row][column];
        }
    }
    int maximum = 0;
    for (const auto& row : matrix) {
        for (int value : row) maximum = std::max(maximum, value);
    }
    int count = 0;
    for (const auto& row : matrix) {
        for (int value : row) count += value == maximum;
    }
    return count;
}

int main() {
    Solution solution;
    const auto expect = [&](int rows, int columns, Operations operations, int expected) {
        const auto original = operations;
        assert(solution.maxCount(rows, columns, operations) == expected);
        assert(operations == original);
    };
    expect(3, 3, {{2, 2}, {3, 3}}, 4);
    expect(3, 3, {}, 9);
    expect(3, 4, {{1, 4}, {3, 2}}, 2);
    expect(1, 5, {{1, 5}, {1, 3}}, 3);
    expect(1, 1, {{1, 1}, {1, 1}}, 1);
    expect(4, 3, {{4, 3}, {4, 3}, {4, 3}}, 12);
    int cases = 0;
    for (int rows = 1; rows <= 4; ++rows) {
        for (int columns = 1; columns <= 4; ++columns) {
            const int options = rows * columns;
            int combinations = 1;
            for (int length = 0; length <= 3; ++length) {
                for (int code = 0; code < combinations; ++code) {
                    int remaining = code;
                    Operations operations;
                    for (int i = 0; i < length; ++i) {
                        const int choice = remaining % options;
                        operations.push_back({choice / columns + 1, choice % columns + 1});
                        remaining /= options;
                    }
                    expect(rows, columns, operations, matrixOracle(rows, columns, operations));
                    ++cases;
                }
                combinations *= options;
            }
        }
    }
    assert(cases == 11016);
    expect(40000, 40000, {}, 1600000000);
    Operations large(10000, {40000, 40000});
    expect(40000, 40000, large, 1600000000);
    large.front() = {7, 40000};
    large.back() = {40000, 11};
    expect(40000, 40000, large, 77);
    std::cout << "6 literal, " << cases << " matrix-oracle and 3 upper-bound cases passed\n";
}
