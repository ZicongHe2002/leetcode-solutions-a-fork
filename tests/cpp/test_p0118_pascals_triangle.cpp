#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

#include "../../cpp/p0118_pascals_triangle.cpp"

long long choose(int n, int k) {
    k = std::min(k, n - k);
    long long result = 1;
    for (int i = 1; i <= k; ++i) result = result * (n - i + 1) / i;
    return result;
}

void check(Solution& solution, int count) {
    const auto result = solution.generate(count);
    assert(result.size() == static_cast<std::size_t>(count));
    for (int row = 0; row < count; ++row) {
        assert(result[row].size() == static_cast<std::size_t>(row + 1));
        long long total = 0;
        for (int column = 0; column <= row; ++column) {
            assert(result[row][column] == choose(row, column));
            assert(result[row][column] == result[row][row - column]);
            total += result[row][column];
        }
        assert(total == (1LL << row));
    }
}

int main() {
    Solution solution;
    assert((solution.generate(1) == std::vector<std::vector<int>>{{1}}));
    assert((solution.generate(2) == std::vector<std::vector<int>>{{1}, {1, 1}}));
    assert((solution.generate(5) == std::vector<std::vector<int>>{{1}, {1, 1}, {1, 2, 1}, {1, 3, 3, 1}, {1, 4, 6, 4, 1}}));
    for (int count = 1; count <= 30; ++count) check(solution, count);
    for (int count = 30; count >= 1; --count) check(solution, count);
    assert(choose(29, 14) == 77558760);
    std::cout << "all 30 legal row counts checked twice, plus 3 literal triangles; binomial values, shapes, symmetry and row sums passed\n";
}
