#include <cassert>
#include <iostream>
#include <vector>

#include "../../cpp/p0566_reshape_the_matrix.cpp"

using Matrix = std::vector<std::vector<int>>;

Matrix chunksOracle(const Matrix& matrix, int rows, int columns) {
    std::vector<int> flat;
    for (const auto& row : matrix) flat.insert(flat.end(), row.begin(), row.end());
    if (flat.size() != static_cast<std::size_t>(rows * columns)) return matrix;
    Matrix result;
    auto begin = flat.begin();
    for (int row = 0; row < rows; ++row) {
        result.emplace_back(begin, begin + columns);
        begin += columns;
    }
    return result;
}

int main() {
    Solution solution;
    const auto expect = [&](Matrix matrix, int rows, int columns, const Matrix& expected) {
        const auto original = matrix;
        assert(solution.matrixReshape(matrix, rows, columns) == expected);
        assert(matrix == original);
    };
    expect({{1, 2}, {3, 4}}, 1, 4, {{1, 2, 3, 4}});
    expect({{1, 2}, {3, 4}}, 2, 4, {{1, 2}, {3, 4}});
    expect({{1}, {2}, {3}}, 1, 3, {{1, 2, 3}});
    expect({{-1000}}, 1, 1, {{-1000}});
    expect({{-1, 0, 1}, {-1, 0, 1}}, 3, 2, {{-1, 0}, {1, -1}, {0, 1}});
    int cases = 0;
    for (int rows = 1; rows <= 8; ++rows) {
        for (int columns = 1; columns <= 8; ++columns) {
            Matrix matrix(rows, std::vector<int>(columns));
            for (int row = 0; row < rows; ++row) {
                for (int column = 0; column < columns; ++column) matrix[row][column] = row * columns + column - 32;
            }
            for (int outRows = 1; outRows <= 16; ++outRows) {
                for (int outColumns = 1; outColumns <= 16; ++outColumns) {
                    expect(matrix, outRows, outColumns, chunksOracle(matrix, outRows, outColumns));
                    ++cases;
                }
            }
        }
    }
    assert(cases == 16384);
    Matrix large(100, std::vector<int>(100));
    for (int row = 0; row < 100; ++row) {
        for (int column = 0; column < 100; ++column) large[row][column] = (row * 100 + column) % 2001 - 1000;
    }
    expect(large, 200, 50, chunksOracle(large, 200, 50));
    expect(large, 40, 250, chunksOracle(large, 40, 250));
    expect(large, 100, 100, large);
    expect(large, 300, 300, large);
    std::cout << "5 literal, " << cases << " dimension-pair and 4 maximum-matrix cases passed\n";
}
