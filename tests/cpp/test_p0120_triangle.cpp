#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <vector>

#include "../../cpp/p0120_triangle.cpp"

int pathOracle(const std::vector<std::vector<int>>& triangle) {
    const int rows = static_cast<int>(triangle.size());
    int best = INT_MAX;
    for (int mask = 0; mask < (1 << (rows - 1)); ++mask) {
        int column = 0, sum = triangle[0][0];
        for (int row = 1; row < rows; ++row) {
            column += (mask >> (row - 1)) & 1;
            sum += triangle[row][column];
        }
        best = std::min(best, sum);
    }
    return best;
}

void check(Solution& solution, std::vector<std::vector<int>> triangle, int expected) {
    const auto original = triangle;
    assert(solution.minimumTotal(triangle) == expected);
    assert(triangle == original);
}

int main() {
    Solution solution;
    check(solution, {{2}, {3, 4}, {6, 5, 7}, {4, 1, 8, 3}}, 11);
    check(solution, {{-10}}, -10);
    check(solution, {{1}, {-2, -3}}, -2);
    check(solution, {{0}, {10, 0}, {-100, 100, 100}}, -90);
    check(solution, {{-1}, {2, 3}, {1, -1, -3}}, -1);
    check(solution, {{0}, {0, 0}, {0, 0, 0}}, 0);
    check(solution, {{10000}, {10000, 10000}}, 20000);
    const int alphabet[] = {-2, 0, 3};
    int cases = 0;
    for (int rows = 1; rows <= 4; ++rows) {
        int combinations = 1;
        for (int cell = 0; cell < rows * (rows + 1) / 2; ++cell) combinations *= 3;
        for (int code = 0; code < combinations; ++code) {
            int encoded = code;
            std::vector<std::vector<int>> triangle;
            for (int row = 0; row < rows; ++row) {
                triangle.emplace_back(row + 1);
                for (int& value : triangle.back()) { value = alphabet[encoded % 3]; encoded /= 3; }
            }
            check(solution, triangle, pathOracle(triangle));
            ++cases;
        }
    }
    assert(cases == 59808);
    std::vector<std::vector<int>> positive, negative, zigzag, rightEdge;
    for (int row = 0; row < 200; ++row) {
        positive.emplace_back(row + 1, 10000);
        negative.emplace_back(row + 1, -10000);
        zigzag.emplace_back(row + 1, 0);
        zigzag.back()[row / 2] = -10000;
        rightEdge.emplace_back(row + 1, 10000);
        rightEdge.back()[row] = -10000;
    }
    check(solution, positive, 2000000);
    check(solution, negative, -2000000);
    check(solution, zigzag, -2000000);
    check(solution, rightEdge, -2000000);
    std::cout << "59808 exhaustive triangles, 7 literals and 4 size-200 boundaries passed; input unchanged\n";
}
